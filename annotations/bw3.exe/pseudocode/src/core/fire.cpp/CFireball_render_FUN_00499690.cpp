// Name: core_fire.cpp_CFireball_render_FUN_00499690
// Address: 00499690
// Address Range: [[00499690, 00499ea3]]
// Convention: __cdecl
// Signature: void __cdecl core_fire_cpp_CFireball_render_FUN_00499690(CFireball *this_ptr)

#include "nocturne.h"

void __cdecl core_fire_cpp_CFireball_render_FUN_00499690(CFireball *this_ptr)

{
  longlong lVar1;
  CKeyFramedModel *pCVar2;
  int iVar3;
  CKeyFramedModelInstance *this_ptr_00;
  CBoundingBox3D *pCVar4;
  uint *puVar5;
  float *pfVar6;
  CBoundingBox3D *pCVar7;
  byte bVar8;
  float afStackY_10c8 [1002];
  SMRGLTextureBasic *texture;
  CVector3f *world_position;
  CBoundingBox3D CStack_100;
  float fStack_e0;
  float afStack_dc [2];
  CVector3i CStack_d4;
  byte auStack_c8 [12];
  int iStack_bc;
  int iStack_b8;
  float fStack_b0;
  float afStack_ac [4];
  CVector3i CStack_9c;
  byte auStack_8c [12];
  int iStack_80;
  int iStack_7c;
  CVector3i CStack_78;
  CVector3i CStack_68;
  float fStack_5c;
  float afStack_58 [4];
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  CVector3i CStack_38;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  CVector3f *pCStack_14;
  
  bVar8 = 0;
  fStack_24 = 0.5;
  if (this_ptr->lighting_active == 0) {
    fStack_24 = 4.0;
  }
  if (this_ptr->lighting_active == 2) {
    fStack_24 = 0.666;
  }
  engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046ce90
            (g_CDemonRenderer_PTR_005f2afc,(CVector3f *)this_ptr);
  engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_0046cee0
            (g_CDemonRenderer_PTR_005f2afc,(CVector3i *)&this_ptr->rotation_angle1,(CVector3i *)0x0)
  ;
  if (this_ptr->lighting_active == 0) {
    this_ptr_00 = &g_FireEffectFireballModel;
  }
  else if (this_ptr->lighting_active == 1) {
    this_ptr_00 = &g_FireEffectFireballSmallModel;
  }
  else {
    this_ptr_00 = &g_FireEffectFireballGreenModel;
  }
  pCVar2 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_004625a0(this_ptr_00);
  pCVar4 = pCVar2->frame_bounds;
  pCVar7 = &CStack_100;
  for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
    (pCVar7->min).x = (pCVar4->min).x;
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + (uint)bVar8 * -8 + 4);
    pCVar7 = (CBoundingBox3D *)((int)pCVar7 + ((uint)bVar8 * -2 + 1) * 4);
  }
  iVar3 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_100,0);
  if (iVar3 != 0) {
    core_set_cpp_CDemonSet_setLightingParameters_FUN_005375c0
              (g_CDemonSetPtr,(CVector3f *)this_ptr,(UOrientationVector *)&g_ZeroVector,
               &CStack_100.min,&CStack_100.max,(CMatrix3x3f *)0x0);
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_00462540(this_ptr_00,0.0,-1);
  }
  engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046d080(g_CDemonRenderer_PTR_005f2afc);
  if ((iVar3 != 0) &&
     (iVar3 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046d540
                        (g_CDemonRenderer_PTR_005f2afc), iVar3 == 0)) {
    g_SRenderVertex_ARRAY_0060b014[0].u = 0x80000;
    g_SRenderVertex_ARRAY_0060b014[0].v = 0xf80000;
    g_SRenderVertex_ARRAY_0060b014[1].u = 0xf80000;
    g_SRenderVertex_ARRAY_0060b014[1].v = 0xf80000;
    g_SRenderVertex_ARRAY_0060b014[2].u = 0xf80000;
    g_SRenderVertex_ARRAY_0060b014[2].v = 0x80000;
    g_SRenderVertex_ARRAY_0060b014[3].u = 0x80000;
    g_SRenderVertex_ARRAY_0060b014[3].v = 0x80000;
    engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_0046cee0
              (g_CDemonRenderer_PTR_005f2afc,&g_BillboardCameraRight,(CVector3i *)0x0);
    afStack_ac[1] = -fStack_20;
    afStack_ac[3] = 0.0;
    auStack_c8._8_4_ = (uint)ROUND(afStack_ac[1] * 256.0f);
    iStack_bc = (int)ROUND(afStack_ac[1] * 256.0f);
    iStack_b8 = (int)ROUND(256.0f * 0.0);
    afStack_ac[2] = afStack_ac[1];
    fStack_28 = afStack_ac[1];
    engine_special_cpp_transformAndProjectPoint_FUN_005632a3
              (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->projected_vertex,
               (CVector3i *)(auStack_c8 + 8));
    afStack_ac[1] = fStack_20;
    afStack_ac[3] = 0.0;
    afStack_ac[2] = fStack_28;
    CStack_9c.x = (int)ROUND(fStack_20 * 256.0f);
    CStack_9c.y = (int)ROUND(fStack_28 * 256.0f);
    CStack_9c.z = (int)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_005632a3
              (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[1].projected_vertex,&CStack_9c);
    afStack_ac[1] = fStack_20;
    afStack_ac[2] = fStack_20;
    afStack_ac[3] = 0.0;
    CStack_78.x = (int)ROUND(fStack_20 * 256.0f);
    CStack_78.y = (int)ROUND(fStack_20 * 256.0f);
    CStack_78.z = (int)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_005632a3
              (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[2].projected_vertex,&CStack_78);
    afStack_ac[3] = 0.0;
    afStack_ac[1] = fStack_28;
    afStack_ac[2] = fStack_20;
    auStack_8c._8_4_ = (uint)ROUND(fStack_28 * 256.0f);
    iStack_80 = (int)ROUND(fStack_20 * 256.0f);
    iStack_7c = (int)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_005632a3
              (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[3].projected_vertex,
               (CVector3i *)(auStack_8c + 8));
    if (this_ptr->lighting_active == 1) {
      texture = &g_FireEffectRedSparkTexture;
    }
    else if (this_ptr->lighting_active == 2) {
      texture = &g_FireEffectGreenSparkTexture;
    }
    else {
      texture = &g_SMRGLTextureBasic_005fc9ac;
    }
    engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0046e5e0
              (g_CDemonRenderer_PTR_005f2afc,texture);
    lVar1 = (longlong)this_ptr->timer * (longlong)(0xffff - g_PerspectiveReciprocal);
    g_SRenderVertex_ARRAY_0060b014[0].a =
         (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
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
    g_SRenderVertex_ARRAY_0060b014[1].a = g_SRenderVertex_ARRAY_0060b014[0].a;
    g_SRenderVertex_ARRAY_0060b014[2].a = g_SRenderVertex_ARRAY_0060b014[0].a;
    g_SRenderVertex_ARRAY_0060b014[3].a = g_SRenderVertex_ARRAY_0060b014[0].a;
    engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046d4b0(g_CDemonRenderer_PTR_005f2afc,1);
    engine_drender_cpp_CDemonRenderer_renderVertexAlphaDirect_FUN_0046c510
              (g_CDemonRenderer_PTR_005f2afc,&g_BillboardPrimitive.base);
    engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046d4b0(g_CDemonRenderer_PTR_005f2afc,0);
    engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046d080(g_CDemonRenderer_PTR_005f2afc);
    if ((this_ptr->lighting_active != 1) && (this_ptr->lighting_active != 2)) {
      puVar5 = (uint *)((int)this_ptr + (uint)bVar8 * -8 + 4);
      auStack_c8._0_4_ = (this_ptr->base).position.x;
      *(uint *)(auStack_c8 + (uint)bVar8 * -8 + 4) = *puVar5;
      *(uint *)(auStack_c8 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8) =
           puVar5[(uint)bVar8 * -2 + 1];
      pfVar6 = (float *)((int)this_ptr + (uint)bVar8 * -8 + 0x10);
      fStack_e0 = (this_ptr->base).velocity.x;
      afStack_dc[(uint)bVar8 * -2] = *pfVar6;
      afStack_dc[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] = pfVar6[(uint)bVar8 * -2 + 1];
      iVar3 = 0;
      CStack_100.min.y = 1.0;
      CStack_100.min.x = 0.1;
      pCStack_14 = &(this_ptr->base).acceleration;
      do {
        CStack_100.min.x = CStack_100.min.x * (float)0.69999999999999996;
        fStack_5c = pCStack_14->x * CStack_100.min.x;
        afStack_58[0] = pCStack_14->y * CStack_100.min.x;
        afStack_58[1] = pCStack_14->z * CStack_100.min.x;
        afStack_58[2] = fStack_5c;
        afStack_58[(uint)bVar8 * -2 + 3] = afStack_58[(uint)bVar8 * -2];
        afStack_58[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 4] =
             afStack_58[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
        fStack_e0 = fStack_e0 - afStack_58[2];
        fStack_44 = fStack_e0 * CStack_100.min.x;
        afStack_dc[0] = afStack_dc[0] - afStack_58[3];
        afStack_dc[1] = afStack_dc[1] - fStack_48;
        CStack_100.min.y = CStack_100.min.y * (float)0.69999999999999996;
        world_position = (CVector3f *)auStack_c8;
        fStack_40 = afStack_dc[0] * CStack_100.min.x;
        fStack_3c = afStack_dc[1] * CStack_100.min.x;
        fStack_b0 = fStack_44;
        afStack_ac[(uint)bVar8 * -2] = afStack_58[(uint)bVar8 * -2 + 6];
        afStack_ac[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
             afStack_58[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 7];
        auStack_c8._0_4_ = (float)auStack_c8._0_4_ - fStack_b0;
        auStack_c8._4_4_ = (float)auStack_c8._4_4_ - afStack_ac[0];
        auStack_c8._8_4_ = (float)auStack_c8._8_4_ - afStack_ac[1];
        engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046ce90
                  (g_CDemonRenderer_PTR_005f2afc,world_position);
        engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_0046cee0
                  (g_CDemonRenderer_PTR_005f2afc,&g_BillboardCameraRight,(CVector3i *)0x0);
        afStack_ac[2] = -fStack_1c * CStack_100.min.y;
        CStack_9c.x = 0;
        CStack_d4.x = (int)ROUND(afStack_ac[2] * 256.0f);
        CStack_d4.y = (int)ROUND(afStack_ac[2] * 256.0f);
        CStack_d4.z = (int)ROUND(256.0f * 0.0);
        afStack_ac[3] = afStack_ac[2];
        fStack_18 = afStack_ac[2];
        engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                  (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->projected_vertex,&CStack_d4);
        afStack_ac[2] = fStack_1c * CStack_100.min.y;
        afStack_ac[3] = fStack_18;
        CStack_9c.x = 0;
        CStack_38.x = (int)ROUND(afStack_ac[2] * 256.0f);
        CStack_38.y = (int)ROUND(fStack_18 * 256.0f);
        CStack_38.z = (int)ROUND(256.0f * 0.0);
        fStack_24 = afStack_ac[2];
        engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                  (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[1].projected_vertex,&CStack_38)
        ;
        afStack_ac[2] = fStack_24;
        afStack_ac[3] = fStack_24;
        CStack_9c.x = 0;
        auStack_8c._0_4_ = (uint)ROUND(fStack_24 * 256.0f);
        auStack_8c._4_4_ = (uint)ROUND(fStack_24 * 256.0f);
        auStack_8c._8_4_ = (uint)ROUND(256.0f * 0.0);
        engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                  (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[2].projected_vertex,
                   (CVector3i *)auStack_8c);
        afStack_ac[2] = fStack_18;
        CStack_9c.x = 0;
        afStack_ac[3] = fStack_24;
        CStack_68.x = (int)ROUND(fStack_18 * 256.0f);
        CStack_68.y = (int)ROUND(fStack_24 * 256.0f);
        CStack_68.z = (int)ROUND(256.0f * 0.0);
        engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                  (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[3].projected_vertex,&CStack_68)
        ;
        (*((g_CurrentSceneCamera->base).vtable)->setupPerspectiveAndFog)
                  (g_CurrentSceneCamera,(CVector3f *)this_ptr,(SProjectedVertex *)0x0);
        lVar1 = (longlong)this_ptr->timer * (longlong)(0xffff - g_PerspectiveReciprocal);
        g_SRenderVertex_ARRAY_0060b014[0].a =
             (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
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
        g_SRenderVertex_ARRAY_0060b014[1].a = g_SRenderVertex_ARRAY_0060b014[0].a;
        g_SRenderVertex_ARRAY_0060b014[2].a = g_SRenderVertex_ARRAY_0060b014[0].a;
        g_SRenderVertex_ARRAY_0060b014[3].a = g_SRenderVertex_ARRAY_0060b014[0].a;
        engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046d4b0(g_CDemonRenderer_PTR_005f2afc,1)
        ;
        engine_drender_cpp_CDemonRenderer_renderVertexAlphaDirect_FUN_0046c510
                  (g_CDemonRenderer_PTR_005f2afc,&g_BillboardPrimitive.base);
        engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046d4b0(g_CDemonRenderer_PTR_005f2afc,0)
        ;
        engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046d080(g_CDemonRenderer_PTR_005f2afc);
        iVar3 = iVar3 + 1;
      } while (iVar3 < 3);
    }
  }
  return;
}
