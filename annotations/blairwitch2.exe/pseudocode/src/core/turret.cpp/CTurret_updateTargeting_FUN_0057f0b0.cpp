// Name: core_turret.cpp_CTurret_updateTargeting_FUN_0057f0b0
// Address: 0057f0b0
// Address Range: [[0057f0b0, 0057f6fd]]
// Convention: __cdecl
// Signature: void __cdecl core_turret_cpp_CTurret_updateTargeting_FUN_0057f0b0(CTurret *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_turret_cpp_CTurret_updateTargeting_FUN_0057f0b0(CTurret *this_ptr,float delta_time)

{
  CDemonActor *pCVar1;
  int iVar2;
  uint corner_index;
  float *unaff_EBP;
  CBoundingBox3D *pCVar3;
  CBoundingBox3D *pCVar4;
  float *pfVar5;
  byte bVar6;
  float afStackY_10dc [952];
  CVector3f *pCVar7;
  CDemonActor *in_stack_fffffe10;
  CVector3f aCStack_1e4 [9];
  CBoundingBox3D local_178;
  float fStack_160;
  float fStack_15c;
  float fStack_158;
  CBoundingBox3D CStack_154;
  float fStack_13c;
  float fStack_138;
  float fStack_134;
  CBoundingBox3D local_130;
  CBoundingBox3D CStack_118;
  CVector3f CStack_f4;
  CVector3f CStack_e8;
  CVector3f CStack_dc;
  float fStack_d0;
  float afStack_cc [4];
  float fStack_bc;
  float fStack_b8;
  float fStack_b4;
  float fStack_b0;
  CVector3f CStack_ac;
  float fStack_a0;
  float afStack_9c [2];
  CVector3f CStack_94;
  CVector3f aCStack_88 [2];
  float fStack_70;
  float afStack_6c [2];
  CVector3f CStack_64;
  CVector3f CStack_58;
  CVector3f CStack_4c;
  CVector3f CStack_40;
  CVector3f CStack_34;
  char *pcStack_28;
  int iStack_20;
  float *pfStack_1c;
  int iStack_18;
  
  bVar6 = 0;
  pCVar1 = this_ptr->guard_zone_box_trigger;
  if (pCVar1 == (CDemonActor *)0x0) {
    engine_console_cpp_CConsole_printf_FUN_00436710
              (g_CConsolePtr,"%s has no guard trigger!\n",this_ptr);
    return;
  }
  (*((pCVar1->vtable)._ub)->getBoundingBox)(pCVar1,&local_130);
  corner_index = 0;
  pCVar3 = &local_130;
  pCVar4 = &local_178;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    (pCVar4->min).x = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar6 * -2 + 1) * 4);
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
  }
  core_box_cpp_CBoundingBox3D_reset_FUN_0041b600(&CStack_118);
  do {
    core_box_cpp_CBoundingBox3D_getCorner_FUN_0041a600(&local_178,corner_index,&CStack_40);
    pCVar7 = aCStack_88;
    aCStack_88[0].x = CStack_40.x;
    *(uint *)((int)aCStack_88 + (uint)bVar6 * -8 + 4) =
         *(uint *)((int)&CStack_40 + (uint)bVar6 * -8 + 4);
    *(uint *)((int)aCStack_88 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
         *(uint *)((int)&CStack_40 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
              (this_ptr->guard_zone_box_trigger,pCVar7,&CStack_94);
    pCVar7 = &CStack_34;
    pCVar3 = &CStack_118;
    corner_index = corner_index + 1;
    CStack_34.x = CStack_94.x;
    *(uint *)((int)&CStack_34 + (uint)bVar6 * -8 + 4) =
         *(uint *)((int)aCStack_88 + (uint)bVar6 * -8 + -8);
    *(uint *)((int)&CStack_34 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
         *(uint *)((int)aCStack_88 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + -4);
    core_box_cpp_CBoundingBox3D_expand_FUN_0041a590(pCVar3,pCVar7);
  } while ((int)corner_index < 8);
  CStack_64.x = 999.0;
  CStack_64.y = 999.0;
  CStack_64.z = 999.0;
  iStack_18 = 0;
  pfStack_1c = &fStack_13c;
  iStack_20 = 0;
  CStack_118.min.x = CStack_118.min.x + -15.0f;
  CStack_118.min.y = CStack_118.min.y + -15.0f;
  CStack_118.min.z = CStack_118.min.z + -15.0f;
  CStack_118.max.x = CStack_118.max.x + 15.0f;
  CStack_118.max.y = CStack_118.max.y + 15.0f;
  CStack_118.max.z = CStack_118.max.z + 15.0f;
  pcStack_28 = this_ptr->allowed_victim_types;
  while( true ) {
    if (g_CDemonSetPtr->actor_count <= iStack_18) break;
    pCVar1 = *(CDemonActor **)((int)g_CDemonSetPtr->actors + iStack_20);
    iVar2 = core_actor_cpp_isOfClass_FUN_0040c840(pCVar1,pcStack_28);
    if ((((iVar2 != 0) && (CStack_118.min.x <= (pCVar1->location).position.x)) &&
        (CStack_118.min.y <= (pCVar1->location).position.y)) &&
       (((CStack_118.min.z <= (pCVar1->location).position.z &&
         ((pCVar1->location).position.x <= CStack_118.max.x)) &&
        (((pCVar1->location).position.y <= CStack_118.max.y &&
         ((pCVar1->location).position.z <= CStack_118.max.z)))))) {
      iVar2 = (*((pCVar1->vtable)._ub)->isInMotion)(pCVar1);
      if (iVar2 != 0) {
        __arrinit(&stack0xfffffe14,10,&g_CVectorTypeInfo);
        iVar2 = (*((pCVar1->vtable)._ub)->getTargetPoints)(pCVar1,(CVector3f *)&stack0xfffffe14);
        if (iVar2 < 1) {
          (*((pCVar1->vtable)._ub)->getBoundingBox)(pCVar1,&CStack_154);
          pCVar3 = &CStack_154;
          pfVar5 = &fStack_13c;
          for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
            *pfVar5 = (pCVar3->min).x;
            pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar6 * -2 + 1) * 4);
            pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
          }
          fStack_b8 = fStack_13c + *unaff_EBP;
          fStack_b4 = fStack_138 + unaff_EBP[1];
          fStack_b0 = fStack_134 + unaff_EBP[2];
          fStack_70 = fStack_13c + *unaff_EBP;
          afStack_6c[(uint)bVar6 * -2] = afStack_cc[(uint)bVar6 * -2 + 6];
          afStack_6c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
               afStack_cc[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 7];
          fStack_d0 = fStack_70 * 0.5f;
          afStack_cc[0] = afStack_6c[0] * 0.5f;
          afStack_cc[1] = afStack_6c[1] * 0.5f;
          afStack_cc[2] = fStack_70 * 0.5f;
          afStack_cc[(uint)bVar6 * -2 + 3] = afStack_cc[(uint)bVar6 * -2];
          afStack_cc[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4] =
               afStack_cc[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
          if (aCStack_1e4 != (CVector3f *)(afStack_cc + 2)) {
            aCStack_1e4[0].x = afStack_cc[2];
            aCStack_1e4[0].y = afStack_cc[3];
            aCStack_1e4[0].z = fStack_bc;
          }
        }
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70(pCVar1,aCStack_1e4,&CStack_40);
        pCVar7 = &CStack_ac;
        CStack_ac.x = CStack_40.x;
        *(uint *)((int)&CStack_ac + (uint)bVar6 * -8 + 4) =
             *(uint *)((int)&CStack_40 + (uint)bVar6 * -8 + 4);
        *(uint *)((int)&CStack_ac + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
             *(uint *)((int)&CStack_40 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
        in_stack_fffffe10 = (CDemonActor *)0x57f4a2;
        core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                  (this_ptr->guard_zone_box_trigger,pCVar7,&CStack_4c);
        fStack_a0 = CStack_4c.x;
        afStack_9c[(uint)bVar6 * -2] = *(float *)((int)&CStack_4c + (uint)bVar6 * -8 + 4);
        afStack_9c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
             *(float *)((int)&CStack_4c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
        if (((local_178.max.x <= fStack_a0) && (local_178.max.y <= afStack_9c[0])) &&
           ((local_178.max.z <= afStack_9c[1] &&
            (((fStack_a0 <= fStack_160 && (afStack_9c[0] <= fStack_15c)) &&
             (afStack_9c[1] <= fStack_158)))))) {
          in_stack_fffffe10 = (CDemonActor *)0x57f559;
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                    ((CDemonActor *)this_ptr,&CStack_ac,&CStack_f4);
          CStack_64.x = CStack_f4.x;
          *(uint *)((int)&CStack_64 + (uint)bVar6 * -8 + 4) =
               *(uint *)((int)&CStack_f4 + (uint)bVar6 * -8 + 4);
          *(uint *)((int)&CStack_64 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
               *(uint *)((int)&CStack_f4 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
          core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005838f0(&CStack_64,&CStack_e8);
          CStack_94.x = CStack_e8.x;
          *(uint *)((int)aCStack_88 + (uint)bVar6 * -8 + -8) =
               *(uint *)((int)&CStack_e8 + (uint)bVar6 * -8 + 4);
          *(uint *)((int)aCStack_88 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + -4) =
               *(uint *)((int)&CStack_e8 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
          if (((-0.5235988f <= CStack_94.x) && (CStack_94.x <= 1.22173f)) &&
             (SQRT(CStack_94.z * CStack_94.z + CStack_94.x * CStack_94.x + CStack_94.y * CStack_94.y
                  ) <= SQRT(CStack_58.z * CStack_58.z +
                            CStack_58.x * CStack_58.x + CStack_58.y * CStack_58.y))) {
            if (&CStack_58 != &CStack_94) {
              CStack_58.x = CStack_94.x;
              CStack_58.y = CStack_94.y;
              CStack_58.z = CStack_94.z;
            }
            if (&CStack_dc != &CStack_ac) {
              CStack_dc.x = CStack_ac.x;
            }
          }
        }
      }
    }
    iStack_18 = iStack_18 + 1;
    iStack_20 = iStack_20 + 4;
  }
  if ((int)CStack_64.y < 0x42c60001) {
    core_turret_cpp_CTurret_aimAtTarget_FUN_0057f700(this_ptr,&CStack_e8,delta_time);
    if ((this_ptr->base).fire_cooldown_timer <= 0.0) {
      (*(((this_ptr->base).base.vtable._uc)->_uc).isGrabbable)
                ((CCharacter *)this_ptr,in_stack_fffffe10);
    }
    this_ptr->fire_sound_timer = 1.0;
    return;
  }
  core_turret_cpp_CTurret_updatePatrol_FUN_0057fa00(this_ptr,delta_time);
  return;
}
