// Name: core_heal.cpp_CHeal_fire_FUN_004d1a10
// Address: 004d1a10
// Address Range: [[004d1a10, 004d1c40]]
// Convention: __cdecl
// Signature: int __cdecl core_heal_cpp_CHeal_fire_FUN_004d1a10(CHeal *this_ptr)

#include "nocturne.h"

int __cdecl core_heal_cpp_CHeal_fire_FUN_004d1a10(CHeal *this_ptr)

{
  int iVar1;
  CDemonActor *this_ptr_00;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float afStackY_1034 [995];
  float fStack_88;
  float fStack_84;
  float fStack_80;
  float fStack_7c;
  float fStack_78;
  float fStack_74;
  CBoundingBox3D CStack_70;
  CVector3f CStack_58;
  float fStack_4c;
  float afStack_48 [2];
  CVector3f CStack_40;
  float fStack_34;
  float afStack_30 [2];
  CVector3f CStack_28;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float fStack_10;
  
  bVar4 = 0;
  CStack_40.x = g_ZeroVector.x;
  CStack_40.y = g_ZeroVector.y;
  CStack_40.z = g_ZeroVector.z;
  this_ptr->is_firing = 1;
  if (this_ptr->was_firing_prev_frame != 0) {
    return 0;
  }
  iVar1 = core_weapon_cpp_CWeapon_fire_FUN_0057b880(&this_ptr->base);
  if (iVar1 != 0) {
    this_ptr_00 = core_actor_cpp_castToClassHash_FUN_0040c840
                            ((this_ptr->base).carried_by_actor,g_CHeroClassInfo.name_hash);
    if (this_ptr_00 != (CDemonActor *)0x0) {
      this_ptr_00[0x1b].platform_orientation_delta.y =
           this_ptr_00[0x1b].platform_orientation_delta.y + 25.0f;
      if (0x42c80000 < (int)this_ptr_00[0x1b].platform_orientation_delta.y) {
        this_ptr_00[0x1b].platform_orientation_delta.y = 100.0;
      }
      if ((CLocation *)&CStack_58 != &this_ptr_00->location) {
        CStack_58.x = (this_ptr_00->location).position.x;
        CStack_58.y = (this_ptr_00->location).position.y;
        CStack_58.z = (this_ptr_00->location).position.z;
      }
      (*((this_ptr_00->vtable)._ub)->getBoundingBox)(this_ptr_00,&CStack_70);
      pCVar2 = &CStack_70;
      pfVar3 = &stack0xffffff78;
      for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
        *pfVar3 = (pCVar2->min).x;
        pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
        pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
      }
      fStack_4c = fStack_7c - fStack_88;
      afStack_48[0] = fStack_78 - fStack_84;
      afStack_48[1] = fStack_74 - fStack_80;
      fStack_34 = fStack_7c - fStack_88;
      afStack_30[(uint)bVar4 * -2] = afStack_48[(uint)bVar4 * -2];
      afStack_30[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
           afStack_48[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
      CStack_58.y = afStack_30[0] + 1.0 + CStack_58.y;
      iVar1 = 0;
      do {
        fStack_1c = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-5.0,5.0);
        CStack_28.x = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-5.0,5.0);
        fStack_14 = fStack_1c;
        CStack_28.y = -5.0;
        CStack_28.z = fStack_1c;
        if (&CStack_40 != (CVector3f *)(afStack_30 + 2)) {
          CStack_40.y = -5.0;
          CStack_40.z = fStack_1c;
          CStack_40.x = CStack_28.x;
        }
        iVar1 = iVar1 + 1;
        fStack_18 = CStack_28.x;
        fStack_10 = CStack_28.x;
        core_fire_cpp_CFireEffect_createSpark_FUN_004a23c0
                  (g_CFireEffect_PTR_005fc5a0,&CStack_58,&CStack_40,0x20000,0x10000,5,0xffff);
      } while (iVar1 < 0x10);
    }
    core_sound_cpp_CSound_playActorSound_FUN_005609d0
              (g_CSound_PTR_006045f8,(CDemonActor *)this_ptr,"wp_heal.wav",
               &(this_ptr->base).base.location.position);
    (this_ptr->base).fire_cooldown_timer = 3.0;
    return 1;
  }
  core_sound_cpp_CSound_playActorSound_FUN_005609d0
            (g_CSound_PTR_006045f8,(CDemonActor *)this_ptr,"wp_nomana.wav",
             &(this_ptr->base).base.location.position);
  (this_ptr->base).fire_cooldown_timer = 1.0;
  return 0;
}
