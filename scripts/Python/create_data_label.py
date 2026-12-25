# Create a label for applied data that has no label yet, named after its data type
#@author NearlyTRex
#@category Annotations
#@keybinding shift K
#@menupath File.Annotations.Create Data Label
#@toolbar

# Imports
import os
import sys

# Add library path
this_dir = os.path.dirname(getSourceFile().getAbsolutePath())
if this_dir not in sys.path:
    sys.path.insert(0, this_dir)

# Imports
from ghidra_annotations.util.label import create_label_at_address, create_labels_in_range  # noqa: E402
from ghidra_annotations.util.log import setup_logging  # noqa: E402

# Create labels for applied data
setup_logging(name="ghidra_label")
print("Created %d data label(s)" % (
    create_labels_in_range(currentProgram, currentSelection) if currentSelection is not None
    else create_label_at_address(currentProgram, currentAddress)))
