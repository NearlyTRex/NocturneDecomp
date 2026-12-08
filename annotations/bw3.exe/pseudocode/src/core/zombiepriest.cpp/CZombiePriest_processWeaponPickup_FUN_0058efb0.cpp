// Name: core_zombiepriest.cpp_CZombiePriest_processWeaponPickup_FUN_0058efb0
// Address: 0058efb0
// Address Range: [[0058efb0, 0058f497]]
// Convention: __cdecl
// Signature: int __cdecl core_zombiepriest_cpp_CZombiePriest_processWeaponPickup_FUN_0058efb0(CZombiePriest *this_ptr,float delta_time)

#include "nocturne.h"

int __cdecl core_zombiepriest_cpp_CZombiePriest_processWeaponPickup_FUN_0058efb0(CZombiePriest *this_ptr,float delta_time)

{
  CDemonActor *pCVar1;
  CDemonActor *pCVar2;
  int iVar3;
  CDeformableModelInstance *this_ptr_00;
  int iVar4;
  CLocation *pCVar5;
  CBoundingBox3D *pCVar6;
  CVector3f *pCVar7;
  byte bVar8;
  float afStackY_108c [988];
  CPathMap *path_map;
  float fVar9;
  float **scalar;
  float fVar10;
  CVector3f CStack_d4;
  CVector3f CStack_c8;
  CBoundingBox3D CStack_bc;
  CVector3f CStack_a4;
  float fStack_98;
  float afStack_94 [5];
  CVector3f CStack_80;
  CVector3f CStack_74;
  float afStack_68 [3];
  CVector3f CStack_5c;
  CVector3f CStack_50;
  CVector3f CStack_44;
  CVector3f CStack_38;
  int local_2c;
  CLocation *local_28;
  float *local_24;
  int local_20;
  int local_1c;
  float local_18;
  
  bVar8 = 0;
  if ((this_ptr->base).is_in_combat == 0) {
    fVar9 = this_ptr->idle_timer - delta_time;
    this_ptr->idle_timer = fVar9;
    if (0.0 < fVar9) {
      this_ptr->ai_idle_counter = this_ptr->ai_idle_counter + 1;
      local_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(5.0,10.0);
      this_ptr->idle_timer = local_18;
    }
    if (((this_ptr->base).base.model.part_data.visibility_flags
         [(this_ptr->base).base.carry_hands[1].secondary_bone_index] != 0) &&
       ((this_ptr->base).base.carry_hands[1].carry_actor == (CDemonActor *)0x0)) {
      if (0.0 < this_ptr->weapon_approach_timer) {
        fVar9 = this_ptr->weapon_approach_timer - delta_time;
        this_ptr->weapon_approach_timer = fVar9;
        if (fVar9 < 0.0) {
          this_ptr->weapon_approach_timer = 0.0;
          return 0;
        }
      }
      else {
        pCVar2 = this_ptr->target_weapon;
        pCVar5 = &(this_ptr->base).base.base.location;
        if (pCVar2 == (CDemonActor *)0x0) {
          local_2c = 0;
          local_24 = (float *)0x0;
          local_20 = 0;
          local_1c = 0;
          local_28 = pCVar5;
          while ((int)local_24 < g_CDemonSetPtr->actor_count) {
            pCVar2 = *(CDemonActor **)((int)g_CDemonSetPtr->actors + local_20);
            pCVar1 = (*((pCVar2->vtable)._ub)->getCarrier)(pCVar2);
            if ((pCVar1 == (CDemonActor *)0x0) &&
               (iVar4 = core_actor_cpp_isOfClass_FUN_0040c790(pCVar2,"CTommyGun"),
               iVar4 != 0)) {
              CStack_74.y = (pCVar2->location).position.x - *local_24;
              CStack_74.z = (pCVar2->location).position.y - local_24[1];
              afStack_68[0] = (pCVar2->location).position.z - local_24[2];
              afStack_94[0] = CStack_74.y;
              afStack_94[(uint)bVar8 * -2 + 1] = afStack_68[(uint)bVar8 * -2 + -1];
              afStack_94[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 2] =
                   afStack_68[(uint)bVar8 * -2 + (uint)bVar8 * -2];
              afStack_94[1] = afStack_94[1] * afStack_94[1] * afStack_94[1] * afStack_94[1];
              fVar9 = SQRT(afStack_94[2] * afStack_94[2] +
                           afStack_94[0] * afStack_94[0] + afStack_94[1] * afStack_94[1]);
              if (((float)5 <= fVar9) && ((int)fVar9 < 0x41700001)) {
                *(CDemonActor **)(&stack0xfffffefc + (int)local_18) = pCVar2;
                local_18 = (float)((int)local_18 + 4);
                local_28 = (CLocation *)((int)&(local_28->position).x + 1);
                if (0x27 < (int)local_18) break;
              }
            }
            local_20 = local_20 + 1;
            local_1c = local_1c + 4;
          }
          if (0 < local_2c) {
            iVar4 = core_actor_cpp_getRandomInt_FUN_0040cea0(0,local_2c + -1);
            pCVar2 = *(CDemonActor **)(&stack0xfffffefc + iVar4 * 4 + -4);
            this_ptr->weapon_approach_timer = -40.0;
            this_ptr->target_weapon = pCVar2;
            this_ptr->ai_idle_counter = this_ptr->ai_idle_counter + 1;
            core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                      (&(this_ptr->base).base.model.base,1,1);
            return 1;
          }
        }
        else {
          pCVar2 = (*((pCVar2->vtable)._ub)->getCarrier)(pCVar2);
          if (pCVar2 != (CDemonActor *)0x0) {
            this_ptr->target_weapon = (CDemonActor *)0x0;
            this_ptr->weapon_approach_timer = 0.0;
            core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                      (&(this_ptr->base).base.model.base,1,1);
            return 0;
          }
          fVar9 = (pCVar5->position).x - (this_ptr->target_weapon->location).position.x;
          fVar10 = (this_ptr->base).base.base.location.position.z -
                   (this_ptr->target_weapon->location).position.z;
          fVar9 = (float)5 -
                  SQRT(fVar10 * fVar10 + fVar9 * fVar9) * (float)0.33333333333333298;
          if (fVar9 < 1.0) {
            fVar9 = 1.0;
          }
          fVar9 = delta_time * fVar9 + this_ptr->weapon_approach_timer;
          iVar4 = -1;
          this_ptr->weapon_approach_timer = fVar9;
          if ((fVar9 < 0.0) &&
             (iVar3 = (*((this_ptr->target_weapon->vtable)._ub)->canPickup)
                                (this_ptr->target_weapon,(CDemonActor *)this_ptr), iVar3 == 3)) {
            pCVar2 = this_ptr->target_weapon;
            (*((pCVar2->vtable)._ub)->getBoundingBox)(pCVar2,&CStack_bc);
            scalar = &local_24;
            pCVar6 = &CStack_bc;
            pCVar7 = &CStack_d4;
            for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
              pCVar7->x = (pCVar6->min).x;
              pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
              pCVar7 = (CVector3f *)((int)pCVar7 + ((uint)bVar8 * -2 + 1) * 4);
            }
            local_24 = (float *)0x3f000000;
            core_bodypart_cpp_addVector_FUN_00416c50(&CStack_d4,&CStack_c8,&CStack_a4);
            CStack_50.x = CStack_a4.x;
            *(uint *)((int)&CStack_50 + (uint)bVar8 * -8 + 4) =
                 *(uint *)((int)&CStack_a4 + (uint)bVar8 * -8 + 4);
            *(uint *)((int)&CStack_50 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8) =
                 *(uint *)((int)&CStack_a4 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8);
            core_bodypart_cpp_scaleVector_FUN_00416bd0(&CStack_50,(float *)scalar,&CStack_5c);
            pCVar7 = &CStack_38;
            fStack_98 = CStack_5c.x;
            afStack_94[(uint)bVar8 * -2] = *(float *)((int)&CStack_5c + (uint)bVar8 * -8 + 4);
            afStack_94[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
                 *(float *)((int)&CStack_5c + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8);
            afStack_94[1] = CStack_d4.z + (float)0.40000000000000002;
            CStack_38.x = fStack_98;
            *(float *)((int)&CStack_38 + (uint)bVar8 * -8 + 4) = afStack_94[(uint)bVar8 * -2];
            *(float *)((int)&CStack_38 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8) =
                 afStack_94[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
            core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(pCVar2,pCVar7,&CStack_44);
            fVar10 = 0.034906585;
            fVar9 = 0.3;
            CStack_80.y = 0.0;
            CStack_80.z = 0.0;
            pCVar7 = &CStack_80;
            path_map = (CPathMap *)0x0;
            CStack_74.x = CStack_44.x;
            afStack_68[(uint)bVar8 * -2 + -2] = *(float *)((int)&CStack_44 + (uint)bVar8 * -8 + 4);
            afStack_68[(uint)bVar8 * -2 + (uint)bVar8 * -2 + -1] =
                 *(float *)((int)&CStack_44 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8);
            CStack_80.x = 1.5;
            iVar4 = core_charactr_cpp_CCharacter_walkToPoint_FUN_0042b9e0
                              ((CCharacter *)this_ptr,&CStack_74,path_map,pCVar7,fVar9,fVar10);
          }
          this_ptr_00 = &(this_ptr->base).base.model;
          if (-1 < iVar4) {
            if (iVar4 < 1) {
              return 1;
            }
            core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&this_ptr_00->base,7,1);
            return 1;
          }
          this_ptr->target_weapon = (CDemonActor *)0x0;
          this_ptr->weapon_approach_timer = 20.0;
          core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&this_ptr_00->base,1,1);
        }
      }
    }
  }
  return 0;
}
