// Name: core_turret.cpp_CTurret_updatePatrol_FUN_005a3650
// Address: 005a3650
// Address Range: [[005a3650, 005a3809]]
// Convention: __cdecl
// Signature: void __cdecl core_turret_cpp_CTurret_updatePatrol_FUN_005a3650(CTurret *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_turret_cpp_CTurret_updatePatrol_FUN_005a3650(CTurret *this_ptr,float delta_time)

{
  CVector3f *target_pos;
  CDemonActor *this_ptr_00;
  float fVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  CBoundingBox3D *pCVar5;
  float *pfVar6;
  byte bVar7;
  float afStackY_1038 [1003];
  CDemonActor *in_stack_ffffff80;
  float fStack_7c;
  float fStack_78;
  float fStack_74;
  float fStack_6c;
  CBoundingBox3D local_68;
  CVector3f CStack_50;
  CVector3f CStack_44;
  float fStack_38;
  float afStack_34 [6];
  CVector3f *pCStack_1c;
  int iStack_18;
  float fStack_14;
  
  bVar7 = 0;
  if (this_ptr->fire_sound_timer <= 0.0) {
    if (this_ptr->guard_zone_box_trigger != (CDemonActor *)0x0) {
      target_pos = &this_ptr->patrol_target;
      iVar4 = core_turret_cpp_CTurret_aimAtTarget_FUN_005a3350
                        (this_ptr,target_pos,delta_time * (float)0.33333333333333298);
      if (iVar4 != 0) {
        (*((this_ptr->guard_zone_box_trigger->vtable)._ub)->getBoundingBox)
                  (this_ptr->guard_zone_box_trigger,&local_68);
        pCVar5 = &local_68;
        pfVar6 = (float *)&stack0xffffff80;
        for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
          *pfVar6 = (pCVar5->min).x;
          pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
          pfVar6 = pfVar6 + (uint)bVar7 * -2 + 1;
        }
        iStack_18 = 0;
        pfVar6 = (float *)((int)this_ptr + (uint)bVar7 * -8 + 0x850);
        fStack_38 = (this_ptr->patrol_target).x;
        pCStack_1c = target_pos;
        afStack_34[(uint)bVar7 * -2] = *pfVar6;
        afStack_34[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] = pfVar6[(uint)bVar7 * -2 + 1];
        while( true ) {
          afStack_34[2] = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(0.1,0.9);
          (this_ptr->patrol_target).x =
               (float)in_stack_ffffff80 * afStack_34[2] + (1.0 - afStack_34[2]) * fStack_74;
          fStack_14 = afStack_34[2];
          afStack_34[2] = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(0.1,0.9);
          this_ptr_00 = this_ptr->guard_zone_box_trigger;
          (this_ptr->patrol_target).y = fStack_7c;
          (this_ptr->patrol_target).z =
               fStack_78 * afStack_34[2] + (1.0 - afStack_34[2]) * fStack_6c;
          fStack_14 = afStack_34[2];
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                    (this_ptr_00,target_pos,&CStack_44);
          CStack_50.x = CStack_44.x;
          *(uint *)((int)&CStack_50 + (uint)bVar7 * -8 + 4) =
               *(uint *)((int)&CStack_44 + (uint)bVar7 * -8 + 4);
          *(uint *)((int)&CStack_50 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
               *(uint *)((int)&CStack_44 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
          if (target_pos != &CStack_50) {
            target_pos->x = CStack_50.x;
            (this_ptr->patrol_target).y = CStack_50.y;
            (this_ptr->patrol_target).z = CStack_50.z;
          }
          fVar1 = pCStack_1c->x - fStack_38;
          fVar3 = pCStack_1c->y - afStack_34[0];
          fVar2 = pCStack_1c->z - afStack_34[1];
          if (25.0f < fVar2 * fVar2 + fVar3 * fVar3 + fVar1 * fVar1) break;
          iStack_18 = iStack_18 + 1;
          if (4 < iStack_18) {
            return;
          }
        }
      }
    }
  }
  else if ((this_ptr->base).fire_cooldown_timer <= 0.0) {
    (*(((this_ptr->base).base.vtable._uc)->_uc).isGrabbable)
              ((CCharacter *)this_ptr,in_stack_ffffff80);
  }
  return;
}
