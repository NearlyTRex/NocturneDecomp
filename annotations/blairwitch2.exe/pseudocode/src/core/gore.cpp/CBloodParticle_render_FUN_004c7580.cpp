// Name: core_gore.cpp_CBloodParticle_render_FUN_004c7580
// Address: 004c7580
// Address Range: [[004c7580, 004c7d91]]
// Convention: __cdecl
// Signature: void __cdecl core_gore_cpp_CBloodParticle_render_FUN_004c7580(CBloodParticle *this_ptr)

#include "nocturne.h"

void __cdecl core_gore_cpp_CBloodParticle_render_FUN_004c7580(CBloodParticle *this_ptr)

{
  SRenderVertex *output;
  EBloodType EVar1;
  longlong lVar2;
  int iVar3;
  int iVar4;
  uint *puVar5;
  float *pfVar6;
  byte bVar7;
  float afStackY_10d0 [999];
  CVector3f *world_position;
  float fStack_114;
  CVector3i CStack_110;
  byte auStack_100 [12];
  int iStack_f4;
  int iStack_f0;
  float fStack_e8;
  float afStack_e4 [2];
  int *piStack_dc;
  int *piStack_d8;
  float fStack_d4;
  CVector3f CStack_d0;
  float fStack_c4;
  float afStack_c0 [2];
  byte auStack_b8 [12];
  CVector3i CStack_ac;
  float fStack_a0;
  float fStack_9c;
  CVector3i CStack_98;
  float fStack_88;
  float fStack_84;
  CVector3i CStack_80;
  float fStack_70;
  float afStack_6c [2];
  byte auStack_64 [12];
  int iStack_58;
  int iStack_54;
  CVector3i aCStack_4c [2];
  int iStack_34;
  int iStack_30;
  int iStack_2c;
  int iStack_28;
  int *piStack_24;
  float fStack_1c;
  CVector3f *pCStack_18;
  int iStack_14;
  
  bVar7 = 0;
  output = g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr;
  CStack_110.x = (int)ROUND((this_ptr->base).position.x * 256.0f);
  CStack_110.y = (int)ROUND((this_ptr->base).position.y * 256.0f);
  CStack_110.z = (int)ROUND((this_ptr->base).position.z * 256.0f);
  engine_special_cpp_transformPoint_FUN_0055d9ec(&output->projected_vertex,&CStack_110);
  if ((int)((output->projected_vertex).screen_x & -0x80000000) != 0) {
    return;
  }
  engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046b2b0
            (g_CDemonRenderer_PTR_0060b280,(CVector3f *)this_ptr);
  engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_0046b300
            (g_CDemonRenderer_PTR_0060b280,&g_ParticleCameraRotation,(CVector3i *)0x0);
  afStack_e4[1] = -0.1;
  piStack_d8 = (int *)0x0;
  piStack_dc = (int *)0xbdcccccd;
  CStack_80.x = (int)ROUND(256.0f * -0.1);
  CStack_80.y = (int)ROUND(256.0f * -0.1);
  CStack_80.z = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_0055d723
            (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr->projected_vertex,&CStack_80);
  afStack_e4[1] = 0.1;
  piStack_dc = (int *)0xbdcccccd;
  piStack_d8 = (int *)0x0;
  CStack_98.x = (int)ROUND(256.0f * 0.1);
  CStack_98.y = (int)ROUND(256.0f * -0.1);
  CStack_98.z = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_0055d723
            (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[1].projected_vertex,&CStack_98);
  afStack_e4[1] = 0.1;
  piStack_d8 = (int *)0x0;
  piStack_dc = (int *)0x3dcccccd;
  auStack_64._8_4_ = (uint)ROUND(256.0f * 0.1);
  iStack_58 = (int)ROUND(256.0f * 0.1);
  iStack_54 = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_0055d723
            (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[2].projected_vertex,
             (CVector3i *)(auStack_64 + 8));
  afStack_e4[1] = -0.1;
  piStack_dc = (int *)0x3dcccccd;
  piStack_d8 = (int *)0x0;
  auStack_100._8_4_ = (uint)ROUND(256.0f * -0.1);
  iStack_f4 = (int)ROUND(256.0f * 0.1);
  iStack_f0 = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_0055d723
            (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[3].projected_vertex,
             (CVector3i *)(auStack_100 + 8));
  engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0046ca00
            (g_CDemonRenderer_PTR_0060b280,&g_BloodParticleTexture);
  iVar3 = (this_ptr->texture_index & 3U) * 0x400000;
  iVar4 = (this_ptr->texture_index >> 2 & 3U) * 0x400000;
  g_SRenderVertex_ARRAY_00622014[0].u = iVar3 + 0x80000;
  g_SRenderVertex_ARRAY_00622014[0].v = iVar4 + 0x80000;
  g_SRenderVertex_ARRAY_00622014[1].u = iVar3 + 0x380000;
  g_SRenderVertex_ARRAY_00622014[2].v = iVar4 + 0x380000;
  auStack_b8._8_4_ = (uint)ROUND((this_ptr->base).position.x * 256.0f);
  CStack_ac.x = (int)ROUND((this_ptr->base).position.y * 256.0f);
  CStack_ac.y = (int)ROUND((this_ptr->base).position.z * 256.0f);
  g_SRenderVertex_ARRAY_00622014[1].v = g_SRenderVertex_ARRAY_00622014[0].v;
  g_SRenderVertex_ARRAY_00622014[2].u = g_SRenderVertex_ARRAY_00622014[1].u;
  g_SRenderVertex_ARRAY_00622014[3].u = g_SRenderVertex_ARRAY_00622014[0].u;
  g_SRenderVertex_ARRAY_00622014[3].v = g_SRenderVertex_ARRAY_00622014[2].v;
  core_set_cpp_CDemonSet_computeLighting_FUN_005317c0
            (g_CDemonSetPtr,(CVector3i *)(auStack_b8 + 8),&g_BloodParticleViewDirection,0,4);
  piStack_24 = &iStack_30;
  EVar1 = this_ptr->blood_type;
  core_actor_cpp_getRandomInt_FUN_0040cfc0(0x40,0xc0);
  if (EVar1 != BLOOD_TYPE_RED) {
    if (EVar1 < BLOOD_TYPE_NONE) {
      iStack_30 = 0x9a80;
      iStack_34 = 0xb100;
      iStack_2c = 0x9000;
      goto LAB_004c787c;
    }
    if (EVar1 == BLOOD_TYPE_NONE) {
      iStack_30 = 0;
      iStack_34 = 0;
      iStack_2c = 0;
      goto LAB_004c787c;
    }
  }
  iStack_2c = 0x2000;
  *piStack_24 = 0;
  iStack_34 = 0;
LAB_004c787c:
  iVar3 = 0;
  do {
    lVar2 = (longlong)iStack_2c *
            (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_00622014[0].r + iVar3);
    *(uint *)((int)&g_SRenderVertex_ARRAY_00622014[0].r + iVar3) =
         (uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10;
    lVar2 = (longlong)iStack_30 *
            (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_00622014[0].g + iVar3);
    *(uint *)((int)&g_SRenderVertex_ARRAY_00622014[0].g + iVar3) =
         (uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10;
    iVar4 = iVar3 + 0x30;
    lVar2 = (longlong)iStack_34 *
            (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_00622014[0].b + iVar3);
    *(uint *)((int)&g_SRenderVertex_ARRAY_00622014[0].b + iVar3) =
         (uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10;
    iVar3 = iVar4;
  } while (iVar4 != 0xc0);
  (*((g_CurrentSceneCamera->base).vtable)->setupPerspectiveAndFog)
            (g_CurrentSceneCamera,(CVector3f *)this_ptr,(SProjectedVertex *)0x0);
  engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046b8e0
            (g_CDemonRenderer_PTR_0060b280,0xffff - g_PerspectiveReciprocal);
  engine_drender_cpp_CDemonRenderer_renderBlendedDirect_FUN_0046ab50
            (g_CDemonRenderer_PTR_0060b280,&g_GoreQuadPrimitive.base);
  engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046b4a0(g_CDemonRenderer_PTR_0060b280);
  CStack_110.x = 0x3f800000;
  puVar5 = (uint *)((int)this_ptr + (uint)bVar7 * -8 + 4);
  fStack_d4 = (this_ptr->base).position.x;
  *(uint *)((int)&CStack_d0 + (uint)bVar7 * -8) = *puVar5;
  *(uint *)((int)&CStack_d0 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 4) =
       puVar5[(uint)bVar7 * -2 + 1];
  fStack_114 = 0.025;
  iStack_14 = 0;
  pCStack_18 = &(this_ptr->base).acceleration;
  pfVar6 = (float *)((int)this_ptr + (uint)bVar7 * -8 + 0x10);
  fStack_e8 = (this_ptr->base).velocity.x;
  afStack_e4[(uint)bVar7 * -2] = *pfVar6;
  afStack_e4[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] = pfVar6[(uint)bVar7 * -2 + 1];
  do {
    fStack_114 = fStack_114 * (float)0.69999999999999996;
    fStack_88 = pCStack_18->x * fStack_114;
    fStack_84 = pCStack_18->y * fStack_114;
    CStack_80.x = (int)(pCStack_18->z * fStack_114);
    fStack_a0 = fStack_88;
    (&fStack_9c)[(uint)bVar7 * -2] = (&fStack_84)[(uint)bVar7 * -2];
    *(uint *)((int)&CStack_98 + (uint)bVar7 * -8 + (uint)bVar7 * -8) =
         *(uint *)((int)&CStack_80 + (uint)bVar7 * -8 + (uint)bVar7 * -8);
    fStack_e8 = fStack_e8 - fStack_a0;
    fStack_c4 = fStack_e8 * fStack_114;
    afStack_e4[0] = afStack_e4[0] - fStack_9c;
    afStack_e4[1] = afStack_e4[1] - (float)CStack_98.x;
    world_position = &CStack_d0;
    afStack_c0[0] = afStack_e4[0] * fStack_114;
    afStack_c0[1] = afStack_e4[1] * fStack_114;
    fStack_70 = fStack_c4;
    afStack_6c[(uint)bVar7 * -2] = afStack_c0[(uint)bVar7 * -2];
    afStack_6c[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
         afStack_c0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
    CStack_d0.x = CStack_d0.x - fStack_70;
    CStack_d0.y = CStack_d0.y - afStack_6c[0];
    CStack_d0.z = CStack_d0.z - afStack_6c[1];
    CStack_110.x = (int)((float)CStack_110.x * (float)0.69999999999999996);
    engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046b2b0
              (g_CDemonRenderer_PTR_0060b280,world_position);
    engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_0046b300
              (g_CDemonRenderer_PTR_0060b280,&g_ParticleCameraRotation,(CVector3i *)0x0);
    iVar3 = CStack_110.x;
    piStack_dc = (int *)((float)CStack_110.x * (float)-0.10000000000000001);
    fStack_d4 = 0.0;
    aCStack_4c[0].x = (int)ROUND((float)piStack_dc * 256.0f);
    aCStack_4c[0].y = (int)ROUND((float)piStack_dc * 256.0f);
    aCStack_4c[0].z = (int)ROUND(256.0f * 0.0);
    piStack_d8 = piStack_dc;
    fStack_1c = (float)piStack_dc;
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr->projected_vertex,aCStack_4c);
    piStack_dc = (int *)((float)iVar3 * (float)0.10000000000000001);
    fStack_d4 = 0.0;
    piStack_d8 = (int *)fStack_1c;
    auStack_64._0_4_ = (uint)ROUND((float)piStack_dc * 256.0f);
    auStack_64._4_4_ = (uint)ROUND(fStack_1c * 256.0f);
    auStack_64._8_4_ = (uint)ROUND(256.0f * 0.0);
    piStack_24 = piStack_dc;
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[1].projected_vertex,
               (CVector3i *)auStack_64);
    piStack_dc = piStack_24;
    piStack_d8 = piStack_24;
    fStack_d4 = 0.0;
    auStack_100._0_4_ = (uint)ROUND((float)piStack_24 * 256.0f);
    auStack_100._4_4_ = (uint)ROUND((float)piStack_24 * 256.0f);
    auStack_100._8_4_ = (uint)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[2].projected_vertex,
               (CVector3i *)auStack_100);
    fStack_d4 = 0.0;
    piStack_dc = (int *)fStack_1c;
    piStack_d8 = piStack_24;
    auStack_b8._0_4_ = (uint)ROUND(fStack_1c * 256.0f);
    auStack_b8._4_4_ = (uint)ROUND((float)piStack_24 * 256.0f);
    auStack_b8._8_4_ = (uint)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[3].projected_vertex,
               (CVector3i *)auStack_b8);
    CStack_ac.x = (int)ROUND(CStack_d0.x * 256.0f);
    CStack_ac.y = (int)ROUND(CStack_d0.y * 256.0f);
    CStack_ac.z = (int)ROUND(CStack_d0.z * 256.0f);
    core_set_cpp_CDemonSet_computeLighting_FUN_005317c0
              (g_CDemonSetPtr,&CStack_ac,&g_BloodParticleViewDirection,0,4);
    iVar3 = 0;
    do {
      lVar2 = (longlong)iStack_28 *
              (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_00622014[0].r + iVar3);
      *(uint *)((int)&g_SRenderVertex_ARRAY_00622014[0].r + iVar3) =
           (uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10;
      lVar2 = (longlong)iStack_2c *
              (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_00622014[0].g + iVar3);
      *(uint *)((int)&g_SRenderVertex_ARRAY_00622014[0].g + iVar3) =
           (uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10;
      iVar4 = iVar3 + 0x30;
      lVar2 = (longlong)iStack_30 *
              (longlong)*(int *)((int)&g_SRenderVertex_ARRAY_00622014[0].b + iVar3);
      *(uint *)((int)&g_SRenderVertex_ARRAY_00622014[0].b + iVar3) =
           (uint)lVar2 >> 0x10 | (int)((ulonglong)lVar2 >> 0x20) << 0x10;
      iVar3 = iVar4;
    } while (iVar4 != 0xc0);
    (*((g_CurrentSceneCamera->base).vtable)->setupPerspectiveAndFog)
              (g_CurrentSceneCamera,(CVector3f *)this_ptr,(SProjectedVertex *)0x0);
    engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046b8e0
              (g_CDemonRenderer_PTR_0060b280,0xffff - g_PerspectiveReciprocal);
    engine_drender_cpp_CDemonRenderer_renderBlendedDirect_FUN_0046ab50
              (g_CDemonRenderer_PTR_0060b280,&g_GoreQuadPrimitive.base);
    engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046b4a0(g_CDemonRenderer_PTR_0060b280);
    iStack_14 = iStack_14 + 1;
  } while (iStack_14 < 3);
  return;
}
