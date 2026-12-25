// Name: core_trigger.cpp_CTrigger_containsActor_FUN_00578800
// Address: 00578800
// Address Range: [[00578800, 00578b8c]]
// Convention: __cdecl
// Signature: int __cdecl core_trigger_cpp_CTrigger_containsActor_FUN_00578800(CTrigger *this_ptr,CDemonActor *actor)

#include "nocturne.h"

int __cdecl core_trigger_cpp_CTrigger_containsActor_FUN_00578800(CTrigger *this_ptr,CDemonActor *actor)

{
  float fVar1;
  float fVar2;
  float fVar3;
  CDemonActor *pCVar4;
  int iVar5;
  CBoundingBox3D *pCVar6;
  float *pfVar7;
  byte bVar8;
  float afStackY_1068 [979];
  CVector3f *input_local_point;
  float fStack_10c;
  float fStack_100;
  float fStack_f8;
  float fStack_f4;
  float fStack_f0;
  float fStack_ec;
  float fStack_e8;
  float fStack_e4;
  CBoundingBox3D local_e0;
  CBoundingBox3D CStack_c8;
  float local_b0;
  float fStack_ac;
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  CBoundingBox3D CStack_98;
  float fStack_80;
  float afStack_7c [2];
  CVector3f CStack_74;
  CVector3f CStack_68;
  float fStack_5c;
  float afStack_58 [2];
  CVector3f CStack_50;
  CVector3f CStack_44;
  CVector3f CStack_38;
  float fStack_2c;
  float afStack_28 [6];
  
  bVar8 = 0;
  if (actor != (CDemonActor *)0x0) {
    (*((actor->vtable)._ub)->getBoundingBox)(actor,&local_e0);
    pCVar6 = &local_e0;
    pfVar7 = &local_b0;
    for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
      *pfVar7 = (pCVar6->min).x;
      pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
      pfVar7 = pfVar7 + (uint)bVar8 * -2 + 1;
    }
    fStack_80 = local_b0 + fStack_a4;
    afStack_7c[0] = fStack_ac + fStack_a0;
    afStack_7c[1] = fStack_a8 + fStack_9c;
    fStack_5c = local_b0 + fStack_a4;
    afStack_58[(uint)bVar8 * -2] = afStack_7c[(uint)bVar8 * -2];
    afStack_58[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
         afStack_7c[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
    input_local_point = &CStack_50;
    fStack_2c = fStack_5c * 0.5f;
    afStack_28[0] = afStack_58[0] * 0.5f;
    afStack_28[1] = afStack_58[1] * 0.5f;
    CStack_50.x = fStack_5c * 0.5f;
    *(float *)((int)&CStack_50 + (uint)bVar8 * -8 + 4) = afStack_28[(uint)bVar8 * -2];
    *(float *)((int)&CStack_50 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8) =
         afStack_28[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70(actor,input_local_point,&CStack_38);
    CStack_68.x = CStack_38.x;
    *(uint *)((int)&CStack_68 + (uint)bVar8 * -8 + 4) =
         *(uint *)((int)&CStack_38 + (uint)bVar8 * -8 + 4);
    *(uint *)((int)&CStack_68 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8) =
         *(uint *)((int)&CStack_38 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8);
    if (this_ptr->pressure_plate != 0) {
      pCVar4 = (CCharacter *)core_actor_cpp_castToClassHash_FUN_0040c8f0(actor,g_CCharacterClassInfo.name_hash);
      if ((pCVar4 != (CDemonActor *)0x0) && (pCVar4[0xd].particle_systems[3].fade_duration == 0.0))
      {
        return 0;
      }
      CStack_68.y = (actor->location).position.y;
    }
    fVar1 = CStack_68.x - (this_ptr->base).location.position.x;
    fVar3 = CStack_68.y - (this_ptr->base).location.position.y;
    fVar2 = CStack_68.z - (this_ptr->base).location.position.z;
    if (fVar2 * fVar2 + fVar3 * fVar3 + fVar1 * fVar1 <=
        this_ptr->test_radius * this_ptr->test_radius) {
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                (&this_ptr->base,&CStack_68,&CStack_74);
      CStack_44.x = CStack_74.x;
      *(uint *)((int)&CStack_44 + (uint)bVar8 * -8 + 4) =
           *(uint *)((int)&CStack_74 + (uint)bVar8 * -8 + 4);
      *(uint *)((int)&CStack_44 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8) =
           *(uint *)((int)&CStack_74 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8);
      if (&CStack_68 != &CStack_44) {
        CStack_68.x = CStack_44.x;
        CStack_68.y = CStack_44.y;
        CStack_68.z = CStack_44.z;
      }
      if (this_ptr->trigger_shape == TRIGGER_SHAPE_BOX) {
        (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_c8);
        pCVar6 = &CStack_c8;
        pfVar7 = &stack0xffffff08;
        for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
          *pfVar7 = (pCVar6->min).x;
          pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
          pfVar7 = pfVar7 + (uint)bVar8 * -2 + 1;
        }
        if (((((fStack_f8 <= CStack_68.x) && (fStack_f4 <= CStack_68.y)) &&
             (fStack_f0 <= CStack_68.z)) &&
            ((CStack_68.x <= fStack_ec && (CStack_68.y <= fStack_e8)))) &&
           (CStack_68.z <= fStack_e4)) {
          return 1;
        }
      }
      else {
        if (this_ptr->trigger_shape != TRIGGER_SHAPE_CYLINDER) {
          g_CurrentFilename = "..\\core\\trigger.cpp";
          g_CurrentLineNumber = 913;
          core_main_c_displayErrorAndQuit_FUN_004e4500
                    ("CTrigger::containsActor - invalid trigger shape %d for %s",this_ptr->trigger_shape,this_ptr);
          g_CurrentFilename = "..\\core\\trigger.cpp";
          g_CurrentLineNumber = 919;
          core_main_c_displayErrorAndQuit_FUN_004e4500("Hell froze...");
          return 0;
        }
        (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_98);
        pCVar6 = &CStack_98;
        pfVar7 = (float *)&stack0xfffffef0;
        for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
          *pfVar7 = (pCVar6->min).x;
          pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
          pfVar7 = pfVar7 + (uint)bVar8 * -2 + 1;
        }
        if ((fStack_10c <= CStack_68.y) && (CStack_68.y <= fStack_100)) {
          if (CStack_68.x * CStack_68.x + CStack_68.z * CStack_68.z <=
              (this_ptr->trigger_size).x * (this_ptr->trigger_size).z * (float)0.25) {
            return 1;
          }
          return 0;
        }
      }
    }
  }
  return 0;
}
