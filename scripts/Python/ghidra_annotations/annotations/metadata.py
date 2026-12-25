from ghidra_annotations.util.annotations import clean_data, save_json_file
from ghidra_annotations.util.log import log_info


def export_metadata(current_program, path):

    # Gather metadata
    log_info("Gather metadata")
    md = {
        # The project's name for it: the Blair Witch games all shipped as nocturne.exe.
        "program": current_program.getDomainFile().getName(),
        "language": str(current_program.getLanguageID()),
        "compiler": str(current_program.getCompilerSpec().getCompilerSpecID()),
        "format": current_program.getExecutableFormat(),
        "md5": current_program.getExecutableMD5(),
        "sha256": current_program.getExecutableSHA256()
    }

    # Export metadata
    log_info("Exporting metadata")
    save_json_file(path, "metadata", clean_data(md))
    log_info("Export complete")
