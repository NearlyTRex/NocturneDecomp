// Name: core_glass.cpp_CGlass_renderBrokenGlass_FUN_004ac7c0
// Address: 004ac7c0
// Address Range: [[004ac7c0, 004ac9a8]]
// Convention: __cdecl
// Signature: void __cdecl core_glass_cpp_CGlass_renderBrokenGlass_FUN_004ac7c0(CGlass *this_ptr)

#include "nocturne.h"

void __cdecl core_glass_cpp_CGlass_renderBrokenGlass_FUN_004ac7c0(CGlass *this_ptr)

{
  CDemonRenderer *pCVar1;
  CBoundingBox3D *this_ptr_00;
  int iVar2;
  CGlass *pCVar3;
  CVector3f *pCVar4;
  SMRGLPrimitivePoly *poly;
  int iVar5;
  CBoundingBox3D local_28;
  CVector3i CStack_10;
  
  core_actor_cpp_CDemonActor_setupRenderState_FUN_00409f20(&this_ptr->base);
  iVar5 = 0;
  this_ptr_00 = (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_28);
  iVar5 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041ceb0(this_ptr_00,iVar5);
  if (iVar5 == 0) {
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00409f60(&this_ptr->base);
    return;
  }
  iVar5 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00461090(g_CDemonRenderer_PTR_005ae704)
  ;
  if (iVar5 == 0) {
    engine_drender_cpp_CDemonRenderer_captureTexture_FUN_00461eb0
              (g_CDemonRenderer_PTR_005ae704,&this_ptr->broken_texture);
  }
  else {
    engine_drender_cpp_CDemonRenderer_setShadowPass_FUN_00461070(g_CDemonRenderer_PTR_005ae704,0);
    engine_drender_cpp_CDemonRenderer_captureTexture_FUN_00461eb0
              (g_CDemonRenderer_PTR_005ae704,&this_ptr->broken_texture);
    engine_drender_cpp_CDemonRenderer_setShadowPass_FUN_00461070(g_CDemonRenderer_PTR_005ae704,1);
  }
  iVar5 = 0;
  if (0 < this_ptr->broken_vertex_count) {
    pCVar4 = this_ptr->broken_vertices;
    iVar2 = 0;
    do {
      CStack_10.x = (int)ROUND(pCVar4->x * 256.0f);
      CStack_10.y = (int)ROUND(pCVar4->y * 256.0f);
      CStack_10.z = (int)ROUND(pCVar4->z * 256.0f);
      engine_special_cpp_transformAndProjectPoint_FUN_0053075c
                ((SProjectedVertex *)
                 ((int)&(g_CDemonRenderer_PTR_005ae704->vertex_buffer_ptr->projected_vertex).
                        transformed_x + iVar2),&CStack_10);
      pCVar1 = g_CDemonRenderer_PTR_005ae704;
      *(uint *)((int)&g_CDemonRenderer_PTR_005ae704->vertex_buffer_ptr->r + iVar2) = 0xffff;
      *(uint *)((int)&pCVar1->vertex_buffer_ptr->g + iVar2) = 0xffff;
      *(uint *)((int)&pCVar1->vertex_buffer_ptr->b + iVar2) = 0xffff;
      iVar5 = iVar5 + 1;
      pCVar4 = pCVar4 + 1;
      iVar2 = iVar2 + 0x30;
    } while (iVar5 < this_ptr->broken_vertex_count);
  }
  engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_00461010
            (g_CDemonRenderer_PTR_005ae704,this_ptr->opacity);
  iVar5 = 0;
  if (0 < this_ptr->broken_polygon_count) {
    poly = (SMRGLPrimitivePoly *)this_ptr->broken_quads;
    pCVar3 = this_ptr;
    do {
      pCVar3->broken_quads[0].base.surface_normal.A.i = 0;
      pCVar3->broken_quads[0].base.surface_normal.B.i = 0;
      pCVar1 = g_CDemonRenderer_PTR_005ae704;
      pCVar3->broken_quads[0].base.surface_normal.C.i = 0;
      pCVar3->broken_quads[0].base.surface_normal.D.i = 0;
      engine_drender_cpp_CDemonRenderer_renderSolidTexturedPoly_FUN_0045fb00(pCVar1,poly);
      pCVar3 = (CGlass *)((pCVar3->base).orient_matrix.m + 1);
      iVar5 = iVar5 + 1;
      poly = (SMRGLPrimitivePoly *)(poly->vertices + 4);
    } while (iVar5 < this_ptr->broken_polygon_count);
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00409f60(&this_ptr->base);
  return;
}
