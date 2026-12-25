// Name: core_fire.cpp_CSpark_render_FUN_004947a0
// Address: 004947a0
// Address Range: [[004947a0, 00494eab]]
// Convention: __cdecl
// Signature: void __cdecl core_fire_cpp_CSpark_render_FUN_004947a0(CSpark *this_ptr)

#include "nocturne.h"

void __cdecl core_fire_cpp_CSpark_render_FUN_004947a0(CSpark *this_ptr)

{
  SRenderVertex *vertex_ptr;
  longlong lVar1;
  int iVar2;
  uint *puVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_10d4 [1012];
  SMRGLTextureBasic *texture;
  CVector3f *world_position;
  float fStack_f4;
  float fStack_f0;
  float fStack_ec;
  float fStack_e8;
  float fStack_e4;
  CVector3f CStack_e0;
  float fStack_d4;
  float fStack_d0;
  uint uStack_cc;
  float fStack_c8;
  float afStack_c4 [2];
  byte auStack_bc [12];
  int iStack_b0;
  int iStack_ac;
  CVector3i CStack_a8;
  float fStack_98;
  float afStack_94 [4];
  float fStack_84;
  CVector3i CStack_80;
  float fStack_74;
  float fStack_70;
  CVector3i CStack_6c;
  CVector3i CStack_5c;
  byte auStack_50 [12];
  int iStack_44;
  int iStack_40;
  CVector3i aCStack_3c [2];
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  CVector3f *pCStack_18;
  int iStack_14;
  
  bVar5 = 0;
  vertex_ptr = g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr;
  auStack_bc._8_4_ = (uint)ROUND((this_ptr->base).position.x * 256.0f);
  iStack_b0 = (int)ROUND((this_ptr->base).position.y * 256.0f);
  iStack_ac = (int)ROUND((this_ptr->base).position.z * 256.0f);
  fStack_24 = 0.4;
  engine_special_cpp_transformPoint_FUN_0055d9ec
            (&vertex_ptr->projected_vertex,(CVector3i *)(auStack_bc + 8));
  iVar2 = engine_drender_cpp_CDemonRenderer_depthTest_FUN_0046cad0
                    (g_CDemonRenderer_PTR_0060b280,vertex_ptr);
  if (iVar2 == 0) {
    return;
  }
  engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046b2b0
            (g_CDemonRenderer_PTR_0060b280,(CVector3f *)this_ptr);
  engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_0046b300
            (g_CDemonRenderer_PTR_0060b280,&g_BillboardCameraRight,(CVector3i *)0x0);
  CStack_e0.z = -0.4;
  fStack_d4 = -0.4;
  fStack_d0 = 0.0;
  CStack_a8.x = (int)ROUND(256.0f * -0.4);
  CStack_a8.y = (int)ROUND(256.0f * -0.4);
  CStack_a8.z = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_0055d723
            (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr->projected_vertex,&CStack_a8);
  CStack_e0.z = 0.4;
  fStack_d4 = -0.4;
  fStack_d0 = 0.0;
  auStack_50._8_4_ = (uint)ROUND(256.0f * 0.4);
  iStack_44 = (int)ROUND(256.0f * -0.4);
  iStack_40 = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_0055d723
            (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[1].projected_vertex,
             (CVector3i *)(auStack_50 + 8));
  CStack_e0.z = 0.4;
  fStack_d4 = 0.4;
  fStack_d0 = 0.0;
  aCStack_3c[0].x = (int)ROUND(256.0f * 0.4);
  aCStack_3c[0].y = (int)ROUND(256.0f * 0.4);
  aCStack_3c[0].z = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_0055d723
            (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[2].projected_vertex,aCStack_3c);
  CStack_e0.z = -0.4;
  fStack_d0 = 0.0;
  fStack_d4 = 0.4;
  CStack_6c.x = (int)ROUND(256.0f * -0.4);
  CStack_6c.y = (int)ROUND(256.0f * 0.4);
  CStack_6c.z = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_0055d723
            (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[3].projected_vertex,&CStack_6c);
  switch(this_ptr->spark_type) {
  case 0:
    texture = &g_FireEffectSparkTexture;
    break;
  case 1:
    texture = &g_FireEffectBlueSparkTexture;
    break;
  case 2:
    texture = &g_FireEffectGreenSparkTexture;
    break;
  case 3:
    texture = (SMRGLTextureBasic *)&DAT_00615154;
    break;
  default:
    goto switchD_00494ea5_default;
  }
  engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0046ca00
            (g_CDemonRenderer_PTR_0060b280,texture);
switchD_00494ea5_default:
  (*((g_CurrentSceneCamera->base).vtable)->setupPerspectiveAndFog)
            (g_CurrentSceneCamera,(CVector3f *)this_ptr,(SProjectedVertex *)0x0);
  lVar1 = (longlong)this_ptr->intensity_current * (longlong)(0xffff - g_PerspectiveReciprocal);
  g_SRenderVertex_ARRAY_00622014[0].a =
       (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
  g_SRenderVertex_ARRAY_00622014[0].r = 0xffff;
  g_SRenderVertex_ARRAY_00622014[0].g = 0xffff;
  g_SRenderVertex_ARRAY_00622014[0].b = 0xffff;
  g_SRenderVertex_ARRAY_00622014[1].r = 0xffff;
  g_SRenderVertex_ARRAY_00622014[1].g = 0xffff;
  g_SRenderVertex_ARRAY_00622014[1].b = 0xffff;
  g_SRenderVertex_ARRAY_00622014[2].r = 0xffff;
  g_SRenderVertex_ARRAY_00622014[2].g = 0xffff;
  g_SRenderVertex_ARRAY_00622014[2].b = 0xffff;
  g_SRenderVertex_ARRAY_00622014[3].r = 0xffff;
  g_SRenderVertex_ARRAY_00622014[3].g = 0xffff;
  g_SRenderVertex_ARRAY_00622014[3].b = 0xffff;
  g_SRenderVertex_ARRAY_00622014[1].a = g_SRenderVertex_ARRAY_00622014[0].a;
  g_SRenderVertex_ARRAY_00622014[2].a = g_SRenderVertex_ARRAY_00622014[0].a;
  g_SRenderVertex_ARRAY_00622014[3].a = g_SRenderVertex_ARRAY_00622014[0].a;
  engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046b8d0(g_CDemonRenderer_PTR_0060b280,1);
  engine_drender_cpp_CDemonRenderer_renderVertexAlphaDirect_FUN_0046a930
            (g_CDemonRenderer_PTR_0060b280,&g_BillboardPrimitive.base);
  engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046b8d0(g_CDemonRenderer_PTR_0060b280,0);
  engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046b4a0(g_CDemonRenderer_PTR_0060b280);
  puVar3 = (uint *)((int)this_ptr + (uint)bVar5 * -8 + 4);
  fStack_e4 = (this_ptr->base).position.x;
  *(uint *)((int)&CStack_e0 + (uint)bVar5 * -8) = *puVar3;
  *(uint *)((int)&CStack_e0 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 4) =
       puVar3[(uint)bVar5 * -2 + 1];
  iStack_14 = 0;
  pfVar4 = (float *)((int)this_ptr + (uint)bVar5 * -8 + 0x10);
  fStack_74 = (this_ptr->base).velocity.x;
  (&fStack_70)[(uint)bVar5 * -2] = *pfVar4;
  *(float *)((int)&CStack_6c + (uint)bVar5 * -8 + (uint)bVar5 * -8) = pfVar4[(uint)bVar5 * -2 + 1];
  pCStack_18 = &(this_ptr->base).acceleration;
  fStack_f0 = 1.0;
  fStack_f4 = 0.025;
  do {
    fStack_f4 = fStack_f4 * (float)0.69999999999999996;
    fStack_c8 = pCStack_18->x * fStack_f4;
    afStack_c4[0] = pCStack_18->y * fStack_f4;
    afStack_c4[1] = pCStack_18->z * fStack_f4;
    fStack_98 = fStack_c8;
    afStack_94[(uint)bVar5 * -2] = afStack_c4[(uint)bVar5 * -2];
    afStack_94[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
         afStack_c4[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
    fStack_74 = fStack_74 - fStack_98;
    fStack_ec = fStack_74 * fStack_f4;
    fStack_70 = fStack_70 - afStack_94[0];
    CStack_6c.x = (int)((float)CStack_6c.x - afStack_94[1]);
    fStack_f0 = fStack_f0 * (float)0.69999999999999996;
    world_position = &CStack_e0;
    fStack_e8 = fStack_70 * fStack_f4;
    fStack_e4 = (float)CStack_6c.x * fStack_f4;
    afStack_94[2] = fStack_ec;
    afStack_94[(uint)bVar5 * -2 + 3] = *(float *)((int)&stack0xffffff18 + (uint)bVar5 * -8);
    afStack_94[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
         *(float *)((int)&stack0xffffff1c + (uint)bVar5 * -8 + (uint)bVar5 * -8);
    CStack_e0.x = CStack_e0.x - afStack_94[2];
    CStack_e0.y = CStack_e0.y - afStack_94[3];
    CStack_e0.z = CStack_e0.z - fStack_84;
    engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046b2b0
              (g_CDemonRenderer_PTR_0060b280,world_position);
    engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_0046b300
              (g_CDemonRenderer_PTR_0060b280,&g_BillboardCameraRight,(CVector3i *)0x0);
    fStack_d4 = -fStack_20 * fStack_f0;
    uStack_cc = 0;
    auStack_bc._0_4_ = (uint)ROUND(fStack_d4 * 256.0f);
    auStack_bc._4_4_ = (uint)ROUND(fStack_d4 * 256.0f);
    auStack_bc._8_4_ = (uint)ROUND(256.0f * 0.0);
    fStack_d0 = fStack_d4;
    fStack_1c = fStack_d4;
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr->projected_vertex,
               (CVector3i *)auStack_bc);
    fStack_d4 = fStack_20 * fStack_f0;
    fStack_d0 = fStack_1c;
    uStack_cc = 0;
    CStack_80.x = (int)ROUND(fStack_d4 * 256.0f);
    CStack_80.y = (int)ROUND(fStack_1c * 256.0f);
    CStack_80.z = (int)ROUND(256.0f * 0.0);
    fStack_24 = fStack_d4;
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[1].projected_vertex,&CStack_80);
    fStack_d4 = fStack_24;
    fStack_d0 = fStack_24;
    uStack_cc = 0;
    auStack_50._0_4_ = (uint)ROUND(fStack_24 * 256.0f);
    auStack_50._4_4_ = (uint)ROUND(fStack_24 * 256.0f);
    auStack_50._8_4_ = (uint)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[2].projected_vertex,
               (CVector3i *)auStack_50);
    fStack_d4 = fStack_1c;
    uStack_cc = 0;
    fStack_d0 = fStack_24;
    CStack_5c.x = (int)ROUND(fStack_1c * 256.0f);
    CStack_5c.y = (int)ROUND(fStack_24 * 256.0f);
    CStack_5c.z = (int)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[3].projected_vertex,&CStack_5c);
    (*((g_CurrentSceneCamera->base).vtable)->setupPerspectiveAndFog)
              (g_CurrentSceneCamera,(CVector3f *)this_ptr,(SProjectedVertex *)0x0);
    lVar1 = (longlong)this_ptr->intensity_current * (longlong)(0xffff - g_PerspectiveReciprocal);
    g_SRenderVertex_ARRAY_00622014[0].a =
         (uint)lVar1 >> 0x10 | (int)((ulonglong)lVar1 >> 0x20) << 0x10;
    g_SRenderVertex_ARRAY_00622014[0].r = 0xffff;
    g_SRenderVertex_ARRAY_00622014[0].g = 0xffff;
    g_SRenderVertex_ARRAY_00622014[0].b = 0xffff;
    g_SRenderVertex_ARRAY_00622014[1].r = 0xffff;
    g_SRenderVertex_ARRAY_00622014[1].g = 0xffff;
    g_SRenderVertex_ARRAY_00622014[1].b = 0xffff;
    g_SRenderVertex_ARRAY_00622014[2].r = 0xffff;
    g_SRenderVertex_ARRAY_00622014[2].g = 0xffff;
    g_SRenderVertex_ARRAY_00622014[2].b = 0xffff;
    g_SRenderVertex_ARRAY_00622014[3].r = 0xffff;
    g_SRenderVertex_ARRAY_00622014[3].g = 0xffff;
    g_SRenderVertex_ARRAY_00622014[3].b = 0xffff;
    g_SRenderVertex_ARRAY_00622014[1].a = g_SRenderVertex_ARRAY_00622014[0].a;
    g_SRenderVertex_ARRAY_00622014[2].a = g_SRenderVertex_ARRAY_00622014[0].a;
    g_SRenderVertex_ARRAY_00622014[3].a = g_SRenderVertex_ARRAY_00622014[0].a;
    engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046b8d0(g_CDemonRenderer_PTR_0060b280,1);
    engine_drender_cpp_CDemonRenderer_renderVertexAlphaDirect_FUN_0046a930
              (g_CDemonRenderer_PTR_0060b280,&g_BillboardPrimitive.base);
    engine_drender_cpp_CDemonRenderer_setBlendMode_FUN_0046b8d0(g_CDemonRenderer_PTR_0060b280,0);
    engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046b4a0(g_CDemonRenderer_PTR_0060b280);
    iStack_14 = iStack_14 + 1;
  } while (iStack_14 < 3);
  return;
}
