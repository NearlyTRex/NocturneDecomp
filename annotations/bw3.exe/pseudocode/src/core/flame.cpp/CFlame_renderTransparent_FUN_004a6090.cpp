// Name: core_flame.cpp_CFlame_renderTransparent_FUN_004a6090
// Address: 004a6090
// Address Range: [[004a6090, 004a6a33]]
// Convention: __cdecl
// Signature: int __cdecl core_flame_cpp_CFlame_renderTransparent_FUN_004a6090(CFlame *this_ptr)

#include "nocturne.h"

int __cdecl core_flame_cpp_CFlame_renderTransparent_FUN_004a6090(CFlame *this_ptr)

{
  float fVar1;
  float fVar2;
  float fVar3;
  CDemonRenderer *this_ptr_00;
  int iVar4;
  SProjectedVertex *point;
  CBoundingBox3D *pCVar5;
  CBoundingBox3D *pCVar6;
  byte bVar7;
  double dVar8;
  UIntegerFloat aUStackY_10b4 [974];
  int iVar9;
  CVector3i *rotation;
  UIntegerFloat UStack_168;
  UIntegerFloat UStack_164;
  UIntegerFloat UStack_160;
  UIntegerFloat UStack_15c;
  uint uStack_158;
  uint uStack_154;
  uint uStack_150;
  uint uStack_14c;
  SMRGLHeaderPrimitive SStack_140;
  uint uStack_128;
  uint uStack_124;
  CBoundingBox3D local_120;
  CBoundingBox3D local_108;
  float fStack_f0;
  float fStack_ec;
  float fStack_e8;
  CVector3i CStack_e4;
  CVector3f CStack_d8;
  CVector3i CStack_cc;
  CVector3i CStack_c0;
  CVector3i CStack_b4;
  CVector3i CStack_a8;
  CVector3i CStack_9c;
  CVector3i CStack_90;
  CVector3i CStack_84;
  CVector3i CStack_78;
  CVector3f CStack_6c;
  CVector3i CStack_60;
  CVector3i CStack_54;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  CVector3i CStack_3c;
  CVector3f CStack_30;
  float fStack_24;
  int iStack_20;
  int iStack_1c;
  float fStack_18;
  int iStack_14;
  
  bVar7 = 0;
  if (((this_ptr->flame_state != 0) || (g_CDemonMission_PTR_00600530->is_in_editor != 0)) &&
     (iVar4 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046d540
                        (g_CDemonRenderer_PTR_005f2afc), iVar4 == 0)) {
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0(&this_ptr->base);
    if (this_ptr->do_visibility_check != 0) {
      iVar9 = 0;
      (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_120);
      pCVar5 = &local_120;
      pCVar6 = &local_108;
      for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
        (pCVar6->min).x = (pCVar5->min).x;
        pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
        pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar7 * -2 + 1) * 4);
      }
      iVar4 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&local_108,iVar9);
      this_ptr->is_visible = iVar4;
    }
    if ((this_ptr->is_visible != 0) &&
       (fVar1 = (this_ptr->flame_size).y, fVar2 = (this_ptr->flame_size).x,
       fVar3 = (this_ptr->flame_size).z,
       1.0 < SQRT(fVar3 * fVar3 + fVar2 * fVar2 + fVar1 * fVar1) * this_ptr->globe_scalar)) {
      core_set_cpp_CDemonSet_addQueuedCoronaGlobe_FUN_00537390(g_CDemonSetPtr,&this_ptr->globe);
    }
    if ((this_ptr->is_visible != 0) && (this_ptr->which_flame != FLAME_TYPE_NONE)) {
      engine_drender_cpp_CDemonRenderer_getCameraRotationFixed_FUN_0046d230
                (g_CDemonRenderer_PTR_005f2afc,&CStack_90);
      rotation = (CVector3i *)0x0;
      CStack_60.x = CStack_90.x;
      *(uint *)((int)&CStack_60 + (uint)bVar7 * -8 + 4) =
           *(uint *)((int)&CStack_90 + (uint)bVar7 * -8 + 4);
      *(uint *)((int)&CStack_60 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
           *(uint *)((int)&CStack_90 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
      CStack_60.x = 0;
      CStack_60.y = 0;
      engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_0046cee0
                (g_CDemonRenderer_PTR_005f2afc,&CStack_60,rotation);
      iStack_20 = 1;
      CStack_9c.x = 0;
      CStack_9c.y = 0;
      CStack_9c.z = 0;
      engine_drender_cpp_CDemonRenderer_getCameraRotationFixed_FUN_0046d230
                (g_CDemonRenderer_PTR_005f2afc,&CStack_cc);
      CStack_60.x = CStack_cc.x;
      *(uint *)((int)&CStack_60 + (uint)bVar7 * -8 + 4) =
           *(uint *)((int)&CStack_cc + (uint)bVar7 * -8 + 4);
      *(uint *)((int)&CStack_60 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
           *(uint *)((int)&CStack_cc + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
      if ((0x2000 < CStack_60.x) || (CStack_60.x < -0x2000)) {
        iStack_20 = 3;
      }
      iVar4 = 0;
      if (0 < iStack_20) {
        do {
          engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_0046cee0
                    (g_CDemonRenderer_PTR_005f2afc,&CStack_9c,(CVector3i *)0x0);
          fStack_48 = (this_ptr->flame_size).x * 0.5f;
          fStack_44 = 0.0;
          fStack_40 = 0.0;
          CStack_e4.x = (int)ROUND(fStack_48 * 256.0f);
          CStack_e4.y = (int)ROUND(256.0f * 0.0);
          CStack_e4.z = (int)ROUND(256.0f * 0.0);
          engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                    (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->projected_vertex,&CStack_e4)
          ;
          fStack_44 = (this_ptr->flame_size).y;
          CStack_c0.x = (int)ROUND(fStack_48 * 256.0f);
          CStack_c0.y = (int)ROUND(fStack_44 * 256.0f);
          CStack_c0.z = (int)ROUND(fStack_40 * 256.0f);
          engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                    (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[1].projected_vertex,
                     &CStack_c0);
          fStack_48 = -fStack_48;
          CStack_a8.x = (int)ROUND(fStack_48 * 256.0f);
          CStack_a8.y = (int)ROUND(fStack_44 * 256.0f);
          CStack_a8.z = (int)ROUND(fStack_40 * 256.0f);
          engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                    (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[2].projected_vertex,
                     &CStack_a8);
          fStack_44 = 0.0;
          CStack_78.x = (int)ROUND(fStack_48 * 256.0f);
          CStack_78.y = (int)ROUND(256.0f * 0.0);
          CStack_78.z = (int)ROUND(fStack_40 * 256.0f);
          engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                    (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[3].projected_vertex,
                     &CStack_78);
          (*((g_CurrentSceneCamera->base).vtable)->setupPerspectiveAndFog)
                    (g_CurrentSceneCamera,&(this_ptr->base).location.position,
                     (SProjectedVertex *)0x0);
          g_SRenderVertex_ARRAY_0060b014[0].a = 0xffff - g_PerspectiveReciprocal;
          if (iStack_14 == 3) {
            g_SRenderVertex_ARRAY_0060b014[0].a = g_SRenderVertex_ARRAY_0060b014[0].a / 2;
          }
          if (this_ptr->which_flame == FLAME_TYPE_BODY) {
            g_SRenderVertex_ARRAY_0060b014[0].a = g_SRenderVertex_ARRAY_0060b014[0].a / 4;
          }
          if (this_ptr->which_flame == FLAME_TYPE_CANDLE) {
            g_SRenderVertex_ARRAY_0060b014[0].a = g_SRenderVertex_ARRAY_0060b014[0].a / 2;
          }
          g_SRenderVertex_ARRAY_0060b014[0].r = 0xffff;
          g_SRenderVertex_ARRAY_0060b014[0].g = 0xffff;
          g_SRenderVertex_ARRAY_0060b014[0].b = 0xffff;
          g_SRenderVertex_ARRAY_0060b014[1].r = 0xffff;
          g_SRenderVertex_ARRAY_0060b014[1].g = 0xffff;
          g_SRenderVertex_ARRAY_0060b014[1].b = 0xffff;
          g_SRenderVertex_ARRAY_0060b014[2].r = 0xffff;
          g_SRenderVertex_ARRAY_0060b014[2].g = 0xffff;
          g_SRenderVertex_ARRAY_0060b014[2].b = 0xffff;
          g_SRenderVertex_ARRAY_0060b014[3].r = 0xffff;
          g_SRenderVertex_ARRAY_0060b014[3].g = 0xffff;
          g_SRenderVertex_ARRAY_0060b014[3].b = 0xffff;
          if (this_ptr->texture_flip == 0) {
            g_SRenderVertex_ARRAY_0060b014[0].u = 0x80000;
            g_SRenderVertex_ARRAY_0060b014[1].u = 0x80000;
            g_SRenderVertex_ARRAY_0060b014[2].u = 0xf80000;
            g_SRenderVertex_ARRAY_0060b014[3].u = 0xf80000;
          }
          else {
            g_SRenderVertex_ARRAY_0060b014[0].u = 0xf80000;
            g_SRenderVertex_ARRAY_0060b014[1].u = 0xf80000;
            g_SRenderVertex_ARRAY_0060b014[2].u = 0x80000;
            g_SRenderVertex_ARRAY_0060b014[3].u = 0x80000;
          }
          g_SRenderVertex_ARRAY_0060b014[3].v = 0xf80000;
          g_SRenderVertex_ARRAY_0060b014[2].v = 0x80000;
          g_SRenderVertex_ARRAY_0060b014[1].v = 0x80000;
          g_SRenderVertex_ARRAY_0060b014[0].v = 0xf80000;
          UStack_168.f = 6.832088e-39;
          g_SRenderVertex_ARRAY_0060b014[1].a = g_SRenderVertex_ARRAY_0060b014[0].a;
          g_SRenderVertex_ARRAY_0060b014[2].a = g_SRenderVertex_ARRAY_0060b014[0].a;
          g_SRenderVertex_ARRAY_0060b014[3].a = g_SRenderVertex_ARRAY_0060b014[0].a;
          dVar8 = round((double)this_ptr->animation_time);
          engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0046e5e0
                    (g_CDemonRenderer_PTR_005f2afc,
                     (SMRGLTextureBasic *)
                     (&DAT_005fde88 + ((int)ROUND(dVar8) % 8) * 0x18 + this_ptr->which_flame * 0xc0)
                    );
          engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046d4b0
                    (g_CDemonRenderer_PTR_005f2afc,1);
          SStack_140.base.count = 4;
          SStack_140.surface_normal.D.i = 0;
          SStack_140.surface_normal.C.i = 0;
          SStack_140.surface_normal.B.i = 0;
          SStack_140.surface_normal.A.i = 0;
          local_120.min.x = 2.8026e-45;
          uStack_128 = 0;
          uStack_124 = 1;
          local_120.min.y = 4.2039e-45;
          engine_drender_cpp_CDemonRenderer_renderVertexAlphaDirect_FUN_0046c510
                    (g_CDemonRenderer_PTR_005f2afc,&SStack_140);
          engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046d4b0
                    (g_CDemonRenderer_PTR_005f2afc,0);
          engine_drender_cpp_pop_FUN_0046d080();
          iVar4 = iVar4 + 1;
          CStack_90.y = CStack_90.y + 0x2aaa;
        } while (iVar4 < (int)fStack_18);
      }
      engine_drender_cpp_pop_FUN_0046d080();
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
    if ((this_ptr->which_flame == FLAME_TYPE_CANDLE) &&
       (fStack_24 = (this_ptr->flame_size).y * (float)2, this_ptr->is_visible != 0))
    {
      engine_drender_cpp_CDemonRenderer_getCameraRotationRadians_FUN_0046d250
                (g_CDemonRenderer_PTR_005f2afc,&CStack_6c);
      CStack_30.x = CStack_6c.x;
      *(uint *)((int)&CStack_30 + (uint)bVar7 * -8 + 4) =
           *(uint *)((int)&CStack_6c + (uint)bVar7 * -8 + 4);
      *(uint *)((int)&CStack_30 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
           *(uint *)((int)&CStack_6c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
      CStack_d8.y = (this_ptr->flame_size).y * (float)0.5;
      CStack_d8.x = 0.0;
      CStack_d8.z = 0.0;
      fStack_18 = CStack_d8.y;
      engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0046cf30
                (g_CDemonRenderer_PTR_005f2afc,&CStack_30,&CStack_d8);
      fStack_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.98,1.02);
      fStack_f0 = fStack_18 * fStack_24;
      fStack_e8 = 0.0;
      CStack_54.x = (int)ROUND(fStack_f0 * 256.0f);
      CStack_54.y = (int)ROUND(fStack_f0 * 256.0f);
      CStack_54.z = (int)ROUND(256.0f * 0.0);
      fStack_ec = fStack_f0;
      engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->projected_vertex,&CStack_54);
      fStack_f0 = -fStack_f0;
      CStack_3c.x = (int)ROUND(fStack_f0 * 256.0f);
      CStack_3c.y = (int)ROUND(fStack_ec * 256.0f);
      CStack_3c.z = (int)ROUND(fStack_e8 * 256.0f);
      engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[1].projected_vertex,&CStack_3c);
      fStack_ec = -fStack_ec;
      CStack_b4.x = (int)ROUND(fStack_f0 * 256.0f);
      CStack_b4.y = (int)ROUND(fStack_ec * 256.0f);
      CStack_b4.z = (int)ROUND(fStack_e8 * 256.0f);
      engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[2].projected_vertex,&CStack_b4);
      fStack_f0 = -fStack_f0;
      CStack_84.x = (int)ROUND(fStack_f0 * 256.0f);
      CStack_84.y = (int)ROUND(fStack_ec * 256.0f);
      CStack_84.z = (int)ROUND(fStack_e8 * 256.0f);
      engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[3].projected_vertex,&CStack_84);
      iStack_1c = 0;
      do {
        point = (SProjectedVertex *)
                ((int)&(g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->projected_vertex).
                       transformed_x + iStack_1c);
        iVar4 = point->transformed_z;
        if (0x200 < iVar4) {
          iVar9 = iVar4 + -0x100;
          point->transformed_x =
               (int)(((longlong)point->transformed_x * (longlong)iVar9) / (longlong)iVar4);
          point->transformed_y =
               (int)(((longlong)point->transformed_y * (longlong)iVar9) / (longlong)iVar4);
          point->transformed_z = iVar9;
          engine_matrix_c_projectTransformedPoint_FUN_004e5590(point);
        }
        this_ptr_00 = g_CDemonRenderer_PTR_005f2afc;
        iStack_1c = iStack_1c + 0x30;
      } while (iStack_1c != 0xc0);
      g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->a = 0x4000;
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
      UStack_15c.i = 0;
      UStack_160.i = 0;
      UStack_164.i = 0;
      UStack_168.i = 0;
      uStack_158 = 0;
      uStack_150 = 2;
      uStack_14c = 3;
      uStack_154 = 1;
      engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0046e5e0
                (this_ptr_00,&g_SMRGLTextureBasic_005fde70);
      engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046d4b0(g_CDemonRenderer_PTR_005f2afc,1);
      engine_drender_cpp_CDemonRenderer_renderTexturedDirect_FUN_0046b850
                (g_CDemonRenderer_PTR_005f2afc,(SMRGLHeaderPrimitive *)&stack0xfffffe90,0x163);
      engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046d4b0(g_CDemonRenderer_PTR_005f2afc,0);
      engine_drender_cpp_pop_FUN_0046d080();
    }
    return this_ptr->is_visible;
  }
  return 0;
}
