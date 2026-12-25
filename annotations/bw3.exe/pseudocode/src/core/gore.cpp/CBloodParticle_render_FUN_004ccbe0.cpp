// Name: core_gore.cpp_CBloodParticle_render_FUN_004ccbe0
// Address: 004ccbe0
// Address Range: [[004ccbe0, 004cd3e3]]
// Convention: __cdecl
// Signature: void __cdecl core_gore_cpp_CBloodParticle_render_FUN_004ccbe0(CBloodParticle *this_ptr)

#include "nocturne.h"

void __cdecl core_gore_cpp_CBloodParticle_render_FUN_004ccbe0(CBloodParticle *this_ptr)

{
  SRenderVertex *output;
  longlong lVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  float *pfVar5;
  byte bVar6;
  float afStackY_10c8 [999];
  CVector3f *world_position;
  float fStack_10c;
  byte auStack_108 [8];
  int iStack_100;
  CVector3i CStack_fc;
  CVector3i CStack_ec;
  float fStack_e0;
  float afStack_dc [2];
  CVector3i CStack_d4;
  float fStack_c8;
  float afStack_c4 [4];
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  CVector3i CStack_a8;
  CVector3i CStack_9c;
  float fStack_90;
  CVector3f CStack_8c;
  CVector3i CStack_80;
  byte auStack_74 [12];
  int iStack_68;
  int iStack_64;
  uint uStack_60;
  float fStack_5c;
  float fStack_58;
  uint uStack_54;
  float fStack_50;
  float fStack_4c;
  CVector3i aCStack_48 [2];
  int iStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  float fStack_1c;
  float fStack_18;
  int iStack_14;
  
  bVar6 = 0;
  output = g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr;
  auStack_74._8_4_ = (uint)ROUND((this_ptr->base).position.x * 256.0f);
  iStack_68 = (int)ROUND((this_ptr->base).position.y * 256.0f);
  iStack_64 = (int)ROUND((this_ptr->base).position.z * 256.0f);
  engine_special_cpp_transformPoint_FUN_0056356c
            (&output->projected_vertex,(CVector3i *)(auStack_74 + 8));
  if ((int)((output->projected_vertex).screen_x & -0x80000000) == 0) {
    engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046ce90
              (g_CDemonRenderer_PTR_005f2afc,(CVector3f *)this_ptr);
    engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_0046cee0
              (g_CDemonRenderer_PTR_005f2afc,&g_ParticleCameraRotation,(CVector3i *)0x0);
    uStack_60 = 0xbdcccccd;
    fStack_58 = 0.0;
    fStack_5c = -0.1;
    CStack_a8.x = (int)ROUND(256.0f * -0.1);
    CStack_a8.y = (int)ROUND(256.0f * -0.1);
    CStack_a8.z = (int)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_005632a3
              (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->projected_vertex,&CStack_a8);
    uStack_60 = 0x3dcccccd;
    fStack_5c = -0.1;
    fStack_58 = 0.0;
    CStack_9c.x = (int)ROUND(256.0f * 0.1);
    CStack_9c.y = (int)ROUND(256.0f * -0.1);
    CStack_9c.z = (int)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_005632a3
              (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[1].projected_vertex,&CStack_9c);
    uStack_60 = 0x3dcccccd;
    fStack_58 = 0.0;
    fStack_5c = 0.1;
    CStack_fc.x = (int)ROUND(256.0f * 0.1);
    CStack_fc.y = (int)ROUND(256.0f * 0.1);
    CStack_fc.z = (int)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_005632a3
              (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[2].projected_vertex,&CStack_fc);
    uStack_60 = 0xbdcccccd;
    fStack_5c = 0.1;
    fStack_58 = 0.0;
    aCStack_48[0].x = (int)ROUND(256.0f * -0.1);
    aCStack_48[0].y = (int)ROUND(256.0f * 0.1);
    aCStack_48[0].z = (int)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_005632a3
              (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[3].projected_vertex,aCStack_48);
    engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0046e5e0
              (g_CDemonRenderer_PTR_005f2afc,&g_BloodParticleTexture);
    iVar2 = (this_ptr->texture_index & 3U) * 0x400000;
    iVar3 = (this_ptr->texture_index >> 2 & 3U) * 0x400000;
    g_SRenderVertex_ARRAY_0060b014[0].u = iVar2 + 0x80000;
    g_SRenderVertex_ARRAY_0060b014[0].v = iVar3 + 0x80000;
    g_SRenderVertex_ARRAY_0060b014[1].u = iVar2 + 0x380000;
    g_SRenderVertex_ARRAY_0060b014[2].v = iVar3 + 0x380000;
    auStack_108._0_4_ = (uint)ROUND((this_ptr->base).position.x * 256.0f);
    auStack_108._4_4_ = (uint)ROUND((this_ptr->base).position.y * 256.0f);
    iStack_100 = (int)ROUND((this_ptr->base).position.z * 256.0f);
    g_SRenderVertex_ARRAY_0060b014[1].v = g_SRenderVertex_ARRAY_0060b014[0].v;
    g_SRenderVertex_ARRAY_0060b014[2].u = g_SRenderVertex_ARRAY_0060b014[1].u;
    g_SRenderVertex_ARRAY_0060b014[3].u = g_SRenderVertex_ARRAY_0060b014[0].u;
    g_SRenderVertex_ARRAY_0060b014[3].v = g_SRenderVertex_ARRAY_0060b014[2].v;
    core_set_cpp_CDemonSet_computeLighting_FUN_00538400
              (g_CDemonSetPtr,(CVector3i *)auStack_108,&g_BloodParticleViewDirection,0,4);
    core_gore_cpp_getBloodColorParams_FUN_004cc970
              (this_ptr->blood_type,&iStack_28,&iStack_24,&iStack_2c);
    iVar2 = 0;
    do {
      lVar1 = (longlong)iStack_28 *
              (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_0060b014[0].r + iVar2);
      *(uint *)((int)&g_SRenderVertex_ARRAY_0060b014[0].r + iVar2) =
           (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
      lVar1 = (longlong)iStack_24 *
              (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_0060b014[0].g + iVar2);
      *(uint *)((int)&g_SRenderVertex_ARRAY_0060b014[0].g + iVar2) =
           (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
      iVar3 = iVar2 + 0x30;
      lVar1 = (longlong)iStack_2c *
              (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_0060b014[0].b + iVar2);
      *(uint *)((int)&g_SRenderVertex_ARRAY_0060b014[0].b + iVar2) =
           (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
      iVar2 = iVar3;
    } while (iVar3 != 0xc0);
    (*((g_CurrentSceneCamera->base).vtable)->setupPerspectiveAndFog)
              (g_CurrentSceneCamera,(CVector3f *)this_ptr,(SProjectedVertex *)0x0);
    engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046d4c0
              (g_CDemonRenderer_PTR_005f2afc,0xffff - g_PerspectiveReciprocal);
    engine_drender_cpp_CDemonRenderer_renderBlendedDirect_FUN_0046c730
              (g_CDemonRenderer_PTR_005f2afc,&g_SMRGLPrimitiveQuadIndex_01d22e48.base);
    engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046d080(g_CDemonRenderer_PTR_005f2afc);
    fStack_10c = 1.0;
    puVar4 = (uint *)((int)this_ptr + (uint)bVar6 * -8 + 4);
    fStack_90 = (this_ptr->base).position.x;
    *(uint *)((int)&CStack_8c + (uint)bVar6 * -8) = *puVar4;
    *(uint *)((int)&CStack_8c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 4) =
         puVar4[(uint)bVar6 * -2 + 1];
    auStack_108._0_4_ = 0.025;
    iStack_14 = 0;
    pfVar5 = (float *)((int)this_ptr + (uint)bVar6 * -8 + 0x10);
    fStack_50 = (this_ptr->base).velocity.x;
    (&fStack_4c)[(uint)bVar6 * -2] = *pfVar5;
    *(float *)((int)aCStack_48 + (uint)bVar6 * -8 + (uint)bVar6 * -8) = pfVar5[(uint)bVar6 * -2 + 1]
    ;
    do {
      auStack_108._0_4_ = (float)auStack_108._0_4_ * (float)0.69999999999999996;
      afStack_c4[2] = (this_ptr->base).acceleration.x * (float)auStack_108._0_4_;
      afStack_c4[3] = (this_ptr->base).acceleration.y * (float)auStack_108._0_4_;
      fStack_b4 = (this_ptr->base).acceleration.z * (float)auStack_108._0_4_;
      fStack_e0 = afStack_c4[2];
      afStack_dc[(uint)bVar6 * -2] = afStack_c4[(uint)bVar6 * -2 + 3];
      afStack_dc[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
           afStack_c4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4];
      fStack_50 = fStack_50 - fStack_e0;
      fStack_10c = fStack_10c * (float)0.69999999999999996;
      fStack_b0 = fStack_50 * (float)auStack_108._0_4_;
      fStack_4c = fStack_4c - afStack_dc[0];
      aCStack_48[0].x = (int)((float)aCStack_48[0].x - afStack_dc[1]);
      world_position = &CStack_8c;
      fStack_ac = fStack_4c * (float)auStack_108._0_4_;
      CStack_a8.x = (int)((float)aCStack_48[0].x * (float)auStack_108._0_4_);
      fStack_c8 = fStack_b0;
      afStack_c4[(uint)bVar6 * -2] = afStack_c4[(uint)bVar6 * -2 + 6];
      afStack_c4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
           *(float *)((int)&CStack_a8 + (uint)bVar6 * -8 + (uint)bVar6 * -8);
      CStack_8c.x = CStack_8c.x - fStack_c8;
      CStack_8c.y = CStack_8c.y - afStack_c4[0];
      CStack_8c.z = CStack_8c.z - afStack_c4[1];
      engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046ce90
                (g_CDemonRenderer_PTR_005f2afc,world_position);
      engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_0046cee0
                (g_CDemonRenderer_PTR_005f2afc,&g_ParticleCameraRotation,(CVector3i *)0x0);
      fStack_5c = fStack_10c * (float)-0.10000000000000001;
      uStack_54 = 0;
      CStack_ec.x = (int)ROUND(fStack_5c * 256.0f);
      CStack_ec.y = (int)ROUND(fStack_5c * 256.0f);
      CStack_ec.z = (int)ROUND(256.0f * 0.0);
      fStack_58 = fStack_5c;
      fStack_18 = fStack_5c;
      engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->projected_vertex,&CStack_ec);
      fStack_5c = fStack_10c * (float)0.10000000000000001;
      uStack_54 = 0;
      fStack_58 = fStack_18;
      auStack_74._0_4_ = (uint)ROUND(fStack_5c * 256.0f);
      auStack_74._4_4_ = (uint)ROUND(fStack_18 * 256.0f);
      auStack_74._8_4_ = (uint)ROUND(256.0f * 0.0);
      fStack_1c = fStack_5c;
      engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[1].projected_vertex,
                 (CVector3i *)auStack_74);
      fStack_5c = fStack_1c;
      fStack_58 = fStack_1c;
      uStack_54 = 0;
      CStack_80.x = (int)ROUND(fStack_1c * 256.0f);
      CStack_80.y = (int)ROUND(fStack_1c * 256.0f);
      CStack_80.z = (int)ROUND(256.0f * 0.0);
      engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[2].projected_vertex,&CStack_80);
      uStack_54 = 0;
      fStack_5c = fStack_18;
      fStack_58 = fStack_1c;
      CStack_d4.x = (int)ROUND(fStack_18 * 256.0f);
      CStack_d4.y = (int)ROUND(fStack_1c * 256.0f);
      CStack_d4.z = (int)ROUND(256.0f * 0.0);
      engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[3].projected_vertex,&CStack_d4);
      auStack_108._4_4_ = (uint)ROUND(CStack_8c.x * 256.0f);
      iStack_100 = (int)ROUND(CStack_8c.y * 256.0f);
      CStack_fc.x = (int)ROUND(CStack_8c.z * 256.0f);
      core_set_cpp_CDemonSet_computeLighting_FUN_00538400
                (g_CDemonSetPtr,(CVector3i *)(auStack_108 + 4),&g_BloodParticleViewDirection,0,4);
      iVar2 = 0;
      do {
        lVar1 = (longlong)iStack_24 *
                (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_0060b014[0].r + iVar2);
        *(uint *)((int)&g_SRenderVertex_ARRAY_0060b014[0].r + iVar2) =
             (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
        lVar1 = (longlong)iStack_20 *
                (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_0060b014[0].g + iVar2);
        *(uint *)((int)&g_SRenderVertex_ARRAY_0060b014[0].g + iVar2) =
             (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
        iVar3 = iVar2 + 0x30;
        lVar1 = (longlong)iStack_28 *
                (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_0060b014[0].b + iVar2);
        *(uint *)((int)&g_SRenderVertex_ARRAY_0060b014[0].b + iVar2) =
             (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
        iVar2 = iVar3;
      } while (iVar3 != 0xc0);
      (*((g_CurrentSceneCamera->base).vtable)->setupPerspectiveAndFog)
                (g_CurrentSceneCamera,(CVector3f *)this_ptr,(SProjectedVertex *)0x0);
      engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046d4c0
                (g_CDemonRenderer_PTR_005f2afc,0xffff - g_PerspectiveReciprocal);
      engine_drender_cpp_CDemonRenderer_renderBlendedDirect_FUN_0046c730
                (g_CDemonRenderer_PTR_005f2afc,&g_SMRGLPrimitiveQuadIndex_01d22e48.base);
      engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046d080(g_CDemonRenderer_PTR_005f2afc);
      iStack_14 = iStack_14 + 1;
    } while (iStack_14 < 3);
  }
  return;
}
