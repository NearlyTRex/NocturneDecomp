// Name: core_dynamite.cpp_CDynamite_process_FUN_0047b270
// Address: 0047b270
// Address Range: [[0047b270, 0047b463]]
// Convention: __cdecl
// Signature: void __cdecl core_dynamite_cpp_CDynamite_process_FUN_0047b270(CDynamite *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_dynamite_cpp_CDynamite_process_FUN_0047b270(CDynamite *this_ptr,float delta_time)

{
  float fVar1;
  CSound *this_ptr_00;
  int iVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_1038 [985];
  CBoundingBox3D CStack_b0;
  CBoundingBox3D CStack_98;
  float afStack_80 [5];
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float afStack_4c [2];
  CVector3f CStack_44;
  float fStack_38;
  float afStack_34 [2];
  CVector3f CStack_2c;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  
  bVar5 = 0;
  core_weapon_cpp_CWeapon_process_FUN_0057b160(&this_ptr->base,delta_time);
  if (0.0 <= this_ptr->fuse_timer) {
    fVar1 = this_ptr->fuse_timer - delta_time;
    this_ptr->fuse_timer = fVar1;
    this_ptr_00 = g_CSound_PTR_006045f8;
    if (fVar1 < 0.0) {
      this_ptr->fuse_timer = 0.0;
      core_sound_cpp_CSound_killSound_FUN_00560b00(this_ptr_00,this_ptr->sfx_handle);
      this_ptr->sfx_handle = 0;
    }
    else {
      iVar2 = core_actor_cpp_randomChance_FUN_0040cf40
                        ((delta_time * (float)5 * fVar1) / 3.5f);
      if (iVar2 != 0) {
        (*((this_ptr->base).base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_b0);
        pCVar3 = &CStack_b0;
        pfVar4 = &fStack_68;
        for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
          *pfVar4 = (pCVar3->min).x;
          pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
          pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
        }
        fStack_20 = fStack_68 + fStack_5c;
        fStack_1c = fStack_64 + fStack_58;
        fStack_18 = fStack_60 + fStack_54;
        fStack_38 = fStack_68 + fStack_5c;
        afStack_34[(uint)bVar5 * -2] = afStack_34[(uint)bVar5 * -2 + 6];
        afStack_34[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
             afStack_34[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 7];
        fStack_50 = fStack_38 * 0.5f;
        afStack_4c[0] = afStack_34[0] * 0.5f;
        afStack_4c[1] = afStack_34[1] * 0.5f;
        CStack_44.x = fStack_38 * 0.5f;
        *(float *)((int)&CStack_44 + (uint)bVar5 * -8 + 4) = afStack_4c[(uint)bVar5 * -2];
        *(float *)((int)&CStack_44 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
             afStack_4c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
        (*((this_ptr->base).base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_98);
        pCVar3 = &CStack_98;
        pfVar4 = afStack_80;
        for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
          *pfVar4 = (pCVar3->min).x;
          pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
          pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
        }
        CStack_44.z = fStack_6c;
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                  ((CDemonActor *)this_ptr,&CStack_44,(CVector3f *)(afStack_34 + 8));
        CStack_2c.x = fStack_14;
        afStack_34[(uint)bVar5 * -2 + 3] = *(float *)(&stack0xfffffff0 + (uint)bVar5 * -8);
        afStack_34[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
             *(float *)(&stack0xfffffff4 + (uint)bVar5 * -8 + (uint)bVar5 * -8);
        if (&CStack_44 != (CVector3f *)(afStack_34 + 2)) {
          CStack_44.x = CStack_2c.x;
          CStack_44.y = CStack_2c.y;
          CStack_44.z = CStack_2c.z;
        }
        core_fire_cpp_CFireEffect_createSpark_FUN_004a23c0
                  (g_CFireEffect_PTR_005fc5a0,&CStack_44,(CVector3f *)0x0,0x4000,0x10000,0,0xffff);
        return;
      }
    }
  }
  return;
}
