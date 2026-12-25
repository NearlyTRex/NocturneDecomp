// Name: core_fldnotes.cpp_CFieldNotes_enableEntry_FUN_004a5310
// Address: 004a5310
// Address Range: [[004a5310, 004a5422]]
// Convention: __cdecl
// Signature: void __cdecl core_fldnotes_cpp_CFieldNotes_enableEntry_FUN_004a5310(CFieldNotes *this_ptr,char *entry_name)

#include "nocturne.h"

/* WARNING: Removing unreachable block (ram,0x004a5343) */

void __cdecl core_fldnotes_cpp_CFieldNotes_enableEntry_FUN_004a5310(CFieldNotes *this_ptr,char *entry_name)

{
  SNotesEntry *pSVar1;
  int iVar2;
  SNotesSection *this_ptr_00;
  
  iVar2 = 0;
  if (0 < g_INT_01cab9f0) {
    this_ptr_00 = SNotesSection_ARRAY_01cab9f4;
    do {
      pSVar1 = core_fldnotes_cpp_SNotesSection_findEntry_FUN_004a35e0(this_ptr_00,entry_name);
      if (pSVar1 != (SNotesEntry *)0x0) goto LAB_004a5348;
      iVar2 = iVar2 + 1;
      this_ptr_00 = this_ptr_00 + 1;
    } while (iVar2 < g_INT_01cab9f0);
  }
  pSVar1 = (SNotesEntry *)0x0;
LAB_004a5348:
  if (pSVar1 != (SNotesEntry *)0x0) {
    switch(pSVar1->kind) {
    case 0:
      pSVar1->kind = 1;
      g_INT_00616014 = 1;
      return;
    case 1:
    case 3:
    case 4:
    case 6:
      goto switchD_004a535a_caseD_1;
    case 2:
      pSVar1->kind = 3;
      g_INT_00616014 = 1;
      return;
    case 5:
      pSVar1->kind = 6;
      g_INT_00616014 = 1;
      return;
    default:
      g_CurrentFilename = "..\\core\\fldnotes.cpp";
      g_CurrentLineNumber = 2573;
      core_main_c_displayErrorAndQuit_FUN_004e4500
                ("Field note %s has invalid type %d",pSVar1,pSVar1->kind);
switchD_004a535a_caseD_1:
      g_INT_00616014 = 1;
      return;
    }
  }
  shape_edittool_cpp_CEditorTools_showError_FUN_0047be40
            (g_CEditorToolsPtr,"CFieldNotes::enableEntry - entry '%s' not found",entry_name);
  g_INT_00616014 = 1;
  return;
}
