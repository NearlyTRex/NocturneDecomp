# Local imports
import check_translations

# The shims' own text as it is: every literal a menu hands to the game's
# translation has a line in every region's translations/nocturne/ list, and the
# regions agree on their keys. check_translations.py is the check; this runs it
# on the tree so a string added without its translations fails the suite.


def test_the_shims_text_is_translated_in_every_region(capsys):
    code = check_translations.main()
    out = capsys.readouterr().out
    assert code == 0, out
