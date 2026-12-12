// Name: core_flies.cpp_CFlies_renderOpaque_FUN_004c0080
// Address: 004c0080
// Address Range: [[004c0080, 004c04ad]]
// Convention: __cdecl
// Signature: int __cdecl core_flies_cpp_CFlies_renderOpaque_FUN_004c0080(CFlies *this_ptr)

#include "nocturne.h"

int __cdecl core_flies_cpp_CFlies_renderOpaque_FUN_004c0080(CFlies *this_ptr)

{
  short *psVar1;
  CDemonRenderer *pCVar2;
  SFly *pSVar3;
  int iVar4;
  uint uVar5;
  uint *puVar6;
  float (*out_basis) [8];
  SRenderVertex *pSVar7;
  SRenderVertex *vertices;
  uint *puVar8;
  SRenderVertex *pSVar9;
  byte bVar10;
  double dVar11;
  float afStackY_1028 [980];
  int iVar12;
  byte auStack_c0 [96];
  byte auStack_60 [24];
  int iStack_48;
  int iStack_44;
  float fStack_40;
  float afStack_3c [2];
  CVector3f CStack_34;
  int iStack_24;
  int iStack_20;
  SFly *pSStack_1c;
  int iStack_14;
  
  bVar10 = 0;
  iVar4 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00483e60(g_CDemonRenderer_PTR_00612560)
  ;
  if (iVar4 != 0) {
    return 0;
  }
  this_ptr->is_visible = 0;
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087b0(&this_ptr->base);
  iVar12 = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)
            (&this_ptr->base,(CBoundingBox3D *)(auStack_c0 + 0x48));
  puVar6 = (uint *)(auStack_c0 + 0x48);
  puVar8 = (uint *)auStack_60;
  for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
    *puVar8 = *puVar6;
    puVar6 = puVar6 + (uint)bVar10 * -2 + 1;
    puVar8 = puVar8 + (uint)bVar10 * -2 + 1;
  }
  iStack_24 = core_box_cpp_CBoundingBox3D_isVisible_FUN_004207b0
                        ((CBoundingBox3D *)auStack_60,iVar12);
  iVar4 = g_FliesInitialized;
  if (iStack_24 != 0) {
    this_ptr->is_visible = 1;
    if (iVar4 == 0) {
      out_basis = g_SplineBasisTable;
      iVar4 = 0;
      do {
        iVar12 = iVar4 + 1;
        iStack_14 = iVar4;
        core_spline_cpp_computeSplineBasis_FUN_00583d60
                  (*out_basis,((float)iVar4 + (float)0.5) * (float)0.015625,
                   0.0);
        out_basis = out_basis + 1;
        iVar4 = iVar12;
      } while (iVar12 < 0x40);
      g_FliesInitialized = 1;
    }
    pCVar2 = g_CDemonRenderer_PTR_00612560;
    if (g_INT_01c50948 == 0) {
      engine_drender_cpp_CDemonRenderer_setRGBAColor_FUN_00483cf0
                (g_CDemonRenderer_PTR_00612560,0,0,0);
      uVar5 = g_PerspectiveReciprocal >> 8;
      g_FlyBlendColor = uVar5 | uVar5 << 8 | uVar5 << 0x10;
      g_FlyInvBlendColor = g_FlyBlendColor ^ 0xffffff;
    }
    else {
      auStack_c0._4_4_ = 3;
      auStack_c0._20_4_ = 0;
      auStack_c0._16_4_ = 0;
      auStack_c0._12_4_ = 0;
      auStack_c0._8_4_ = 0;
      auStack_c0._24_4_ = 0;
      auStack_c0._28_4_ = 0x800000;
      auStack_c0._32_4_ = 0x800000;
      auStack_c0._40_4_ = 0x800000;
      auStack_c0._44_4_ = 0x800000;
      auStack_c0._52_4_ = 0x800000;
      auStack_c0._56_4_ = 0x800000;
      auStack_c0._36_4_ = 1;
      auStack_c0._48_4_ = 2;
      g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr->r = 0;
      pCVar2->vertex_buffer_ptr->g = 0;
      pCVar2->vertex_buffer_ptr->b = 0;
      pCVar2->vertex_buffer_ptr[1].r = 0;
      pCVar2->vertex_buffer_ptr[1].g = 0;
      pCVar2->vertex_buffer_ptr[1].b = 0;
      pCVar2->vertex_buffer_ptr[2].r = 0;
      pCVar2->vertex_buffer_ptr[2].g = 0;
      iVar4 = g_PerspectiveReciprocal;
      pCVar2->vertex_buffer_ptr[2].b = 0;
      iVar4 = 0xffff - iVar4;
      pCVar2->vertex_buffer_ptr->a = iVar4;
      pCVar2->vertex_buffer_ptr[1].a = iVar4;
      pCVar2->vertex_buffer_ptr[2].a = iVar4;
      engine_texture_cpp_ensureTextureLoaded_FUN_00597a20(&g_FliesTexture);
    }
    iStack_20 = 0;
    if (0 < this_ptr->fly_count) {
      pSStack_1c = this_ptr->flies;
      do {
        pSVar3 = pSStack_1c;
        dVar11 = round((double)(pSStack_1c->t * 64.0f));
        pSStack_1c = (SFly *)(int)ROUND(dVar11);
        if ((int)pSStack_1c < 0) {
          pSStack_1c = (SFly *)0x0;
        }
        else if (0x3f < (int)pSStack_1c) {
          pSStack_1c = (SFly *)0x3f;
        }
        core_spline_cpp_evaluateSplinePoint3D_FUN_00583f90
                  (g_SplineBasisTable[(int)pSStack_1c],pSVar3->control_points,
                   pSVar3->control_points + 1,pSVar3->control_points + 2,pSVar3->control_points + 3,
                   &CStack_34);
        fStack_40 = CStack_34.x;
        afStack_3c[(uint)bVar10 * -2] = *(float *)((int)&CStack_34 + (uint)bVar10 * -8 + 4);
        afStack_3c[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 1] =
             *(float *)((int)&CStack_34 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8);
        auStack_60._20_4_ = (uint)ROUND(fStack_40 * 256.0f);
        iStack_48 = (int)ROUND(afStack_3c[0] * 256.0f);
        iStack_44 = (int)ROUND(afStack_3c[1] * 256.0f);
        engine_special_cpp_transformAndProjectPoint_FUN_00580173
                  (&g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr->projected_vertex,
                   (CVector3i *)(auStack_60 + 0x14));
        pCVar2 = g_CDemonRenderer_PTR_00612560;
        vertices = g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr;
        if ((int)((vertices->projected_vertex).screen_x & -0x80000000) == 0) {
          iVar12 = (vertices->projected_vertex).screen_y >> 0x10;
          iVar4 = (vertices->projected_vertex).screen_x >> 0x10;
          if (g_INT_01c50948 == 0) {
            engine_prim_c_replaceWWithDepth_FUN_0053dd20(vertices,1);
            if ((((-1 < iVar4) && (iVar4 < g_INT_0061b498)) && (-1 < iVar12)) &&
               (iVar12 < g_INT_0061b49c)) {
              core_flies_cpp_drawFlyPixel_FUN_004bffb0
                        (iVar4,iVar12,(vertices->projected_vertex).transformed_z);
            }
          }
          else if ((iVar4 < g_INT_0061b498 + -1) && (iVar12 < g_INT_0061b49c + -1)) {
            *(ushort *)&(vertices->projected_vertex).screen_x = 0;
            *(ushort *)&(vertices->projected_vertex).screen_y = 0;
            pSVar7 = vertices;
            pSVar9 = pCVar2->vertex_buffer_ptr + 1;
            for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
              (pSVar9->projected_vertex).transformed_x = (pSVar7->projected_vertex).transformed_x;
              pSVar7 = (SRenderVertex *)((int)pSVar7 + (uint)bVar10 * -8 + 4);
              pSVar9 = (SRenderVertex *)((int)pSVar9 + ((uint)bVar10 * -2 + 1) * 4);
            }
            pSVar7 = pCVar2->vertex_buffer_ptr + 2;
            for (iVar4 = 0xc; iVar4 != 0; iVar4 = iVar4 + -1) {
              (pSVar7->projected_vertex).transformed_x = (vertices->projected_vertex).transformed_x;
              vertices = (SRenderVertex *)((int)vertices + (uint)bVar10 * -8 + 4);
              pSVar7 = (SRenderVertex *)((int)pSVar7 + ((uint)bVar10 * -2 + 1) * 4);
            }
            psVar1 = (short *)((int)&pCVar2->vertex_buffer_ptr[1].projected_vertex.screen_x + 2);
            *psVar1 = *psVar1 + 1;
            *(short *)((int)&pCVar2->vertex_buffer_ptr[2].projected_vertex.screen_y + 2) =
                 *(short *)((int)&pCVar2->vertex_buffer_ptr[2].projected_vertex.screen_y + 2) + 1;
            engine_drender_cpp_CDemonRenderer_renderTexturedPoly_FUN_00482210
                      (pCVar2,(SMRGLPrimitivePoly *)auStack_c0,999);
          }
        }
        pSStack_1c = (SFly *)((int)pSStack_1c + 0x34);
        iStack_20 = iStack_20 + 1;
      } while (iStack_20 < this_ptr->fly_count);
    }
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_004087f0(&this_ptr->base);
  return iStack_24;
}
