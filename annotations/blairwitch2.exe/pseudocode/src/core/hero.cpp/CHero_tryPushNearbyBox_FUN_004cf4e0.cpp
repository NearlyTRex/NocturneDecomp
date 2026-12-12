// Name: core_hero.cpp_CHero_tryPushNearbyBox_FUN_004cf4e0
// Address: 004cf4e0
// Address Range: [[004cf4e0, 004cf822]]
// Convention: __cdecl
// Signature: int __cdecl core_hero_cpp_CHero_tryPushNearbyBox_FUN_004cf4e0(CHero *this_ptr)

#include "nocturne.h"

int __cdecl core_hero_cpp_CHero_tryPushNearbyBox_FUN_004cf4e0(CHero *this_ptr)

{
  float fVar1;
  float fVar2;
  int iVar3;
  CDemonActor *this_ptr_00;
  uint uVar4;
  CBoxActor *this_ptr_01;
  CBoundingBox3D *pCVar5;
  float *pfVar6;
  byte bVar7;
  float afStackY_10b0 [1002];
  CVector3f *input_world_point;
  float local_f8;
  float fStack_f4;
  float fStack_f0;
  float fStack_ec;
  float fStack_e8;
  float fStack_e4;
  CBoundingBox3D local_e0;
  float fStack_c8;
  float afStack_c4 [4];
  float fStack_b4;
  CVector3f CStack_b0;
  CVector3f CStack_a4;
  CVector3f CStack_98;
  CVector3f CStack_8c;
  float fStack_80;
  float afStack_7c [4];
  float fStack_6c;
  float fStack_68;
  uint uStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  CVector3f CStack_38;
  CVector3f CStack_2c;
  int local_20;
  int local_1c;
  float fStack_18;
  
  bVar7 = 0;
  iVar3 = core_charactr_cpp_CCharacter_isCarryingAnything_FUN_00429180(&this_ptr->base);
  if (iVar3 != 0) {
    return 0;
  }
  if (this_ptr->pushed_object == (CBoxActor *)0x0) {
    local_1c = 0;
    for (local_20 = 0; local_20 < g_CDemonSetPtr->actor_count; local_20 = local_20 + 1) {
      this_ptr_01 = (CBoxActor *)
                    core_actor_cpp_castToClassHash_FUN_0040c8f0
                              (*(CDemonActor **)((int)g_CDemonSetPtr->actors + local_1c),
                               g_CBoxActorClassInfo.name_hash);
      if (((this_ptr_01 != (CBoxActor *)0x0) && (this_ptr_01->can_be_pushed != 0)) &&
         (this_ptr_01->pushed_by_actor == (CDemonActor *)0x0)) {
        (*((this_ptr_01->base).vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr_01,&local_e0);
        pCVar5 = &local_e0;
        pfVar6 = &stack0xffffff08;
        for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
          *pfVar6 = (pCVar5->min).x;
          pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
          pfVar6 = pfVar6 + (uint)bVar7 * -2 + 1;
        }
        fStack_c8 = local_f8 + fStack_ec;
        afStack_c4[0] = fStack_f4 + fStack_e8;
        afStack_c4[1] = fStack_f0 + fStack_e4;
        fStack_50 = local_f8 + fStack_ec;
        afStack_7c[(uint)bVar7 * -2 + 0xc] = afStack_c4[(uint)bVar7 * -2];
        afStack_7c[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 0xd] =
             afStack_c4[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
        fStack_44 = fStack_50 * 0.5f;
        fStack_40 = fStack_4c * 0.5f;
        fStack_3c = fStack_48 * 0.5f;
        CStack_2c.x = fStack_50 * 0.5f;
        *(float *)((int)&CStack_2c + (uint)bVar7 * -8 + 4) = afStack_7c[(uint)bVar7 * -2 + 0xf];
        *(float *)((int)&CStack_2c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
             afStack_7c[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 0x10];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
                  ((CDemonActor *)this_ptr_01,&CStack_2c,&CStack_98);
        input_world_point = &CStack_b0;
        CStack_b0.x = CStack_98.x;
        *(uint *)((int)&CStack_b0 + (uint)bVar7 * -8 + 4) =
             *(uint *)((int)&CStack_98 + (uint)bVar7 * -8 + 4);
        *(uint *)((int)&CStack_b0 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
             *(uint *)((int)&CStack_98 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
        core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                  ((CDemonActor *)this_ptr,input_world_point,&CStack_38);
        fVar2 = fStack_e8;
        fVar1 = fStack_ec;
        CStack_a4.x = CStack_38.x;
        *(uint *)((int)&CStack_a4 + (uint)bVar7 * -8 + 4) =
             *(uint *)((int)&CStack_38 + (uint)bVar7 * -8 + 4);
        *(uint *)((int)&CStack_a4 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
             *(uint *)((int)&CStack_38 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
        fStack_5c = fVar1 - local_f8;
        fStack_58 = fVar2 - fStack_f4;
        fStack_54 = fStack_e4 - fStack_f0;
        afStack_c4[2] = fVar1 - local_f8;
        afStack_c4[(uint)bVar7 * -2 + 3] = afStack_7c[(uint)bVar7 * -2 + 9];
        afStack_c4[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4] =
             afStack_7c[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 10];
        afStack_7c[2] = afStack_c4[2] * 0.5f;
        afStack_7c[3] = afStack_c4[3] * 0.5f;
        fStack_6c = fStack_b4 * 0.5f;
        fStack_68 = afStack_c4[2] * 0.5f;
        afStack_7c[(uint)bVar7 * -2 + 6] = afStack_7c[(uint)bVar7 * -2 + 3];
        afStack_7c[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 7] =
             afStack_7c[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4];
        uStack_64 = 0;
        if (((CStack_a4.z - SQRT(fStack_60 * fStack_60 + fStack_68 * fStack_68) <=
              (float)1.2) && (1.0 <= (double)CStack_a4.y)) &&
           ((double)CStack_a4.y <= 5)) {
          core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005838f0(&CStack_a4,&CStack_8c);
          fStack_80 = CStack_8c.x;
          afStack_7c[(uint)bVar7 * -2] = *(float *)((int)&CStack_8c + (uint)bVar7 * -8 + 4);
          afStack_7c[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
               *(float *)((int)&CStack_8c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
          fStack_18 = core_actor_cpp_normalizeAngleToPi_FUN_0040d0c0(afStack_7c[0]);
          if (ABS(fStack_18) <= (float)0.61086523818055505) {
            this_ptr->pushed_object = this_ptr_01;
            break;
          }
        }
      }
      local_1c = local_1c + 4;
    }
    if (this_ptr->pushed_object == (CBoxActor *)0x0) {
      return 0;
    }
    this_ptr_00 = core_actor_cpp_castToClassHash_FUN_0040c8f0
                            (&this_ptr->pushed_object->base,g_CBoxActorClassInfo.name_hash);
    if (this_ptr_00 != (CDemonActor *)0x0) {
      this_ptr_00[1].particle_systems[1].fade_timer = (float)this_ptr;
      uVar4 = (*((this_ptr_00->vtable)._ub)->playAmbientSound)
                        (this_ptr_00,(char *)&this_ptr_00[1].particle_systems[1].particles);
      this_ptr_00[1].particle_systems[1].standalone = uVar4;
    }
  }
  return 1;
}
