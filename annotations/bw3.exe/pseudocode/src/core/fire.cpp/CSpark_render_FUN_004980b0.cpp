// Name: core_fire.cpp_CSpark_render_FUN_004980b0
// Address: 004980b0
// Address Range: [[004980b0, 00498895]]
// Convention: __cdecl
// Signature: void __cdecl core_fire_cpp_CSpark_render_FUN_004980b0(CSpark *this_ptr)

#include "nocturne.h"

void __cdecl core_fire_cpp_CSpark_render_FUN_004980b0(CSpark *this_ptr)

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
  CVector3i CStack_e0;
  float fStack_d4;
  float afStack_d0 [4];
  float fStack_c0;
  byte auStack_bc [12];
  int iStack_b0;
  int iStack_ac;
  CVector3i CStack_a8;
  byte auStack_98 [12];
  int iStack_8c;
  int iStack_88;
  CVector3i CStack_80;
  float fStack_74;
  float fStack_70;
  uint uStack_6c;
  float fStack_68;
  float fStack_64;
  CVector3i CStack_60;
  CVector3f CStack_50;
  float fStack_44;
  float fStack_40;
  CVector3i aCStack_3c [2];
  float fStack_24;
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  int iStack_14;
  
  bVar5 = 0;
  fStack_20 = 0.4;
  if (this_ptr->spark_type == 6) {
    fStack_20 = 0.1;
  }
  vertex_ptr = g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr;
  aCStack_3c[0].x = (int)ROUND((this_ptr->base).position.x * 256.0f);
  aCStack_3c[0].y = (int)ROUND((this_ptr->base).position.y * 256.0f);
  aCStack_3c[0].z = (int)ROUND((this_ptr->base).position.z * 256.0f);
  engine_special_cpp_transformPoint_FUN_0056356c(&vertex_ptr->projected_vertex,aCStack_3c);
  iVar2 = engine_drender_cpp_CDemonRenderer_depthTest_FUN_0046e6b0
                    (g_CDemonRenderer_PTR_005f2afc,vertex_ptr);
  if (iVar2 == 0) {
    return;
  }
  engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046ce90
            (g_CDemonRenderer_PTR_005f2afc,(CVector3f *)this_ptr);
  engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_0046cee0
            (g_CDemonRenderer_PTR_005f2afc,&g_BillboardCameraRight,(CVector3i *)0x0);
  CStack_80.z = (int)-fStack_20;
  fStack_70 = 0.0;
  CStack_a8.x = (int)ROUND((float)CStack_80.z * 256.0f);
  CStack_a8.y = (int)ROUND((float)CStack_80.z * 256.0f);
  CStack_a8.z = (int)ROUND(256.0f * 0.0);
  fStack_74 = (float)CStack_80.z;
  fStack_24 = (float)CStack_80.z;
  engine_special_cpp_transformAndProjectPoint_FUN_005632a3
            (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->projected_vertex,&CStack_a8);
  fStack_70 = 0.0;
  CStack_80.z = (int)fStack_20;
  fStack_74 = fStack_24;
  auStack_bc._8_4_ = (uint)ROUND(fStack_20 * 256.0f);
  iStack_b0 = (int)ROUND(fStack_24 * 256.0f);
  iStack_ac = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_005632a3
            (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[1].projected_vertex,
             (CVector3i *)(auStack_bc + 8));
  CStack_80.z = (int)fStack_20;
  fStack_74 = fStack_20;
  fStack_70 = 0.0;
  auStack_98._8_4_ = (uint)ROUND(fStack_20 * 256.0f);
  iStack_8c = (int)ROUND(fStack_20 * 256.0f);
  iStack_88 = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_005632a3
            (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[2].projected_vertex,
             (CVector3i *)(auStack_98 + 8));
  CStack_80.z = (int)fStack_24;
  fStack_74 = fStack_20;
  fStack_70 = 0.0;
  CStack_60.x = (int)ROUND(fStack_24 * 256.0f);
  CStack_60.y = (int)ROUND(fStack_20 * 256.0f);
  CStack_60.z = (int)ROUND(256.0f * 0.0);
  engine_special_cpp_transformAndProjectPoint_FUN_005632a3
            (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[3].projected_vertex,&CStack_60);
  switch(this_ptr->spark_type) {
  case 0:
  case 6:
    texture = &g_SMRGLTextureBasic_005fc9ac;
    break;
  case 1:
    texture = &g_SMRGLTextureBasic_005fc9c4;
    break;
  case 2:
    texture = &g_FireEffectGreenSparkTexture;
    break;
  case 3:
    texture = (SMRGLTextureBasic *)&DAT_005fc9f4;
    break;
  case 4:
    texture = (SMRGLTextureBasic *)&DAT_005fca0c;
    break;
  case 5:
    texture = (SMRGLTextureBasic *)&DAT_005fca24;
    break;
  default:
    goto switchD_0049888f_default;
  }
  engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0046e5e0
            (g_CDemonRenderer_PTR_005f2afc,texture);
