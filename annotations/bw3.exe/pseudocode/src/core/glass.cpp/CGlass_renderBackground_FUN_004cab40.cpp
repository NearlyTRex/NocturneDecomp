// Name: core_glass.cpp_CGlass_renderBackground_FUN_004cab40
// Address: 004cab40
// Address Range: [[004cab40, 004cacf8]]
// Convention: __cdecl
// Signature: void __cdecl core_glass_cpp_CGlass_renderBackground_FUN_004cab40(CGlass *this_ptr,int layer_flag)

#include "nocturne.h"

void __cdecl core_glass_cpp_CGlass_renderBackground_FUN_004cab40(CGlass *this_ptr,int layer_flag)

{
  CDemonRenderer *this_ptr_00;
  int iVar1;
  CVector3f *pCVar2;
  CVector3i *pCVar3;
  CGlass *pCVar4;
  CBoundingBox3D *pCVar5;
  SMRGLPrimitivePoly *poly;
  CBoundingBox3D *pCVar6;
  byte bVar7;
  int skip_shadow_test;
  SMRGLTextureBasic *texture;
  CBoundingBox3D CStack_3c;
  CBoundingBox3D CStack_24;
  
  bVar7 = 0;
  if (this_ptr->background_flag == 0) {
    if (((layer_flag != 0) && (this_ptr->shattered != 0)) && (this_ptr->mirror_flag != 0)) {
      core_glass_cpp_CGlass_renderBrokenGlass_FUN_004ca940(this_ptr);
      return;
    }
  }
  else if ((layer_flag != 0) || (this_ptr->pending_background_render != 0)) {
    this_ptr->pending_background_render = 0;
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0(&this_ptr->base);
    skip_shadow_test = 0;
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_24);
    pCVar5 = &CStack_24;
    pCVar6 = &CStack_3c;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      (pCVar6->min).x = (pCVar5->min).x;
      pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
      pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar7 * -2 + 1) * 4);
    }
    core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_3c,skip_shadow_test);
    if (this_ptr->shattered == 0) {
      texture = (SMRGLTextureBasic *)&this_ptr->glass_texture;
    }
    else {
      texture = &this_ptr->broken_texture;
    }
    engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0046e5e0
              (g_CDemonRenderer_PTR_005f2afc,texture);
    pCVar2 = this_ptr->broken_vertices;
    iVar1 = 0;
    pCVar3 = this_ptr->render_vertices;
    if (0 < this_ptr->broken_vertex_count) {
      do {
        pCVar3->x = (int)ROUND(pCVar2->x * 256.0f);
        pCVar3->y = (int)ROUND(pCVar2->y * 256.0f);
        pCVar3->z = (int)ROUND(pCVar2->z * 256.0f);
        iVar1 = iVar1 + 1;
        pCVar2 = pCVar2 + 1;
        pCVar3 = pCVar3 + 1;
      } while (iVar1 < this_ptr->broken_vertex_count);
    }
    iVar1 = 0;
    core_set_cpp_CDemonSet_rotateVerticies_FUN_00538ad0
              (g_CDemonSetPtr,this_ptr->broken_vertex_count,this_ptr->render_vertices);
    if (0 < this_ptr->broken_polygon_count) {
      poly = (SMRGLPrimitivePoly *)this_ptr->broken_quads;
      pCVar4 = this_ptr;
      do {
        pCVar4->broken_quads[0].base.surface_normal.A.i = 0;
        this_ptr_00 = g_CDemonRenderer_PTR_005f2afc;
        pCVar4->broken_quads[0].base.surface_normal.B.i = 0;
        iVar1 = iVar1 + 1;
        pCVar4->broken_quads[0].base.surface_normal.C.i = 0;
        pCVar4->broken_quads[0].base.surface_normal.D.i = 0;
        pCVar4 = (CGlass *)((pCVar4->base).orient_matrix.m + 1);
        engine_drender_cpp_CDemonRenderer_renderTexturedPoly_FUN_0046b8f0(this_ptr_00,poly,0xc1);
        poly = (SMRGLPrimitivePoly *)(poly->vertices + 4);
      } while (iVar1 < this_ptr->broken_polygon_count);
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
  }
  return;
}
