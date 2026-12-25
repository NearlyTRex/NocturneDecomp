// Name: core_actor.cpp_handleActorPropertyParseError_FUN_0040b2d0
// Address: 0040b2d0
// Address Range: [[0040b2d0, 0040b347]]
// Convention: __cdecl
// Signature: void __cdecl core_actor_cpp_handleActorPropertyParseError_FUN_0040b2d0(char *property_description,char *property_type)

#include "nocturne.h"

void __cdecl core_actor_cpp_handleActorPropertyParseError_FUN_0040b2d0(char *property_description,char *property_type)

{
  CDemonActor *pCVar1;
  char *pcVar2;
  char *pcVar3;
  CDemonActor *pCVar4;
  
  pCVar1 = g_CurrentActorBeingProcessed;
  pcVar2 = "(unknown)";
  pCVar4 = (CDemonActor *)"(unknown)";
  if (g_CurrentActorBeingProcessed != (CDemonActor *)0x0) {
    pcVar2 = core_actor_cpp_CDemonActor_getActorClassName_FUN_00408870(g_CurrentActorBeingProcessed)
    ;
    pCVar4 = pCVar1;
  }
  if (property_type == (char *)0x0) {
    property_type = "(unknown)";
  }
  pcVar3 = "load";
  if (g_ActorReadingMode == 2) {
    pcVar3 = "save";
  }
  g_CurrentFilename = "..\\core\\actor.cpp";
  g_CurrentLineNumber = 2141;
  core_main_c_displayErrorAndQuit_FUN_004e4330
            ("Error %sing actor property.\nActor name: %s\nActor type: %s\nProperty description: %s\nProperty type: %s\n",pcVar3,pCVar4,pcVar2,property_type,
             property_description);
  return;
}
