# Imports
import io
import struct

# Third-party imports
import pytest

# Local imports
from installer_formats.cfb import CompoundFile
from installer_formats.errors import FormatError
from installer_formats.msi import Database, InstalledFile, decode_stream_name
from installer_images import (MSI_BINARY, MSI_INT2, MSI_INT4, MSI_NULLABLE_INT2, MSI_NULLABLE_STRING,
                              MSI_STRING, MSI_TEMPORARY_STRING, build_msi, encode_stream_name,
                              msi_install_tables)

FILES = [("F1_game.exe", "Main", "GAME~1.EXE|game.exe", 1000, None, 1),
         ("F2_render", "System", "RENDER.INI", 157, 0, 2),
         ("F3_shared", "Shared", "shared.dll", 5, None, 3)]


def database(tables, **options):
    return Database(CompoundFile(io.BytesIO(build_msi(tables, **options))))


def test_files_install_under_installdir_and_others_are_marked_elsewhere():
    assert database(msi_install_tables(FILES)).installed_files() == [
        InstalledFile("F1_game.exe", ("game.exe",), 1000, "Data.cab"),
        InstalledFile("F2_render", ("SYSTEM", "RENDER.INI"), 157, "Data.cab"),
        InstalledFile("F3_shared", None, 5, "Data.cab")]


def test_without_installdir_paths_are_from_the_target_root():
    directories = [("TARGETDIR", None, "SourceDir"), ("Dir1", "TARGETDIR", "Game"),
                   ("Same", "Dir1", ".")]
    components = [("Main", None, "Same", 0, None, None)]
    files = [("F1_game.exe", "Main", "game.exe", 1, None, 1)]
    tables = msi_install_tables(files, directories = directories, components = components)
    assert database(tables).installed_files()[0].path == ("Game", "game.exe")


def test_a_root_listed_as_its_own_parent_ends_the_path():
    directories = [("TARGETDIR", "TARGETDIR", "SourceDir"), ("Dir1", "TARGETDIR", "Game")]
    components = [("Main", None, "Dir1", 0, None, None)]
    tables = msi_install_tables([("F1", "Main", "a.txt", 1, None, 1)], directories = directories,
                                components = components)
    assert database(tables).installed_files()[0].path == ("Game", "a.txt")


@pytest.mark.parametrize("long_refs", [False, True])
def test_columns_read_as_their_types(long_refs):
    schema = [("Name", MSI_STRING), ("Note", MSI_NULLABLE_STRING), ("Small", MSI_INT2),
              ("Maybe", MSI_NULLABLE_INT2), ("Big", MSI_INT4), ("Data", MSI_BINARY),
              ("Scratch", MSI_TEMPORARY_STRING)]
    rows = [("a", None, -5, None, 70000, None, "gone"), ("b", "note", 7, 3, -1, None, "gone")]
    db = database({"Things": (schema, rows)}, long_refs = long_refs)
    assert db.string_size == (3 if long_refs else 2)
    assert db.table("Things") == [
        {"Name": "a", "Note": None, "Small": -5, "Maybe": None, "Big": 70000, "Data": None},
        {"Name": "b", "Note": "note", "Small": 7, "Maybe": 3, "Big": -1, "Data": None}]


def test_a_table_of_temporary_columns_has_no_rows():
    db = database({"Scratch": ([("Only", MSI_TEMPORARY_STRING)], [("x",)])})
    assert db.table("Scratch") == []


def test_long_and_empty_strings_take_their_places_in_the_pool():
    long_text = "x" * 70000
    schema = [("Name", MSI_STRING)]
    db = database({"Things": (schema, [(long_text,), ("after",)])}, extra_strings = ["", "spare"])
    assert db.table("Things") == [{"Name": long_text}, {"Name": "after"}]
    assert db.strings[1] is None


def test_codepage_zero_is_western_and_one_python_lacks_is_refused():
    schema = [("Name", MSI_STRING)]
    assert database({"T": (schema, [("café",)])}, codepage = 0).table("T") == [{"Name": "café"}]
    with pytest.raises(FormatError, match = "codepage 9999"):
        Database(CompoundFile(io.BytesIO(build_msi({}, codepage = 1252,
                                                    pool_override = struct.pack("<I", 9999)))))


@pytest.mark.parametrize("pool, data, message", [
    (b"\x01", b"", "string pool is empty"),
    (struct.pack("<IHH", 1252, 50, 1), b"short", "runs past its strings"),
])
def test_a_broken_string_pool_is_refused(pool, data, message):
    with pytest.raises(FormatError, match = message):
        database({}, pool_override = pool, data_override = data)


def test_a_string_the_pool_lacks_is_refused():
    schema = [("Name", MSI_STRING)]
    data = build_msi({"T": (schema, [("a",)])})
    compound = CompoundFile(io.BytesIO(data))
    db = Database(compound)
    db.strings = db.strings[:1]
    with pytest.raises(FormatError, match = "string the pool doesn't have"):
        db.table("T")


def test_a_table_the_database_lacks_is_refused():
    db = database({})
    with pytest.raises(FormatError, match = "no File table"):
        db.table("File")
    del db.streams["䡀_StringPool"]
    with pytest.raises(FormatError, match = "no _StringPool table"):
        db._string_pool()


def test_a_stream_the_database_carries_opens():
    db = database({}, streams = {"Data.cab": b"MSCF cabinet"})
    with db.open_stream("Data.cab") as handle:
        assert handle.read() == b"MSCF cabinet"
    with pytest.raises(FormatError, match = "no stream Gone.cab"):
        db.open_stream("Gone.cab")


@pytest.mark.parametrize("change, message", [
    ({"components": [("Other", None, "INSTALLDIR", 0, None, None)]}, "belongs to no component"),
    ({"directories": [("TARGETDIR", None, "SourceDir"), ("A", "B", "a"), ("B", "A", "b")],
      "components": [("Main", None, "A", 0, None, None)]}, "doesn't lead back"),
    ({"media": []}, "outside a cabinet"),
    ({"media": [(1, 100, "1", None, "DISK1", None)]}, "outside a cabinet"),
])
def test_an_install_the_reader_cant_place_is_refused(change, message):
    files = [("F1", "Main", "a.txt", 1, None, 1)]
    with pytest.raises(FormatError, match = message):
        database(msi_install_tables(files, **change)).installed_files()


def test_a_file_stored_outside_any_cabinet_is_refused():
    files = [("F1", "Main", "a.txt", 1, 0x2000, 1)]
    with pytest.raises(FormatError, match = "outside a cabinet"):
        database(msi_install_tables(files)).installed_files()


@pytest.mark.parametrize("name, table", [("_StringPool", True), ("Data.Cab", False), ("a", False),
                                         ("x-y", False)])
def test_stream_names_decode_to_what_was_packed(name, table):
    decoded = decode_stream_name(encode_stream_name(name, table = table))
    assert decoded == ("䡀" if table else "") + name
