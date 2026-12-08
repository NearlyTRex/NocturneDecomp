// Name: core_curtain.cpp_CCurtain_renderMesh_FUN_00448060
// Address: 00448060
// Address Range: [[00448060, 0044835d]]
// Convention: __cdecl
// Signature: int __cdecl core_curtain_cpp_CCurtain_renderMesh_FUN_00448060(CCurtain *this_ptr)

#include "nocturne.h"

int __cdecl core_curtain_cpp_CCurtain_renderMesh_FUN_00448060(CCurtain *this_ptr)

{
  int *input_vertices;
  bool bVar1;
  CDemonRenderer *this_ptr_00;
  int iVar2;
  int *piVar3;
  SCurtainVertex *pSVar4;
  SMRGLPrimitivePoly *pSVar5;
  CBoundingBox3D *pCVar6;
  CBoundingBox3D *pCVar7;
  byte bVar8;
  int skip_shadow_test;
  CBoundingBox3D CStack_70;
  CBoundingBox3D CStack_58;
  CBoundingBox3D CStack_40;
  CBoundingBox3D CStack_28;
  int iStack_10;
  
  bVar8 = 0;
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0(&this_ptr->base);
  skip_shadow_test = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_70);
  pCVar6 = &CStack_70;
  pCVar7 = &CStack_58;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    (pCVar7->min).x = (pCVar6->min).x;
    pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
    pCVar7 = (CBoundingBox3D *)((int)pCVar7 + ((uint)bVar8 * -2 + 1) * 4);
  }
  iStack_10 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_58,skip_shadow_test);
  this_ptr_00 = g_CDemonRenderer_PTR_005f2afc;
  if (iStack_10 == 0) goto LAB_0044834a;
  this_ptr->is_visible = 1;
  iVar2 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046d540(this_ptr_00);
  if (((iVar2 != 0) && (this_ptr->cinched_top != 0)) && (this_ptr->needs_update == 0)) {
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_40);
    pCVar6 = &CStack_40;
    pCVar7 = &CStack_28;
    for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
      (pCVar7->min).x = (pCVar6->min).x;
      pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
      pCVar7 = (CBoundingBox3D *)((int)pCVar7 + ((uint)bVar8 * -2 + 1) * 4);
    }
    core_box_cpp_CBoundingBox3D_render_FUN_0041e9b0(&CStack_28);
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
    return 1;
  }
  engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046d4c0
            (g_CDemonRenderer_PTR_005f2afc,this_ptr->opacity);
  iVar2 = 0;
  engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0046e5e0
            (g_CDemonRenderer_PTR_005f2afc,&this_ptr->curtain_texture);
  pSVar4 = this_ptr->vertices;
  input_vertices = (this_ptr->mesh).vertex_positions_fixed;
  piVar3 = input_vertices;
  if (0 < this_ptr->vertex_count) {
    do {
      *piVar3 = (int)ROUND((pSVar4->local_position).x * 256.0f);
      piVar3[1] = (int)ROUND((pSVar4->local_position).y * 256.0f);
      piVar3[2] = (int)ROUND((pSVar4->local_position).z * 256.0f);
      iVar2 = iVar2 + 1;
      pSVar4 = pSVar4 + 1;
      piVar3 = piVar3 + 3;
    } while (iVar2 < this_ptr->vertex_count);
  }
  core_set_cpp_CDemonSet_rotateVerticies_FUN_00538ad0
            (g_CDemonSetPtr,this_ptr->vertex_count,(CVector3i *)input_vertices);
  engine_drender_cpp_CDemonRenderer_setRenderingState_FUN_0046d460(g_CDemonRenderer_PTR_005f2afc,1);
  bVar1 = 0 < g_RelativeZ;
  if (this_ptr->cinched_top == 0) {
    bVar1 = true;
LAB_004481b4:
    pSVar5 = (SMRGLPrimitivePoly *)(this_ptr->mesh).front_faces;
    core_set_cpp_CDemonSet_lightVerticies_FUN_00538dd0
              (g_CDemonSetPtr,this_ptr->vertex_count,
               (this_ptr->mesh).grid_cols * (this_ptr->mesh).grid_rows * 2,pSVar5,
               (CVector3i *)(this_ptr->mesh).vertex_positions_fixed,4,(CVector3i *)0x0);
    if (this_ptr->opacity < 0xfde9) {
      for (iVar2 = 0; iVar2 < (this_ptr->mesh).grid_cols * (this_ptr->mesh).grid_rows * 2;
          iVar2 = iVar2 + 1) {
        engine_drender_cpp_CDemonRenderer_renderBlendedPoly_FUN_0046c800
                  (g_CDemonRenderer_PTR_005f2afc,pSVar5);
        pSVar5 = (SMRGLPrimitivePoly *)(pSVar5->vertices + 4);
      }
    }
    else {
      core_set_cpp_CDemonSet_renderPrimitiveBatch_FUN_0053ab80
                (g_CDemonSetPtr,(SMRGLPrimitiveQuad *)pSVar5,
                 (this_ptr->mesh).grid_cols * (this_ptr->mesh).grid_rows * 2,-1);
    }
  }
  else if (g_RelativeZ < 0) goto LAB_004481b4;
  if (bVar1) {
    pSVar5 = (SMRGLPrimitivePoly *)(this_ptr->mesh).back_faces;
    core_set_cpp_CDemonSet_lightVerticies_FUN_00538dd0
              (g_CDemonSetPtr,this_ptr->vertex_count,
               (this_ptr->mesh).grid_cols * (this_ptr->mesh).grid_rows * 2,pSVar5,
               (CVector3i *)(this_ptr->mesh).vertex_positions_fixed,4,(CVector3i *)0x0);
    if (this_ptr->opacity < 0xfde9) {
      for (iVar2 = 0; iVar2 < (this_ptr->mesh).grid_cols * (this_ptr->mesh).grid_rows * 2;
          iVar2 = iVar2 + 1) {
        engine_drender_cpp_CDemonRenderer_renderBlendedPoly_FUN_0046c800
                  (g_CDemonRenderer_PTR_005f2afc,pSVar5);
        pSVar5 = (SMRGLPrimitivePoly *)(pSVar5->vertices + 4);
      }
    }
    else {
      core_set_cpp_CDemonSet_renderPrimitiveBatch_FUN_0053ab80
                (g_CDemonSetPtr,(SMRGLPrimitiveQuad *)pSVar5,
                 (this_ptr->mesh).grid_cols * (this_ptr->mesh).grid_rows * 2,-1);
    }
  }
  engine_drender_cpp_CDemonRenderer_setRenderingState_FUN_0046d460(g_CDemonRenderer_PTR_005f2afc,0);
LAB_0044834a:
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
  return iStack_10;
}
