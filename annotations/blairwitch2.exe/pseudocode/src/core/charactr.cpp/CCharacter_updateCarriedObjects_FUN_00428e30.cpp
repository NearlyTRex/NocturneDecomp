// Name: core_charactr.cpp_CCharacter_updateCarriedObjects_FUN_00428e30
// Address: 00428e30
// Address Range: [[00428e30, 0042911f]]
// Convention: __cdecl
// Signature: void __cdecl core_charactr_cpp_CCharacter_updateCarriedObjects_FUN_00428e30(CCharacter *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_charactr_cpp_CCharacter_updateCarriedObjects_FUN_00428e30(CCharacter *this_ptr,float delta_time)

{
  CDemonActor *pCVar1;
  float fVar2;
  SCarryHand *pSVar3;
  int iVar4;
  CMatrix3x4f *pCVar5;
  CMatrix3x4f *pCVar6;
  byte bVar7;
  float afStackY_1040 [859];
  CMatrix3x4f local_2c8;
  CMatrix3x4f local_298;
  CMatrix3x4f local_268;
  CMatrix3x4f local_238;
  CMatrix3x4f local_208;
  CMatrix3x4f local_1d8;
  CMatrix3x4f local_1a8;
  CMatrix3x4f local_178;
  CMatrix3x4f local_148;
  CMatrix3x4f local_118;
  CMatrix3x4f local_e8;
  CMatrix3x4f local_b8;
  CMatrix3x4f local_88;
  float local_58;
  float local_54 [4];
  float local_44;
  CVector3f local_40;
  CVector3f local_34;
  CVector3f *local_28;
  CVector3f *local_24;
  CMatrix3x4f *local_20;
  int local_1c;
  SCarryHand *local_18;
  
  bVar7 = 0;
  local_24 = (CVector3f *)&(this_ptr->base).orient;
  local_28 = &(this_ptr->base).location.position;
  local_20 = (this_ptr->model).bone_transform.bone_model_matrices;
  local_18 = this_ptr->carry_hands;
  local_1c = 0;
  do {
    pSVar3 = local_18;
    if (local_18->carry_actor != (CDemonActor *)0x0) {
      if (local_18->has_carry_offset == 0) {
        (*(((this_ptr->base).vtable._uc)->_uc).getCarryObjToBodyXForm)(this_ptr,local_1c,&local_178)
        ;
        pCVar5 = &local_178;
      }
      else {
        core_xform_cpp_multiplyMatrix3x4_FUN_005916b0
                  (&local_18->carry_offset,local_20 + local_18->bone_index,&local_148);
        pCVar5 = &local_148;
      }
      pCVar6 = &local_118;
      for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
        pCVar6->m[0].w = pCVar5->m[0].w;
        pCVar5 = (CMatrix3x4f *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
        pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar7 * -2 + 1) * 4);
      }
      if (pSVar3->blend_factor < 1.0) {
        fVar2 = pSVar3->blend_speed * delta_time + pSVar3->blend_factor;
        pSVar3->blend_factor = fVar2;
        if (fVar2 <= 1.0) {
          core_xform_cpp_inverse_FUN_00592830(local_20 + pSVar3->bone_index,&local_1d8);
          pCVar5 = &local_1d8;
          pCVar6 = &local_268;
          for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
            pCVar6->m[0].w = pCVar5->m[0].w;
            pCVar5 = (CMatrix3x4f *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
            pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar7 * -2 + 1) * 4);
          }
          core_xform_cpp_multiplyMatrix3x4_FUN_005916b0(&local_118,&local_268,&local_2c8);
          pCVar5 = &local_2c8;
          pCVar6 = &local_298;
          for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
            pCVar6->m[0].w = *(float *)pCVar5;
            pCVar5 = (CMatrix3x4f *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
            pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar7 * -2 + 1) * 4);
          }
          core_xform_cpp_lerpMatrix3x4_FUN_00593770
                    (&pSVar3->initial_carry_transform,&local_298,pSVar3->blend_factor,&local_88);
          pCVar5 = &local_88;
          pCVar6 = &local_238;
          for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
            pCVar6->m[0].w = pCVar5->m[0].w;
            pCVar5 = (CMatrix3x4f *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
            pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar7 * -2 + 1) * 4);
          }
          core_xform_cpp_multiplyMatrix3x4_FUN_005916b0
                    (&local_238,local_20 + pSVar3->bone_index,&local_208);
          pCVar5 = &local_208;
          pCVar6 = &local_118;
          for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
            pCVar6->m[0].w = pCVar5->m[0].w;
            pCVar5 = (CMatrix3x4f *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
            pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar7 * -2 + 1) * 4);
          }
        }
        else {
          pSVar3->blend_factor = 1.0;
        }
      }
      core_xform_cpp_buildMatrixFromEulerAndPositionDirect_FUN_00591c10(&local_e8,local_28,local_24)
      ;
      core_xform_cpp_multiplyMatrix3x4_FUN_005916b0(&local_118,&local_e8,&local_b8);
      pCVar5 = &local_b8;
      pCVar6 = &local_1a8;
      for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
        pCVar6->m[0].w = pCVar5->m[0].w;
        pCVar5 = (CMatrix3x4f *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
        pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar7 * -2 + 1) * 4);
      }
      core_xform_cpp_getTranslation_FUN_00592720(&local_1a8,&local_40);
      local_58 = local_40.x;
      local_54[(uint)bVar7 * -2] = *(float *)((int)&local_40 + (uint)bVar7 * -8 + 4);
      local_54[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
           *(float *)((int)&local_40 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
      pCVar1 = pSVar3->carry_actor;
      (pCVar1->location).position.x = local_58;
      (pCVar1->location).position.y = local_54[0];
      (pCVar1->location).position.z = local_54[1];
      core_xform_cpp_matrixToEulerAngles_FUN_00591de0(&local_1a8,&local_34);
      local_54[2] = local_34.x;
      local_54[(uint)bVar7 * -2 + 3] = *(float *)((int)&local_34 + (uint)bVar7 * -8 + 4);
      local_54[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4] =
           *(float *)((int)&local_34 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
      pCVar1 = pSVar3->carry_actor;
      if (&pCVar1->orient != (UOrientationVector *)(local_54 + 2)) {
        (pCVar1->orient).vec.x = local_54[2];
        (pCVar1->orient).vec.y = local_54[3];
        (pCVar1->orient).vec.z = local_44;
      }
      core_actor_cpp_CDemonActor_updateOrientationMatrix_FUN_00408ae0(pSVar3->carry_actor);
    }
    local_1c = local_1c + 1;
    local_18 = local_18 + 1;
  } while (local_1c < 2);
  return;
}
