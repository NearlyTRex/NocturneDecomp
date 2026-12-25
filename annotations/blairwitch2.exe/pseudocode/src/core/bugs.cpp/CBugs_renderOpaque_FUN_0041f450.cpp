// Name: core_bugs.cpp_CBugs_renderOpaque_FUN_0041f450
// Address: 0041f450
// Address Range: [[0041f450, 0041f61e]]
// Convention: __cdecl
// Signature: int __cdecl core_bugs_cpp_CBugs_renderOpaque_FUN_0041f450(CBugs *this_ptr)

#include "nocturne.h"

int __cdecl core_bugs_cpp_CBugs_renderOpaque_FUN_0041f450(CBugs *this_ptr)

{
  int iVar1;
  CVector3f *translation;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int in_stack_00000008;
  float afStackY_1028 [1000];
  int skip_shadow_test;
  CBoundingBox3D CStack_70;
  CBoundingBox3D CStack_58;
  CVector3f CStack_40;
  float fStack_34;
  float afStack_30 [2];
  CVector3f CStack_28;
  int iStack_1c;
  CKeyFramedModelInstance *pCStack_18;
  SBug *pSStack_14;
  SBug *pSStack_10;
  CVector3f *pCStack_c;
  CLocation *pCStack_8;
  
  bVar4 = 0;
  if ((this_ptr->base).base.render_active == 0) {
    iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046b960
                      (g_CDemonRenderer_PTR_0060b280);
    if (iVar1 == 0) {
      core_actor_cpp_CDemonActor_setupRenderState_FUN_004089d0((CDemonActor *)this_ptr);
      skip_shadow_test = 0;
      (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_70)
      ;
      pCVar2 = &CStack_70;
      pCVar3 = &CStack_58;
      for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
        (pCVar3->min).x = (pCVar2->min).x;
        pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
        pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
      }
      iStack_1c = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041a840(&CStack_58,skip_shadow_test);
      if (iStack_1c != 0) {
        iVar1 = 0;
        if (0 < this_ptr->count) {
          pCStack_18 = this_ptr->models;
          pSStack_14 = this_ptr->bugs;
          pCStack_8 = &(this_ptr->base).base.base.location;
          pCStack_c = &this_ptr->bugs[0].orientation;
          translation = &this_ptr->bugs[0].position;
          do {
            pSStack_10 = pSStack_14 + iVar1;
            engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0046b350
                      (g_CDemonRenderer_PTR_0060b280,pCStack_c,translation);
            fStack_34 = (pCStack_8->position).x + translation->x;
            afStack_30[0] = (pCStack_8->position).y + translation->y;
            afStack_30[1] = (pCStack_8->position).z + translation->z;
            CStack_40.x = fStack_34;
            *(float *)((int)&CStack_40 + (uint)bVar4 * -8 + 4) = afStack_30[(uint)bVar4 * -2];
            *(float *)((int)&CStack_40 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
                 afStack_30[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
            if (&CStack_28 != &CStack_40) {
              CStack_28.x = CStack_40.x;
              CStack_28.y = CStack_40.y;
              CStack_28.z = CStack_40.z;
            }
            core_set_cpp_CDemonSet_cacheMirrorLighting_FUN_005344f0(g_CDemonSetPtr,&CStack_28);
            engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046b8e0
                      (g_CDemonRenderer_PTR_0060b280,0xffff);
            core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_0044fcc0
                      (pCStack_18 + pSStack_10->model_index,0.0,0x2e7);
            engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046b4a0(g_CDemonRenderer_PTR_0060b280);
            pCStack_8 = pCStack_8 + 4;
            iVar1 = iVar1 + 1;
            translation = (CVector3f *)&translation[5].y;
          } while (iVar1 < *(int *)(in_stack_00000008 + 0x10afc));
        }
        core_set_cpp_CDemonSet_cacheMirrorLighting_FUN_005344f0(g_CDemonSetPtr,(CVector3f *)0x0);
      }
      core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10((CDemonActor *)this_ptr);
      return iStack_1c;
    }
  }
  return 0;
}
