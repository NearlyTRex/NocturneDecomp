// Name: core_glass.cpp_CGlass_renderBrokenGlass_FUN_004ca940
// Address: 004ca940
// Address Range: [[004ca940, 004cab3a]]
// Convention: __cdecl
// Signature: void __cdecl core_glass_cpp_CGlass_renderBrokenGlass_FUN_004ca940(CGlass *this_ptr)

#include "nocturne.h"

void __cdecl core_glass_cpp_CGlass_renderBrokenGlass_FUN_004ca940(CGlass *this_ptr)

{
  CDemonRenderer *pCVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  CGlass *pCVar4;
  CBoundingBox3D *pCVar5;
  CVector3f *pCVar6;
  SMRGLPrimitivePoly *poly;
  byte bVar7;
  int iVar8;
  CBoundingBox3D local_48;
  CBoundingBox3D local_30;
  CVector3i CStack_18;
  
  bVar7 = 0;
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0(&this_ptr->base);
  iVar8 = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_30);
  pCVar3 = &local_30;
  pCVar5 = &local_48;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    (pCVar5->min).x = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar7 * -2 + 1) * 4);
    pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
  }
  iVar2 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&local_48,iVar8);
  if (iVar2 == 0) {
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
    return;
  }
  iVar2 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046d540(g_CDemonRenderer_PTR_005f2afc)
  ;
  if (iVar2 == 0) {
    engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0046e5e0
              (g_CDemonRenderer_PTR_005f2afc,&this_ptr->broken_texture);
  }
  else {
    engine_drender_cpp_CDemonRenderer_setShadowPass_FUN_0046d520(g_CDemonRenderer_PTR_005f2afc,0);
    engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0046e5e0
              (g_CDemonRenderer_PTR_005f2afc,&this_ptr->broken_texture);
    engine_drender_cpp_CDemonRenderer_setShadowPass_FUN_0046d520(g_CDemonRenderer_PTR_005f2afc,1);
  }
  iVar2 = 0;
  if (0 < this_ptr->broken_vertex_count) {
    pCVar6 = this_ptr->broken_vertices;
    iVar8 = 0;
    do {
      CStack_18.x = (int)ROUND(pCVar6->x * 256.0f);
      CStack_18.y = (int)ROUND(pCVar6->y * 256.0f);
      CStack_18.z = (int)ROUND(pCVar6->z * 256.0f);
      engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                ((SProjectedVertex *)
                 ((int)&(g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->projected_vertex).
                        transformed_x + iVar8),&CStack_18);
      pCVar1 = g_CDemonRenderer_PTR_005f2afc;
      *(uint *)((int)&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->r + iVar8) = 0xffff;
      *(uint *)((int)&pCVar1->vertex_buffer_ptr->g + iVar8) = 0xffff;
      *(uint *)((int)&pCVar1->vertex_buffer_ptr->b + iVar8) = 0xffff;
      iVar2 = iVar2 + 1;
      pCVar6 = pCVar6 + 1;
      iVar8 = iVar8 + 0x30;
    } while (iVar2 < this_ptr->broken_vertex_count);
  }
  engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046d4c0
            (g_CDemonRenderer_PTR_005f2afc,this_ptr->opacity);
  iVar2 = 0;
  if (0 < this_ptr->broken_polygon_count) {
    poly = (SMRGLPrimitivePoly *)this_ptr->broken_quads;
    pCVar4 = this_ptr;
    do {
      pCVar4->broken_quads[0].base.surface_normal.A.i = 0;
      pCVar4->broken_quads[0].base.surface_normal.B.i = 0;
      pCVar1 = g_CDemonRenderer_PTR_005f2afc;
      pCVar4->broken_quads[0].base.surface_normal.C.i = 0;
      pCVar4->broken_quads[0].base.surface_normal.D.i = 0;
      engine_drender_cpp_CDemonRenderer_renderSolidTexturedPoly_FUN_0046bf90(pCVar1,poly);
      pCVar4 = (CGlass *)((pCVar4->base).orient_matrix.m + 1);
      iVar2 = iVar2 + 1;
      poly = (SMRGLPrimitivePoly *)(poly->vertices + 4);
    } while (iVar2 < this_ptr->broken_polygon_count);
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
  return;
}
