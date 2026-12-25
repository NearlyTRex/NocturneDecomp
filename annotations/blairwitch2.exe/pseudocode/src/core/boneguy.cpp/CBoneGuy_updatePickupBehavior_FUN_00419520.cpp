// Name: core_boneguy.cpp_CBoneGuy_updatePickupBehavior_FUN_00419520
// Address: 00419520
// Address Range: [[00419520, 00419b40]]
// Convention: __cdecl
// Signature: int __cdecl core_boneguy_cpp_CBoneGuy_updatePickupBehavior_FUN_00419520(CBoneGuy *this_ptr,float delta_time)

#include "nocturne.h"

int __cdecl core_boneguy_cpp_CBoneGuy_updatePickupBehavior_FUN_00419520(CBoneGuy *this_ptr,float delta_time)

{
  CConsole *this_ptr_00;
  float *pfVar1;
  CDemonActor *pCVar2;
  CDemonActor *pCVar3;
  int iVar4;
  int iVar5;
  CDeformableModelInstance *this_ptr_01;
  int unaff_EBP;
  CBoundingBox3D *pCVar6;
  CVector3f *pCVar7;
  float *pfVar8;
  byte bVar9;
  float afStackY_10a8 [974];
  CPathMap *path_map;
  float fVar10;
  float **scalar;
  float max_distance;
  double dStack_154;
  float fStack_14c;
  uint auStack_148 [10];
  float fStack_120;
  float fStack_11c;
  float fStack_118;
  CBoundingBox3D CStack_108;
  CVector3f CStack_f0;
  CVector3f CStack_e4;
  CBoundingBox3D CStack_d8;
  float fStack_c0;
  float afStack_bc [4];
  float fStack_ac;
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  CVector3f CStack_9c;
  CVector3f CStack_90;
  float fStack_84;
  float afStack_80 [2];
  CVector3f CStack_78;
  CVector3f CStack_6c;
  float fStack_60;
  float afStack_5c [2];
  CVector3f CStack_54;
  CVector3f CStack_48;
  CVector3f CStack_3c;
  CLocation *local_30;
  int local_2c;
  float *local_28;
  float *local_24;
  float *local_1c;
  int local_18;
  float local_14;
  
  bVar9 = 0;
  fVar10 = this_ptr->search_timer - delta_time;
  this_ptr->search_timer = fVar10;
  if (0.0 < fVar10) {
    this_ptr->pickup_attempt_count = this_ptr->pickup_attempt_count + 1;
    local_14 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cf60(5.0,10.0);
    this_ptr->search_timer = local_14;
  }
  if ((this_ptr->base).base.carry_hands[1].carry_actor == (CDemonActor *)0x0) {
    if (this_ptr->pickup_cooldown <= 0.0) {
      pCVar3 = this_ptr->pickup_target;
      local_30 = &(this_ptr->base).base.base.location;
      if (pCVar3 != (CDemonActor *)0x0) {
        pCVar3 = (*((pCVar3->vtable)._ub)->getCarrier)(pCVar3);
        if (pCVar3 != (CDemonActor *)0x0) {
          engine_console_cpp_CConsole_printf_FUN_00436710
                    (g_CConsolePtr,"%s can't pick up %s, sombody else beat me to it!\n",this_ptr,
                     this_ptr->pickup_target);
          this_ptr->pickup_target = (CDemonActor *)0x0;
          this_ptr->pickup_cooldown = 0.0;
          core_motion_cpp_CMotionController_setDesiredState_FUN_00503620
                    (&(this_ptr->base).base.model.base,1,1);
          return 0;
        }
        iVar5 = -1;
        if (this_ptr->pickup_cooldown < 0.0) {
          iVar4 = (*((this_ptr->pickup_target->vtable)._ub)->canPickup)
                            (this_ptr->pickup_target,(CDemonActor *)this_ptr);
          if (iVar4 == 3) {
            pCVar3 = this_ptr->pickup_target;
            (*((pCVar3->vtable)._ub)->getBoundingBox)(pCVar3,&CStack_d8);
            local_28 = (float *)0x3f000000;
            scalar = &local_28;
            pCVar6 = &CStack_d8;
            pCVar7 = &CStack_f0;
            for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
              pCVar7->x = (pCVar6->min).x;
              pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar9 * -2 + 1) * 4);
              pCVar7 = (CVector3f *)((int)pCVar7 + ((uint)bVar9 * -2 + 1) * 4);
            }
            core_bodypart_cpp_addVector_FUN_00417ba0(&CStack_f0,&CStack_e4,&CStack_9c);
            CStack_3c.x = CStack_9c.x;
            *(uint *)((int)&CStack_3c + (uint)bVar9 * -8 + 4) =
                 *(uint *)((int)&CStack_9c + (uint)bVar9 * -8 + 4);
            *(uint *)((int)&CStack_3c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
                 *(uint *)((int)&CStack_9c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
            core_bodypart_cpp_scaleVector_FUN_00417b20(&CStack_3c,(float *)scalar,&CStack_54);
            pCVar7 = &CStack_78;
            fStack_84 = CStack_54.x;
            afStack_80[(uint)bVar9 * -2] = *(float *)((int)&CStack_54 + (uint)bVar9 * -8 + 4);
            afStack_80[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
                 *(float *)((int)&CStack_54 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
            afStack_80[1] = CStack_f0.z + (float)0.40000000000000002;
            CStack_78.x = fStack_84;
            *(float *)((int)&CStack_78 + (uint)bVar9 * -8 + 4) = afStack_80[(uint)bVar9 * -2];
            *(float *)((int)&CStack_78 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
                 afStack_80[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
            core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70(pCVar3,pCVar7,&CStack_48);
            max_distance = 0.0;
            pCVar7 = &CStack_6c;
            fVar10 = 0.0;
            path_map = (CPathMap *)0x0;
            CStack_90.x = CStack_48.x;
            *(uint *)((int)&CStack_90 + (uint)bVar9 * -8 + 4) =
                 *(uint *)((int)&CStack_48 + (uint)bVar9 * -8 + 4);
            *(uint *)((int)&CStack_90 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
                 *(uint *)((int)&CStack_48 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
            CStack_6c.x = 1.5;
            CStack_6c.y = 0.0;
            CStack_6c.z = 0.0;
            iVar5 = core_charactr_cpp_CCharacter_walkToPoint_FUN_00423000
                              ((CCharacter *)this_ptr,&CStack_90,path_map,pCVar7,fVar10,max_distance
                              );
          }
        }
        this_ptr_01 = &(this_ptr->base).base.model;
        if (-1 < iVar5) {
          if (iVar5 < 1) {
            return 1;
          }
          engine_console_cpp_CConsole_printf_FUN_00436710
                    (g_CConsolePtr,"%s beginning to pickup %s\n",this_ptr,
                     this_ptr->pickup_target);
          core_motion_cpp_CMotionController_setDesiredState_FUN_00503620(&this_ptr_01->base,7,1);
          return 1;
        }
        engine_console_cpp_CConsole_printf_FUN_00436710
                  (g_CConsolePtr,"%s can't pick up %s, giving up!!!!\n",this_ptr,
                   this_ptr->pickup_target);
        this_ptr->pickup_target = (CDemonActor *)0x0;
        this_ptr->pickup_cooldown = 20.0;
        core_motion_cpp_CMotionController_setDesiredState_FUN_00503620(&this_ptr_01->base,1,1);
        return 0;
      }
      local_28 = &fStack_120;
      local_2c = 0;
      local_24 = (float *)0x0;
      local_1c = (float *)0x0;
      local_18 = 0;
      while( true ) {
        if (g_CDemonSetPtr->actor_count <= (int)local_24) break;
        pCVar3 = *(CDemonActor **)((int)g_CDemonSetPtr->actors + local_2c);
        pCVar2 = (*((pCVar3->vtable)._ub)->getCarrier)(pCVar3);
        if (pCVar2 == (CDemonActor *)0x0) {
          iVar5 = (*((pCVar3->vtable)._ub)->canPickup)(pCVar3,(CDemonActor *)this_ptr);
          if (iVar5 == 3) {
            (*((pCVar3->vtable)._ub)->getBoundingBox)(pCVar3,&CStack_108);
            pfVar1 = local_1c;
            pCVar6 = &CStack_108;
            pfVar8 = &fStack_120;
            for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
              *pfVar8 = (pCVar6->min).x;
              pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar9 * -2 + 1) * 4);
              pfVar8 = pfVar8 + (uint)bVar9 * -2 + 1;
            }
            fStack_60 = *pfVar1 - fStack_120;
            afStack_5c[0] = pfVar1[1] - fStack_11c;
            afStack_5c[1] = pfVar1[2] - fStack_118;
            fStack_c0 = *pfVar1 - fStack_120;
            afStack_bc[(uint)bVar9 * -2] = afStack_5c[(uint)bVar9 * -2];
            afStack_bc[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
                 afStack_5c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
            if ((((fStack_c0 < 1.0) && (afStack_bc[0] < 1.0)) &&
                (dStack_154 = (double)afStack_bc[1], (float)2 < afStack_bc[1])) &&
               (dStack_154 < 6)) {
              iVar5 = core_actor_cpp_isOfClass_FUN_0040c840(pCVar3,"CBodyPart");
              if (iVar5 == 0) {
                fStack_a8 = (pCVar3->location).position.x - *local_24;
                fStack_a4 = (pCVar3->location).position.y - local_24[1];
                fStack_a0 = (pCVar3->location).position.z - local_24[2];
                afStack_bc[2] = fStack_a8;
                afStack_bc[(uint)bVar9 * -2 + 3] = afStack_bc[(uint)bVar9 * -2 + 6];
                afStack_bc[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 4] =
                     afStack_bc[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 7];
                afStack_bc[3] = afStack_bc[3] * afStack_bc[3] * afStack_bc[3] * afStack_bc[3];
                fStack_14c = SQRT(fStack_ac * fStack_ac +
                                  afStack_bc[2] * afStack_bc[2] + afStack_bc[3] * afStack_bc[3]);
                if (((float)5 <= fStack_14c) && ((int)fStack_14c < 0x41700001)) {
                  *(CDemonActor **)((int)auStack_148 + unaff_EBP) = pCVar3;
                  unaff_EBP = unaff_EBP + 4;
                  if (0x27 < unaff_EBP) break;
                }
              }
            }
          }
        }
        local_24 = (float *)((int)local_24 + 1);
        local_2c = local_2c + 4;
      }
      if (0 < local_18) {
        iVar5 = core_actor_cpp_getRandomInt_FUN_0040cfc0(0,local_18 + -1);
        this_ptr->pickup_target = *(CDemonActor **)((int)&dStack_154 + iVar5 * 4);
        this_ptr_00 = g_CConsolePtr;
        this_ptr->pickup_cooldown = -40.0;
        this_ptr->pickup_attempt_count = this_ptr->pickup_attempt_count + 1;
        engine_console_cpp_CConsole_printf_FUN_00436710
                  (this_ptr_00,"%s is going to try to pick up %s\n",this_ptr,this_ptr->pickup_target)
        ;
        return 1;
      }
    }
    else {
      fVar10 = this_ptr->pickup_cooldown - delta_time;
      this_ptr->pickup_cooldown = fVar10;
      if (fVar10 < 0.0) {
        this_ptr->pickup_cooldown = 0.0;
      }
    }
  }
  return 0;
}
