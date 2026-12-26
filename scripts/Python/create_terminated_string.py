# Create or replace string at the given memory location
#@author NearlyTRex
#@category Annotations
#@keybinding shift L
#@menupath File.Annotations.Create or Replace String
#@toolbar

# PyGhidra puts this script's folder on sys.path while it runs
from ghidra_annotations.util.log import setup_logging
from ghidra_annotations.util.string import create_or_replace_string

# Create or replace string
setup_logging(name="ghidra_string")
string_addr = currentAddress if currentSelection is None else currentSelection.getMinAddress()
create_or_replace_string(currentProgram, string_addr)
