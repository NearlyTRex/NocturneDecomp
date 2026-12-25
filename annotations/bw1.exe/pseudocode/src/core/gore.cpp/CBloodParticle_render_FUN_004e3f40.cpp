// Name: core_gore.cpp_CBloodParticle_render_FUN_004e3f40
// Address: 004e3f40
// Address Range: [[004e3f40, 004e472c]]
// Convention: __cdecl
// Signature: void __cdecl core_gore_cpp_CBloodParticle_render_FUN_004e3f40(CBloodParticle *this_ptr)

#include "nocturne.h"

void __cdecl core_gore_cpp_CBloodParticle_render_FUN_004e3f40(CBloodParticle *this_ptr)

{
  SRenderVertex *output;
  EBloodType EVar1;
  longlong lVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint *puVar6;
  float *pfVar7;
  byte bVar8;
  float afStackY_10c8 [999];
  CVector3f *world_position;
  float fStack_10c;
  CVector3i CStack_108;
  byte auStack_f8 [12];
  int iStack_ec;
  int iStack_e8;
  float fStack_e0;
  float afStack_dc [5];
  CVector3f CStack_c8;
  float fStack_bc;
  float afStack_b8 [2];
  byte auStack_b0 [12];
  CVector3i CStack_a4;
  float fStack_98;
  float fStack_94;
  CVector3i CStack_90;
  float fStack_80;
  float fStack_7c;
  CVector3i CStack_78;
  float fStack_68;
  float afStack_64 [2];
  byte auStack_5c [12];
  int iStack_50;
  int iStack_4c;
  CVector3i aCStack_44 [2];
  uint uStack_2c;
  int iStack_28;
  int iStack_24;
  int iStack_20;
  float fStack_1c;
  float fStack_18;
  CVector3f *pCStack_14;
  
  bVar8 = 0;
  output = g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr;
  CStack_108.x = (int)ROUND((this_ptr->base).position.x * 256.0f);
  CStack_108.y = (int)ROUND((this_ptr->base).position.y * 256.0f);
  CStack_108.z = (int)ROUND((this_ptr->base).position.z * 256.0f);
  engine_special_cpp_transformPoint_FUN_0058043c(&output->projected_vertex,&CStack_108);
  if ((int)((output->projected_vertex).screen_x & -0x80000000) != 0) {
    return;
  }
  engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_004837b0
            (g_CDemonRenderer_PTR_00612560,(CVector3f *)this_ptr);
  engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_00483800
            (g_CDemonRenderer_PTR_00612560,&g_ParticleCameraRotation,(CVector3i *)0x0);
  afStack_dc[1] = -0.1;
  afStack_dc[3] = 0.0;
  afStack_dc[2] = -0.1;
  CStack_78.x = (int)ROUND(256.0f * -0.1);
  CStack_78.y = (int)ROUND(256.0f * -0.1);
  CStack_78.z = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_00580173
            (&g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr->projected_vertex,&CStack_78);
  afStack_dc[1] = 0.1;
  afStack_dc[2] = -0.1;
  afStack_dc[3] = 0.0;
  CStack_90.x = (int)ROUND(256.0f * 0.1);
  CStack_90.y = (int)ROUND(256.0f * -0.1);
  CStack_90.z = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_00580173
            (&g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr[1].projected_vertex,&CStack_90);
  afStack_dc[1] = 0.1;
  afStack_dc[3] = 0.0;
  afStack_dc[2] = 0.1;
  auStack_5c._8_4_ = (uint)ROUND(256.0f * 0.1);
  iStack_50 = (int)ROUND(256.0f * 0.1);
  iStack_4c = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_00580173
            (&g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr[2].projected_vertex,
             (CVector3i *)(auStack_5c + 8));
  afStack_dc[1] = -0.1;
  afStack_dc[2] = 0.1;
  afStack_dc[3] = 0.0;
  auStack_f8._8_4_ = (uint)ROUND(256.0f * -0.1);
  iStack_ec = (int)ROUND(256.0f * 0.1);
  iStack_e8 = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_00580173
            (&g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr[3].projected_vertex,
             (CVector3i *)(auStack_f8 + 8));
  engine_drender_cpp_CDemonRenderer_captureTexture_FUN_00484f00
            (g_CDemonRenderer_PTR_00612560,&g_BloodParticleTexture);
  iVar3 = (this_ptr->texture_index & 3U) * 0x400000;
  iVar5 = (this_ptr->texture_index >> 2 & 3U) * 0x400000;
  g_SRenderVertex_ARRAY_00629014[0].u = iVar3 + 0x80000;
  g_SRenderVertex_ARRAY_00629014[0].v = iVar5 + 0x80000;
  g_SRenderVertex_ARRAY_00629014[1].u = iVar3 + 0x380000;
  g_SRenderVertex_ARRAY_00629014[2].v = iVar5 + 0x380000;
  auStack_b0._8_4_ = (uint)ROUND((this_ptr->base).position.x * 256.0f);
  CStack_a4.x = (int)ROUND((this_ptr->base).position.y * 256.0f);
  CStack_a4.y = (int)ROUND((this_ptr->base).position.z * 256.0f);
  g_SRenderVertex_ARRAY_00629014[1].v = g_SRenderVertex_ARRAY_00629014[0].v;
  g_SRenderVertex_ARRAY_00629014[2].u = g_SRenderVertex_ARRAY_00629014[1].u;
  g_SRenderVertex_ARRAY_00629014[3].u = g_SRenderVertex_ARRAY_00629014[0].u;
  g_SRenderVertex_ARRAY_00629014[3].v = g_SRenderVertex_ARRAY_00629014[2].v;
  core_set_cpp_CDemonSet_computeLighting_FUN_00552a70
            (g_CDemonSetPtr,(CVector3i *)(auStack_b0 + 8),&g_BloodParticleViewDirection,0,4);
  EVar1 = this_ptr->blood_type;
  if (EVar1 != BLOOD_TYPE_RED) {
    if (EVar1 < BLOOD_TYPE_NONE) {
      iStack_28 = 0x7f80;
      iStack_24 = 0;
      goto LAB_004e421f;
    }
    if (EVar1 == BLOOD_TYPE_NONE) {
      iStack_28 = 0;
      iStack_24 = 0;
      goto LAB_004e421f;
    }
  }
  iStack_24 = 0x2000;
  iStack_28 = 0;
LAB_004e421f:
  uStack_2c = 0;
  iVar3 = 0;
  do {
    lVar2 = (longlong)iStack_24 *
            (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_00629014[0].r + iVar3);
    *(uint *)((int)&g_SRenderVertex_ARRAY_00629014[0].r + iVar3) =
         (uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10;
    lVar2 = (longlong)iStack_28 *
            (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_00629014[0].g + iVar3);
    *(uint *)((int)&g_SRenderVertex_ARRAY_00629014[0].g + iVar3) =
         (uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10;
    iVar5 = iVar3 + 0x30;
    *(uint *)((int)&g_SRenderVertex_ARRAY_00629014[0].b + iVar3) = 0;
    iVar3 = iVar5;
  } while (iVar5 != 0xc0);
  (*((g_CurrentSceneCamera->base).vtable)->setupPerspectiveAndFog)
            (g_CurrentSceneCamera,(CVector3f *)this_ptr,(SProjectedVertex *)0x0);
  engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_00483de0
            (g_CDemonRenderer_PTR_00612560,0xffff - g_PerspectiveReciprocal);
  engine_drender_cpp_CDemonRenderer_renderBlendedDirect_FUN_00483050
            (g_CDemonRenderer_PTR_00612560,&g_GoreQuadPrimitive.base);
  engine_drender_cpp_CDemonRenderer_matrixPop_FUN_004839a0(g_CDemonRenderer_PTR_00612560);
  CStack_108.x = 0x3f800000;
  puVar6 = (uint *)((int)this_ptr + (uint)bVar8 * -8 + 4);
  afStack_dc[4] = (this_ptr->base).position.x;
  *(uint *)((int)&CStack_c8 + (uint)bVar8 * -8) = *puVar6;
  *(uint *)((int)&CStack_c8 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 4) =
       puVar6[(uint)bVar8 * -2 + 1];
  fStack_10c = 0.025;
  iVar3 = 0;
  pCStack_14 = &(this_ptr->base).acceleration;
  pfVar7 = (float *)((int)this_ptr + (uint)bVar8 * -8 + 0x10);
  fStack_e0 = (this_ptr->base).velocity.x;
  afStack_dc[(uint)bVar8 * -2] = *pfVar7;
  afStack_dc[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] = pfVar7[(uint)bVar8 * -2 + 1];
  do {
    fStack_10c = fStack_10c * (float)0.69999999999999996;
    fStack_80 = pCStack_14->x * fStack_10c;
    fStack_7c = pCStack_14->y * fStack_10c;
    CStack_78.x = (int)(pCStack_14->z * fStack_10c);
    fStack_98 = fStack_80;
    (&fStack_94)[(uint)bVar8 * -2] = (&fStack_7c)[(uint)bVar8 * -2];
    *(uint *)((int)&CStack_90 + (uint)bVar8 * -8 + (uint)bVar8 * -8) =
         *(uint *)((int)&CStack_78 + (uint)bVar8 * -8 + (uint)bVar8 * -8);
    fStack_e0 = fStack_e0 - fStack_98;
    fStack_bc = fStack_e0 * fStack_10c;
    afStack_dc[0] = afStack_dc[0] - fStack_94;
    afStack_dc[1] = afStack_dc[1] - (float)CStack_90.x;
    world_position = &CStack_c8;
    afStack_b8[0] = afStack_dc[0] * fStack_10c;
    afStack_b8[1] = afStack_dc[1] * fStack_10c;
    fStack_68 = fStack_bc;
    afStack_64[(uint)bVar8 * -2] = afStack_b8[(uint)bVar8 * -2];
    afStack_64[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
         afStack_b8[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1];
    CStack_c8.x = CStack_c8.x - fStack_68;
    CStack_c8.y = CStack_c8.y - afStack_64[0];
    CStack_c8.z = CStack_c8.z - afStack_64[1];
    CStack_108.x = (int)((float)CStack_108.x * (float)0.69999999999999996);
    engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_004837b0
              (g_CDemonRenderer_PTR_00612560,world_position);
    engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_00483800
              (g_CDemonRenderer_PTR_00612560,&g_ParticleCameraRotation,(CVector3i *)0x0);
    iVar5 = CStack_108.x;
    afStack_dc[2] = (float)CStack_108.x * (float)-0.10000000000000001;
    afStack_dc[4] = 0.0;
    aCStack_44[0].x = (int)ROUND(afStack_dc[2] * 256.0f);
    aCStack_44[0].y = (int)ROUND(afStack_dc[2] * 256.0f);
    aCStack_44[0].z = (int)ROUND(256.0f * 0.0);
    afStack_dc[3] = afStack_dc[2];
    fStack_18 = afStack_dc[2];
    engine_special_cpp_transformAndProjectPoint_FUN_00580173
              (&g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr->projected_vertex,aCStack_44);
    afStack_dc[2] = (float)iVar5 * (float)0.10000000000000001;
    afStack_dc[4] = 0.0;
    afStack_dc[3] = fStack_18;
    auStack_5c._0_4_ = (uint)ROUND(afStack_dc[2] * 256.0f);
    auStack_5c._4_4_ = (uint)ROUND(fStack_18 * 256.0f);
    auStack_5c._8_4_ = (uint)ROUND(256.0f * 0.0);
    fStack_1c = afStack_dc[2];
    engine_special_cpp_transformAndProjectPoint_FUN_00580173
              (&g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr[1].projected_vertex,
               (CVector3i *)auStack_5c);
    afStack_dc[2] = fStack_1c;
    afStack_dc[3] = fStack_1c;
    afStack_dc[4] = 0.0;
    auStack_f8._0_4_ = (uint)ROUND(fStack_1c * 256.0f);
    auStack_f8._4_4_ = (uint)ROUND(fStack_1c * 256.0f);
    auStack_f8._8_4_ = (uint)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_00580173
              (&g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr[2].projected_vertex,
               (CVector3i *)auStack_f8);
    afStack_dc[4] = 0.0;
    afStack_dc[2] = fStack_18;
    afStack_dc[3] = fStack_1c;
    auStack_b0._0_4_ = (uint)ROUND(fStack_18 * 256.0f);
    auStack_b0._4_4_ = (uint)ROUND(fStack_1c * 256.0f);
    auStack_b0._8_4_ = (uint)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_00580173
              (&g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr[3].projected_vertex,
               (CVector3i *)auStack_b0);
    CStack_a4.x = (int)ROUND(CStack_c8.x * 256.0f);
    CStack_a4.y = (int)ROUND(CStack_c8.y * 256.0f);
    CStack_a4.z = (int)ROUND(CStack_c8.z * 256.0f);
    core_set_cpp_CDemonSet_computeLighting_FUN_00552a70
              (g_CDemonSetPtr,&CStack_a4,&g_BloodParticleViewDirection,0,4);
    iVar5 = 0;
    do {
      lVar2 = (longlong)iStack_20 *
              (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_00629014[0].r + iVar5);
      *(uint *)((int)&g_SRenderVertex_ARRAY_00629014[0].r + iVar5) =
           (uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10;
      lVar2 = (longlong)iStack_24 *
              (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_00629014[0].g + iVar5);
      *(uint *)((int)&g_SRenderVertex_ARRAY_00629014[0].g + iVar5) =
           (uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10;
      iVar4 = iVar5 + 0x30;
      lVar2 = (longlong)iStack_28 *
              (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_00629014[0].b + iVar5);
      *(uint *)((int)&g_SRenderVertex_ARRAY_00629014[0].b + iVar5) =
           (uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10;
      iVar5 = iVar4;
    } while (iVar4 != 0xc0);
    (*((g_CurrentSceneCamera->base).vtable)->setupPerspectiveAndFog)
              (g_CurrentSceneCamera,(CVector3f *)this_ptr,(SProjectedVertex *)0x0);
    engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_00483de0
              (g_CDemonRenderer_PTR_00612560,0xffff - g_PerspectiveReciprocal);
    engine_drender_cpp_CDemonRenderer_renderBlendedDirect_FUN_00483050
              (g_CDemonRenderer_PTR_00612560,&g_GoreQuadPrimitive.base);
    engine_drender_cpp_CDemonRenderer_matrixPop_FUN_004839a0(g_CDemonRenderer_PTR_00612560);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 3);
  return;
}
