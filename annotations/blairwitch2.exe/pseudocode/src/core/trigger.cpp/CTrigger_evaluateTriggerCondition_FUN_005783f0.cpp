// Name: core_trigger.cpp_CTrigger_evaluateTriggerCondition_FUN_005783f0
// Address: 005783f0
// Address Range: [[005783f0, 005784c8]]
// Convention: __cdecl
// Signature: float __cdecl core_trigger_cpp_CTrigger_evaluateTriggerCondition_FUN_005783f0(CTrigger *this_ptr,CDemonActor *querying_actor,CVector3f *query_position)

#include "nocturne.h"

float __cdecl core_trigger_cpp_CTrigger_evaluateTriggerCondition_FUN_005783f0(CTrigger *this_ptr,CDemonActor *querying_actor,CVector3f *query_position)

{
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  uint *in_stack_00000010;
  float afStackY_1010 [1004];
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  CBoundingBox3D CStack_40;
  CVector3f CStack_28;
  float fStack_1c;
  float afStack_18 [3];
  
  bVar4 = 0;
  if (this_ptr->trigger_cause == TRIGGER_CAUSE_ACTION_BUTTON) {
    core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
              (&this_ptr->base,query_position,&CStack_28);
    fStack_1c = CStack_28.x;
    afStack_18[(uint)bVar4 * -2] = *(float *)((int)&CStack_28 + (uint)bVar4 * -8 + 4);
    afStack_18[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
         *(float *)((int)&CStack_28 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_40);
    pCVar2 = &CStack_40;
    pfVar3 = &stack0xffffffa8;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      *pfVar3 = (pCVar2->min).x;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
    }
    if ((((fStack_58 <= fStack_1c) && (fStack_54 <= afStack_18[0])) && (fStack_50 <= afStack_18[1]))
       && (((fStack_1c <= fStack_4c && (afStack_18[0] <= fStack_48)) && (afStack_18[1] <= fStack_44)
           ))) {
      *in_stack_00000010 = this_ptr->hilite_actor;
      return 0.0;
    }
  }
  return -1.0;
}
