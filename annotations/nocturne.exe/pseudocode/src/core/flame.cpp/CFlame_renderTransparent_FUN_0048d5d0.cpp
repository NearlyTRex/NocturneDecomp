// Name: core_flame.cpp_CFlame_renderTransparent_FUN_0048d5d0
// Address: 0048d5d0
// Address Range: [[0048d5d0, 0048df0e]]
// Convention: __cdecl
// Signature: int __cdecl core_flame_cpp_CFlame_renderTransparent_FUN_0048d5d0(CFlame *this_ptr)

#include "nocturne.h"

int __cdecl core_flame_cpp_CFlame_renderTransparent_FUN_0048d5d0(CFlame *this_ptr)

{
  int iVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  CDemonRenderer *this_ptr_00;
  int iVar5;
  CBoundingBox3D *this_ptr_01;
  SProjectedVertex *point;
  byte bVar6;
  double dVar7;
  int aiStackY_1090 [975];
  int iStack_140;
  SMRGLHeaderPrimitive SStack_118;
  uint uStack_100;
  uint uStack_fc;
  uint uStack_f8;
  uint uStack_f4;
  CBoundingBox3D local_f0;
  CVector3i CStack_d8;
  CVector3i CStack_cc;
  CVector3i CStack_c0;
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  CVector3i CStack_a8;
  CVector3i CStack_9c;
  CVector3f CStack_90;
  CVector3f CStack_84;
  CVector3i CStack_78;
  CVector3i CStack_6c;
  CVector3i CStack_60;
  CVector3i CStack_54;
  CVector3i CStack_48;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  CVector3i CStack_30;
  CVector3i CStack_24;
  float fStack_18;
  int iStack_14;
  int iStack_10;
  float fStack_c;
  
  bVar6 = 0;
  if (((this_ptr->flame_state != 0) || (g_CDemonMission_PTR_005baf90->is_in_editor != 0)) &&
     (iVar5 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00461090
                        (g_CDemonRenderer_PTR_005ae704), iVar5 == 0)) {
    core_actor_cpp_CDemonActor_setupRenderState_FUN_00409f20(&this_ptr->base);
    if (this_ptr->do_visibility_check != 0) {
      iVar5 = 0;
      this_ptr_01 = (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_f0);
      iVar5 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041ceb0(this_ptr_01,iVar5);
      this_ptr->is_visible = iVar5;
    }
    if ((this_ptr->is_visible != 0) &&
       (fVar2 = (this_ptr->flame_size).y, fVar3 = (this_ptr->flame_size).x,
       fVar4 = (this_ptr->flame_size).z,
       1.0 < SQRT(fVar4 * fVar4 + fVar3 * fVar3 + fVar2 * fVar2) * this_ptr->globe_scalar)) {
      core_set_cpp_CDemonSet_addQueuedCoronaGlobe_FUN_0050aa20(g_CDemonSetPtr,&this_ptr->globe);
    }
    if ((this_ptr->is_visible != 0) && (this_ptr->which_flame != FLAME_TYPE_NONE)) {
      engine_drender_cpp_CDemonRenderer_getCameraRotationFixed_FUN_00460d90
                (g_CDemonRenderer_PTR_005ae704,&CStack_30);
      CStack_a8.x = CStack_30.x;
      *(uint *)((int)&CStack_a8 + (uint)bVar6 * -8 + 4) =
           *(uint *)((int)&CStack_30 + (uint)bVar6 * -8 + 4);
      *(uint *)((int)&CStack_a8 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
           *(uint *)((int)&CStack_30 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
      CStack_a8.x = 0;
      CStack_a8.y = 0;
      engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_00460a50
                (g_CDemonRenderer_PTR_005ae704,&CStack_a8,(CVector3i *)0x0);
      iStack_14 = 1;
      CStack_c0.x = 0;
      CStack_c0.y = 0;
      CStack_c0.z = 0;
      engine_drender_cpp_CDemonRenderer_getCameraRotationFixed_FUN_00460d90
                (g_CDemonRenderer_PTR_005ae704,&CStack_24);
      CStack_a8.x = CStack_24.x;
      *(uint *)((int)&CStack_a8 + (uint)bVar6 * -8 + 4) =
           *(uint *)((int)&CStack_24 + (uint)bVar6 * -8 + 4);
      *(uint *)((int)&CStack_a8 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
           *(uint *)((int)&CStack_24 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
      if ((0x2000 < CStack_a8.x) || (CStack_a8.x < -0x2000)) {
        iStack_14 = 3;
      }
      iVar5 = 0;
      if (0 < iStack_14) {
        do {
          engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_00460a50
                    (g_CDemonRenderer_PTR_005ae704,&CStack_c0,(CVector3i *)0x0);
          fStack_3c = (this_ptr->flame_size).x * 5.2220990168285998e-315._0_4_;
          fStack_38 = 0.0;
          fStack_34 = 0.0;
          CStack_6c.x = (int)ROUND(fStack_3c * 256.0f);
          CStack_6c.y = (int)ROUND(256.0f * 0.0);
          CStack_6c.z = (int)ROUND(256.0f * 0.0);
          engine_special_cpp_transformAndProjectPoint_FUN_0053075c
                    (&g_CDemonRenderer_PTR_005ae704->vertex_buffer_ptr->projected_vertex,&CStack_6c)
          ;
          fStack_38 = (this_ptr->flame_size).y;
          CStack_54.x = (int)ROUND(fStack_3c * 256.0f);
          CStack_54.y = (int)ROUND(fStack_38 * 256.0f);
          CStack_54.z = (int)ROUND(fStack_34 * 256.0f);
          engine_special_cpp_transformAndProjectPoint_FUN_0053075c
                    (&g_CDemonRenderer_PTR_005ae704->vertex_buffer_ptr[1].projected_vertex,
                     &CStack_54);
          fStack_3c = -fStack_3c;
          CStack_cc.x = (int)ROUND(fStack_3c * 256.0f);
          CStack_cc.y = (int)ROUND(fStack_38 * 256.0f);
          CStack_cc.z = (int)ROUND(fStack_34 * 256.0f);
          engine_special_cpp_transformAndProjectPoint_FUN_0053075c
                    (&g_CDemonRenderer_PTR_005ae704->vertex_buffer_ptr[2].projected_vertex,
                     &CStack_cc);
          fStack_38 = 0.0;
          CStack_48.x = (int)ROUND(fStack_3c * 256.0f);
          CStack_48.y = (int)ROUND(256.0f * 0.0);
          CStack_48.z = (int)ROUND(fStack_34 * 256.0f);
          engine_special_cpp_transformAndProjectPoint_FUN_0053075c
                    (&g_CDemonRenderer_PTR_005ae704->vertex_buffer_ptr[3].projected_vertex,
                     &CStack_48);
          core_dcamera_cpp_CDemonCamera_setupPerspectiveAndFog_FUN_00447670
                    (g_CurrentSceneCamera,&(this_ptr->base).location.position,
                     (SProjectedVertex *)0x0);
          g_SRenderVertex_ARRAY_005c5014[0].a = 0xffff - g_INT_01c038f4;
          if (iStack_14 == 3) {
            g_SRenderVertex_ARRAY_005c5014[0].a = g_SRenderVertex_ARRAY_005c5014[0].a / 2;
          }
          if (this_ptr->which_flame == FLAME_TYPE_BODY) {
            g_SRenderVertex_ARRAY_005c5014[0].a =
                 (int)((g_SRenderVertex_ARRAY_005c5014[0].a +
                       (g_SRenderVertex_ARRAY_005c5014[0].a >> 0x1f) * -4) -
                      (uint)((g_SRenderVertex_ARRAY_005c5014[0].a >> 0x1f) << 1 < 0)) >> 2;
          }
          if (this_ptr->which_flame == FLAME_TYPE_CANDLE) {
            g_SRenderVertex_ARRAY_005c5014[0].a = g_SRenderVertex_ARRAY_005c5014[0].a / 2;
          }
          g_SRenderVertex_ARRAY_005c5014[0].r = 0xffff;
          g_SRenderVertex_ARRAY_005c5014[0].g = 0xffff;
          g_SRenderVertex_ARRAY_005c5014[0].b = 0xffff;
          g_SRenderVertex_ARRAY_005c5014[1].r = 0xffff;
          g_SRenderVertex_ARRAY_005c5014[1].g = 0xffff;
          g_SRenderVertex_ARRAY_005c5014[1].b = 0xffff;
          g_SRenderVertex_ARRAY_005c5014[2].r = 0xffff;
          g_SRenderVertex_ARRAY_005c5014[2].g = 0xffff;
          g_SRenderVertex_ARRAY_005c5014[2].b = 0xffff;
          g_SRenderVertex_ARRAY_005c5014[3].r = 0xffff;
          g_SRenderVertex_ARRAY_005c5014[3].g = 0xffff;
          g_SRenderVertex_ARRAY_005c5014[3].b = 0xffff;
          if (this_ptr->texture_flip == 0) {
            g_SRenderVertex_ARRAY_005c5014[0].u = 0x80000;
            g_SRenderVertex_ARRAY_005c5014[1].u = 0x80000;
            g_SRenderVertex_ARRAY_005c5014[2].u = 0xf80000;
            g_SRenderVertex_ARRAY_005c5014[3].u = 0xf80000;
          }
          else {
            g_SRenderVertex_ARRAY_005c5014[0].u = 0xf80000;
            g_SRenderVertex_ARRAY_005c5014[1].u = 0xf80000;
            g_SRenderVertex_ARRAY_005c5014[2].u = 0x80000;
            g_SRenderVertex_ARRAY_005c5014[3].u = 0x80000;
          }
          g_SRenderVertex_ARRAY_005c5014[3].v = 0xf80000;
          g_SRenderVertex_ARRAY_005c5014[2].v = 0x80000;
          g_SRenderVertex_ARRAY_005c5014[1].v = 0x80000;
          g_SRenderVertex_ARRAY_005c5014[0].v = 0xf80000;
          g_SRenderVertex_ARRAY_005c5014[1].a = g_SRenderVertex_ARRAY_005c5014[0].a;
          g_SRenderVertex_ARRAY_005c5014[2].a = g_SRenderVertex_ARRAY_005c5014[0].a;
          g_SRenderVertex_ARRAY_005c5014[3].a = g_SRenderVertex_ARRAY_005c5014[0].a;
          dVar7 = round((double)this_ptr->animation_time);
          iStack_10 = (int)ROUND(dVar7);
          engine_drender_cpp_CDemonRenderer_captureTexture_FUN_00461eb0
                    (g_CDemonRenderer_PTR_005ae704,
                     (SMRGLTextureBasic *)
                     (&DAT_005b8e00 + (iStack_10 % 8) * 0x18 + this_ptr->which_flame * 0xc0));
          engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_00461000
                    (g_CDemonRenderer_PTR_005ae704,1);
          iStack_140 = 4;
          engine_drender_cpp_CDemonRenderer_renderVertexAlphaDirect_FUN_00460080
                    (g_CDemonRenderer_PTR_005ae704,(SMRGLHeaderPrimitive *)&stack0xfffffebc);
          engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_00461000
                    (g_CDemonRenderer_PTR_005ae704,0);
          engine_drender_cpp_CDemonRenderer_matrixPop_FUN_00460bf0(g_CDemonRenderer_PTR_005ae704);
          iVar5 = iVar5 + 1;
          CStack_c0.z = CStack_c0.z + 0x2aaa;
        } while (iVar5 < iStack_14);
      }
      engine_drender_cpp_CDemonRenderer_matrixPop_FUN_00460bf0(g_CDemonRenderer_PTR_005ae704);
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00409f60(&this_ptr->base);
    if ((this_ptr->which_flame == FLAME_TYPE_CANDLE) &&
       (fStack_18 = (this_ptr->flame_size).y * (float)2, this_ptr->is_visible != 0)) {
      engine_drender_cpp_CDemonRenderer_getCameraRotationRadians_FUN_00460db0
                (g_CDemonRenderer_PTR_005ae704,&CStack_90);
      CStack_84.y = (this_ptr->flame_size).y * (float)0.5;
      CStack_84.x = 0.0;
      CStack_84.z = 0.0;
      fStack_c = CStack_84.y;
      engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_00460aa0
                (g_CDemonRenderer_PTR_005ae704,&CStack_90,&CStack_84);
      fStack_c = core_actor_cpp_getRandomFloatFromRange_FUN_0040dda0(0.98,1.02);
      fStack_b4 = fStack_c * fStack_18;
      fStack_ac = 0.0;
      CStack_d8.x = (int)ROUND(fStack_b4 * 256.0f);
      CStack_d8.y = (int)ROUND(fStack_b4 * 256.0f);
      CStack_d8.z = (int)ROUND(256.0f * 0.0);
      fStack_b0 = fStack_b4;
      engine_special_cpp_transformAndProjectPoint_FUN_0053075c
                (&g_CDemonRenderer_PTR_005ae704->vertex_buffer_ptr->projected_vertex,&CStack_d8);
      fStack_b4 = -fStack_b4;
      CStack_78.x = (int)ROUND(fStack_b4 * 256.0f);
      CStack_78.y = (int)ROUND(fStack_b0 * 256.0f);
      CStack_78.z = (int)ROUND(fStack_ac * 256.0f);
      engine_special_cpp_transformAndProjectPoint_FUN_0053075c
                (&g_CDemonRenderer_PTR_005ae704->vertex_buffer_ptr[1].projected_vertex,&CStack_78);
      fStack_b0 = -fStack_b0;
      CStack_9c.x = (int)ROUND(fStack_b4 * 256.0f);
      CStack_9c.y = (int)ROUND(fStack_b0 * 256.0f);
      CStack_9c.z = (int)ROUND(fStack_ac * 256.0f);
      engine_special_cpp_transformAndProjectPoint_FUN_0053075c
                (&g_CDemonRenderer_PTR_005ae704->vertex_buffer_ptr[2].projected_vertex,&CStack_9c);
      fStack_b4 = -fStack_b4;
      CStack_60.x = (int)ROUND(fStack_b4 * 256.0f);
      CStack_60.y = (int)ROUND(fStack_b0 * 256.0f);
      CStack_60.z = (int)ROUND(fStack_ac * 256.0f);
      engine_special_cpp_transformAndProjectPoint_FUN_0053075c
                (&g_CDemonRenderer_PTR_005ae704->vertex_buffer_ptr[3].projected_vertex,&CStack_60);
      iStack_10 = 0;
      do {
        point = (SProjectedVertex *)
                ((int)&(g_CDemonRenderer_PTR_005ae704->vertex_buffer_ptr->projected_vertex).
                       transformed_x + iStack_10);
        iVar5 = point->transformed_z;
        if (0x200 < iVar5) {
          iVar1 = iVar5 + -0x100;
          point->transformed_x =
               (int)(((longlong)point->transformed_x * (longlong)iVar1) / (longlong)iVar5);
          point->transformed_y =
               (int)(((longlong)point->transformed_y * (longlong)iVar1) / (longlong)iVar5);
          point->transformed_z = iVar1;
          engine_matrix_c_projectTransformedPoint_FUN_004cd260(point);
        }
        this_ptr_00 = g_CDemonRenderer_PTR_005ae704;
        iStack_10 = iStack_10 + 0x30;
      } while (iStack_10 != 0xc0);
      g_CDemonRenderer_PTR_005ae704->vertex_buffer_ptr->a = 0x4000;
      this_ptr_00->vertex_buffer_ptr[1].a = 0x4000;
      this_ptr_00->vertex_buffer_ptr[2].a = 0x4000;
      this_ptr_00->vertex_buffer_ptr[3].a = 0x4000;
      this_ptr_00->vertex_buffer_ptr->u = 0x80000;
      this_ptr_00->vertex_buffer_ptr->v = 0xf80000;
      this_ptr_00->vertex_buffer_ptr[1].u = 0xf80000;
      this_ptr_00->vertex_buffer_ptr[1].v = 0xf80000;
      this_ptr_00->vertex_buffer_ptr[2].u = 0xf80000;
      this_ptr_00->vertex_buffer_ptr[2].v = 0x80000;
      this_ptr_00->vertex_buffer_ptr[3].u = 0x80000;
      this_ptr_00->vertex_buffer_ptr[3].v = 0x80000;
      SStack_118.base.count = 4;
      SStack_118.surface_normal.D.i = 0;
      SStack_118.surface_normal.C.i = 0;
      SStack_118.surface_normal.B.i = 0;
      SStack_118.surface_normal.A.i = 0;
      uStack_100 = 0;
      uStack_f4 = 3;
      uStack_f8 = 2;
      uStack_fc = 1;
      engine_drender_cpp_CDemonRenderer_captureTexture_FUN_00461eb0
                (this_ptr_00,&g_SMRGLTextureBasic_005b8de8);
      engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_00461000(g_CDemonRenderer_PTR_005ae704,1);
      engine_drender_cpp_CDemonRenderer_renderTexturedDirect_FUN_0045f3c0
                (g_CDemonRenderer_PTR_005ae704,&SStack_118,0x163);
      engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_00461000(g_CDemonRenderer_PTR_005ae704,0);
      engine_drender_cpp_CDemonRenderer_matrixPop_FUN_00460bf0(g_CDemonRenderer_PTR_005ae704);
    }
    return this_ptr->is_visible;
  }
  return 0;
}