switchD_0049888f_default:
  (*((g_CurrentSceneCamera->base).vtable)->setupPerspectiveAndFog)
            (g_CurrentSceneCamera,(CVector3f *)this_ptr,(SProjectedVertex *)0x0);
  lVar1 = (longlong)this_ptr->intensity_current * (longlong)(0xffff - g_PerspectiveReciprocal);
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
  puVar3 = (uint *)((int)this_ptr + (uint)bVar5 * -8 + 4);
  CStack_50.x = (this_ptr->base).position.x;
  *(uint *)((int)&CStack_50 + (uint)bVar5 * -8 + 4) = *puVar3;
  *(uint *)((int)&CStack_50 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
       puVar3[(uint)bVar5 * -2 + 1];
  fStack_f4 = 1.0;
  fStack_f0 = 0.025;
  pfVar4 = (float *)((int)this_ptr + (uint)bVar5 * -8 + 0x10);
  fStack_d4 = (this_ptr->base).velocity.x;
  afStack_d0[(uint)bVar5 * -2] = *pfVar4;
  afStack_d0[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] = pfVar4[(uint)bVar5 * -2 + 1];
  iStack_14 = 0;
  do {
    fStack_f0 = fStack_f0 * (float)0.69999999999999996;
    fStack_44 = (this_ptr->base).acceleration.x * fStack_f0;
    fStack_40 = (this_ptr->base).acceleration.y * fStack_f0;
    aCStack_3c[0].x = (int)((this_ptr->base).acceleration.z * fStack_f0);
    fStack_ec = fStack_44;
    *(float *)((int)&stack0xffffff18 + (uint)bVar5 * -8) = (&fStack_40)[(uint)bVar5 * -2];
    *(uint *)((int)&stack0xffffff1c + (uint)bVar5 * -8 + (uint)bVar5 * -8) =
         *(uint *)((int)aCStack_3c + (uint)bVar5 * -8 + (uint)bVar5 * -8);
    fStack_d4 = fStack_d4 - fStack_ec;
    fStack_68 = fStack_d4 * fStack_f0;
    afStack_d0[0] = afStack_d0[0] - fStack_e8;
    afStack_d0[1] = afStack_d0[1] - fStack_e4;
    world_position = &CStack_50;
    fStack_64 = afStack_d0[0] * fStack_f0;
    CStack_60.x = (int)(afStack_d0[1] * fStack_f0);
    afStack_d0[2] = fStack_68;
    afStack_d0[(uint)bVar5 * -2 + 3] = (&fStack_64)[(uint)bVar5 * -2];
    afStack_d0[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
         *(float *)((int)&CStack_60 + (uint)bVar5 * -8 + (uint)bVar5 * -8);
    CStack_50.x = CStack_50.x - afStack_d0[2];
    CStack_50.y = CStack_50.y - afStack_d0[3];
    CStack_50.z = CStack_50.z - fStack_c0;
    fStack_f4 = fStack_f4 * (float)0.69999999999999996;
    engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046ce90
              (g_CDemonRenderer_PTR_005f2afc,world_position);
    engine_drender_cpp_CDemonRenderer_applyDirectTransform_FUN_0046cee0
              (g_CDemonRenderer_PTR_005f2afc,&g_BillboardCameraRight,(CVector3i *)0x0);
    fStack_74 = -fStack_1c * fStack_f4;
    uStack_6c = 0;
    auStack_bc._0_4_ = (uint)ROUND(fStack_74 * 256.0f);
    auStack_bc._4_4_ = (uint)ROUND(fStack_74 * 256.0f);
    auStack_bc._8_4_ = (uint)ROUND(256.0f * 0.0);
    fStack_70 = fStack_74;
    fStack_18 = fStack_74;
    engine_special_cpp_transformAndProjectPoint_FUN_005632a3
              (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->projected_vertex,
               (CVector3i *)auStack_bc);
    fStack_74 = fStack_1c * fStack_f4;
    fStack_70 = fStack_18;
    uStack_6c = 0;
    auStack_98._0_4_ = (uint)ROUND(fStack_74 * 256.0f);
    auStack_98._4_4_ = (uint)ROUND(fStack_18 * 256.0f);
    auStack_98._8_4_ = (uint)ROUND(256.0f * 0.0);
    fStack_20 = fStack_74;
    engine_special_cpp_transformAndProjectPoint_FUN_005632a3
              (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[1].projected_vertex,
               (CVector3i *)auStack_98);
    uStack_6c = 0;
    fStack_74 = fStack_20;
    fStack_70 = fStack_20;
    CStack_e0.x = (int)ROUND(fStack_20 * 256.0f);
    CStack_e0.y = (int)ROUND(fStack_20 * 256.0f);
    CStack_e0.z = (int)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_005632a3
              (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[2].projected_vertex,&CStack_e0);
    fStack_74 = fStack_18;
    uStack_6c = 0;
    fStack_70 = fStack_20;
    CStack_80.x = (int)ROUND(fStack_18 * 256.0f);
    CStack_80.y = (int)ROUND(fStack_20 * 256.0f);
    CStack_80.z = (int)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_005632a3
              (&g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr[3].projected_vertex,&CStack_80);
    (*((g_CurrentSceneCamera->base).vtable)->setupPerspectiveAndFog)
              (g_CurrentSceneCamera,(CVector3f *)this_ptr,(SProjectedVertex *)0x0);
    lVar1 = (longlong)this_ptr->intensity_current * (longlong)(0xffff - g_PerspectiveReciprocal);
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
    iStack_14 = iStack_14 + 1;
  } while (iStack_14 < 3);
  return;
}
