// Name: core_charactr.cpp_CCharacter_updateCarriedObjects_FUN_00431d10
// Address: 00431d10
// Address Range: [[00431d10, 00431fff]]
// Convention: __cdecl
// Signature: void __cdecl core_charactr_cpp_CCharacter_updateCarriedObjects_FUN_00431d10(CCharacter *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_charactr_cpp_CCharacter_updateCarriedObjects_FUN_00431d10(CCharacter *this_ptr,float delta_time)

{
  CDemonActor *pCVar1;
  float fVar2;
  SCarryHand *pSVar3;
  int iVar4;
  float *pfVar5;
  CMatrix3x4f *pCVar6;
  CMatrix3x4f *pCVar7;
  byte bVar8;
  float afStackY_1040 [9];
  CVector3f *apCStackY_101c [850];
  CVector3f *in_stack_fffffd38;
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
  float local_34;
  CVector3f *apCStack_30 [4];
  CMatrix3x4f *local_20;
  int local_1c;
  SCarryHand *local_18;
  
  bVar8 = 0;
  apCStack_30[3] = (CVector3f *)&(this_ptr->base).orient;
  apCStack_30[2] = &(this_ptr->base).location.position;
  local_20 = (this_ptr->model).bone_transform.bone_model_matrices;
  local_18 = this_ptr->carry_hands;
  local_1c = 0;
  do {
    pSVar3 = local_18;
    if (local_18->carry_actor != (CDemonActor *)0x0) {
      if (local_18->has_carry_offset == 0) {
        (*(((this_ptr->base).vtable._uc)->_uc).getCarryObjToBodyXForm)(this_ptr,local_1c,&local_178)
        ;
        pCVar6 = &local_178;
      }
      else {
        core_xform_cpp_multiplyMatrix3x4_FUN_005833e0
                  (&local_18->carry_offset,local_20 + local_18->bone_index,&local_148);
        pCVar6 = &local_148;
      }
      pCVar7 = &local_118;
      for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
        pCVar7->m[0].w = pCVar6->m[0].w;
        pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
        pCVar7 = (CMatrix3x4f *)((int)pCVar7 + ((uint)bVar8 * -2 + 1) * 4);
      }
      if (pSVar3->blend_factor < 1.0) {
        fVar2 = pSVar3->blend_speed * delta_time + pSVar3->blend_factor;
        pSVar3->blend_factor = fVar2;
        if (fVar2 <= 1.0) {
          core_xform_cpp_inverse_FUN_00584560(local_20 + pSVar3->bone_index,&local_1d8);
          pCVar6 = &local_1d8;
          pCVar7 = &local_268;
          for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
            pCVar7->m[0].w = pCVar6->m[0].w;
            pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
            pCVar7 = (CMatrix3x4f *)((int)pCVar7 + ((uint)bVar8 * -2 + 1) * 4);
          }
          core_xform_cpp_multiplyMatrix3x4_FUN_005833e0
                    (&local_118,&local_268,(CMatrix3x4f *)&stack0xfffffd38);
          pfVar5 = (float *)&stack0xfffffd38;
          pCVar6 = &local_298;
          for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
            pCVar6->m[0].w = *pfVar5;
            pfVar5 = pfVar5 + (uint)bVar8 * -2 + 1;
            pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
          }
          core_xform_cpp_lerpMatrix3x4_FUN_005854a0
                    (&pSVar3->initial_carry_transform,&local_298,pSVar3->blend_factor,&local_88);
          pCVar6 = &local_88;
          pCVar7 = &local_238;
          for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
            pCVar7->m[0].w = pCVar6->m[0].w;
            pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
            pCVar7 = (CMatrix3x4f *)((int)pCVar7 + ((uint)bVar8 * -2 + 1) * 4);
          }
          core_xform_cpp_multiplyMatrix3x4_FUN_005833e0
                    (&local_238,local_20 + pSVar3->bone_index,&local_208);
          pCVar6 = &local_208;
          pCVar7 = &local_118;
          for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
            pCVar7->m[0].w = pCVar6->m[0].w;
            pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
            pCVar7 = (CMatrix3x4f *)((int)pCVar7 + ((uint)bVar8 * -2 + 1) * 4);
          }
        }
        else {
          pSVar3->blend_factor = 1.0;
        }
      }
      core_xform_cpp_buildMatrixFromEulerAndPositionDirect_FUN_00583940
                (&local_e8,apCStack_30[2],apCStack_30[3]);
      core_xform_cpp_multiplyMatrix3x4_FUN_005833e0(&local_118,&local_e8,&local_b8);
      pCVar6 = &local_b8;
      pCVar7 = &local_1a8;
      for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
        pCVar7->m[0].w = pCVar6->m[0].w;
        pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
        pCVar7 = (CMatrix3x4f *)((int)pCVar7 + ((uint)bVar8 * -2 + 1) * 4);
      }
      core_xform_cpp_getTranslation_FUN_00584450(&local_1a8,&local_40);
      local_58 = local_40.x;
      local_54[(uint)bVar8 * -2] = *(float *)((int)&local_40 + (uint)bVar8 * -8 + 4);
      local_54[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
           *(float *)((int)&local_40 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8);
      pCVar1 = pSVar3->carry_actor;
      (pCVar1->location).position.x = local_58;
      (pCVar1->location).position.y = local_54[0];
      (pCVar1->location).position.z = local_54[1];
      core_xform_cpp_matrixToEulerAngles_FUN_00583b10(&local_1a8,in_stack_fffffd38);
      local_54[2] = local_34;
      local_54[(uint)bVar8 * -2 + 3] = (float)apCStack_30[(uint)bVar8 * -2];
      local_54[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 4] =
           (float)apCStack_30[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
      pCVar1 = pSVar3->carry_actor;
      if (&pCVar1->orient != (UOrientationVector *)(local_54 + 2)) {
        (pCVar1->orient).vec.x = local_54[2];
        (pCVar1->orient).vec.y = local_54[3];
        (pCVar1->orient).vec.z = local_44;
      }
      core_actor_cpp_CDemonActor_updateOrientationMatrix_FUN_004088f0(pSVar3->carry_actor);
    }
    local_1c = local_1c + 1;
    local_18 = local_18 + 1;
  } while (local_1c < 2);
  return;
}
