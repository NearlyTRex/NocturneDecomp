// Name: core_charactr.cpp_CCharacter_renderAttachedModels_FUN_0042f3c0
// Address: 0042f3c0
// Address Range: [[0042f3c0, 0042f4c9]]
// Convention: __cdecl
// Signature: void __cdecl core_charactr_cpp_CCharacter_renderAttachedModels_FUN_0042f3c0(CCharacter *this_ptr)

#include "nocturne.h"

void __cdecl core_charactr_cpp_CCharacter_renderAttachedModels_FUN_0042f3c0(CCharacter *this_ptr)

{
  int iVar1;
  SDamageDecal *pSVar2;
  int iVar3;
  CMatrix3x4f *pCVar4;
  CMatrix3x4f *pCVar5;
  byte bVar6;
  uint auStackY_1020 [991];
  CVector3f *translation;
  CMatrix3x4f local_98;
  CMatrix3x4f local_68;
  CVector3f local_38;
  CVector3f local_2c;
  CVector3f local_20;
  CMatrix3x4f *local_14;
  
  bVar6 = 0;
  iVar3 = 0;
  if (0 < this_ptr->damage_decal_count) {
    local_14 = (this_ptr->model).bone_transform.bone_model_matrices;
    pSVar2 = this_ptr->damage_decals;
    do {
      if ((this_ptr->model).part_data.visibility_flags[pSVar2->part_index] != 0) {
        core_xform_cpp_multiplyMatrix3x4_FUN_005b5200
                  (&pSVar2->transform,local_14 + pSVar2->bone_index,&local_98);
        pCVar4 = &local_98;
        pCVar5 = &local_68;
        for (iVar1 = 0xc; iVar1 != 0; iVar1 = iVar1 + -1) {
          pCVar5->m[0].w = *(float *)pCVar4;
          pCVar4 = (CMatrix3x4f *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
          pCVar5 = (CMatrix3x4f *)((int)pCVar5 + ((uint)bVar6 * -2 + 1) * 4);
        }
        core_xform_cpp_matrixToEulerAngles_FUN_005b5930(&local_68,&local_20);
        local_2c.x = local_68.m[0].z;
        local_2c.y = local_68.m[1].z;
        local_2c.z = local_68.m[2].z;
        translation = &local_2c;
        local_38.x = local_20.x;
        *(uint *)((int)&local_38 + (uint)bVar6 * -8 + 4) =
             *(uint *)((int)&local_20 + (uint)bVar6 * -8 + 4);
        *(uint *)((int)&local_38 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
             *(uint *)((int)&local_20 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
        engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_00483850
                  (g_CDemonRenderer_PTR_00612560,&local_38,translation);
        core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004688a0
                  (&g_StakeModelInstance,0.0,-1);
        engine_drender_cpp_CDemonRenderer_matrixPop_FUN_004839a0(g_CDemonRenderer_PTR_00612560);
      }
      iVar3 = iVar3 + 1;
      pSVar2 = pSVar2 + 1;
    } while (iVar3 < this_ptr->damage_decal_count);
  }
  return;
}
