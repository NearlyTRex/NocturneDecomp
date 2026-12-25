// Name: core_script.cpp_CScript_executeInitSection_FUN_00529920
// Address: 00529920
// Address Range: [[00529920, 00529a6c]]
// Convention: __cdecl
// Signature: void __cdecl core_script_cpp_CScript_executeInitSection_FUN_00529920(CScript *this_ptr)

#include "nocturne.h"

void __cdecl core_script_cpp_CScript_executeInitSection_FUN_00529920(CScript *this_ptr)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  float local_14;
  int local_10;
  
  g_INT_01ed6808 = 0;
  if ((0 < this_ptr->parsed_line_count) && (this_ptr->parsed_lines != (SScriptLine *)0x0)) {
    iVar2 = core_script_cpp_CScript_findLabelIndex_FUN_005303b0(this_ptr,"initSection");
    if (-1 < iVar2) {
      iVar3 = core_script_cpp_CScript_findLabelIndex_FUN_005303b0
                        (this_ptr,"initSectionEnd");
      if (iVar3 < 0) {
        g_CurrentFilename = "..\\core\\script.cpp";
        g_CurrentLineNumber = 1067;
        core_main_c_displayErrorAndQuit_FUN_004e4330("Script has \"initSection\" label, but no \"initSectionEnd\" label.");
      }
      local_10 = this_ptr->next_cmd;
      g_ScriptInputFlag = 0;
      this_ptr->next_cmd = iVar2;
      iVar2 = 0;
      while( true ) {
        iVar1 = this_ptr->next_cmd;
        local_14 = 0.25;
        iVar4 = core_script_cpp_CScript_step_FUN_00529a70(this_ptr,&local_14);
        if (iVar4 < 0) {
          g_CurrentFilename = "..\\core\\script.cpp";
          g_CurrentLineNumber = 1095;
          core_main_c_displayErrorAndQuit_FUN_004e4330
                    ("Error processing script.\nLine: %d\nText: %s\nWhat's wrong: %s\n",this_ptr->parsed_lines[iVar1].line_number,
                     this_ptr->parsed_lines[iVar1].text,g_CHAR_ARRAY_01ed6810);
        }
        if (iVar3 == this_ptr->next_cmd) break;
        iVar2 = iVar2 + 1;
        if (10000 < iVar2) {
          g_CurrentFilename = "..\\core\\script.cpp";
          g_CurrentLineNumber = 1113;
          core_main_c_displayErrorAndQuit_FUN_004e4330("Infinite loop detected in initSection.\n");
        }
      }
      if (g_ScriptInputFlag != 0) {
        core_game_cpp_CGame_resetInputAndCenterCursor_FUN_004ba490(g_CGamePtr);
        g_ScriptInputFlag = 0;
      }
      this_ptr->next_cmd = local_10;
      return;
    }
  }
  return;
}
