// Name: core_bmppuzzl.cpp_CAudioRecPuzzle_renderReel_FUN_00412c50
// Address: 00412c50
// Address Range: [[00412c50, 00412ed0]]
// Convention: __cdecl
// Signature: void __cdecl core_bmppuzzl_cpp_CAudioRecPuzzle_renderReel_FUN_00412c50(CAudioRecPuzzle *this_ptr,int x,int y,float angle,int draw_reel)

#include "nocturne.h"

void __cdecl core_bmppuzzl_cpp_CAudioRecPuzzle_renderReel_FUN_00412c50(CAudioRecPuzzle *this_ptr,int x,int y,float angle,int draw_reel)

{
  CDemonSet *pCVar1;
  CKeyFramedModel *pCVar2;
  int iVar3;
  int width;
  CBoundingBox3D *pCVar4;
  float *pfVar5;
  byte bVar6;
  float afStackY_1040 [1007];
  CDemonRenderer *this_ptr_00;
  CKeyFramedModelInstance *this_ptr_01;
  CVector3f *euler_angles;
  CVector3f *translation;
  float in_stack_ffffff90;
  float in_stack_ffffff94;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  CVector3f CStack_58;
  CVector3f CStack_4c;
  float fStack_40;
  float afStack_3c [4];
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  float fStack_20;
  CVector3f CStack_1c;
  
  pCVar1 = g_CDemonSetPtr;
  bVar6 = 0;
  width = 0xfc;
  if (0x280 < g_INT_005fba18) {
    x = (x * 0x280) / g_INT_005fba18;
    y = (y * 0x1e0) / g_INT_005fba1c;
    width = (int)(0x27600 / (longlong)g_INT_005fba18);
  }
  g_CDemonSetPtr->rendering_mode = 1;
  (pCVar1->light_direction).x = -0x482b;
  (pCVar1->light_direction).y = -0x482b;
  (pCVar1->light_direction).z = 0x482b;
  pCVar1->ambient_base_quick = 32000;
  engine_special_cpp_fillDepthRegion_FUN_00560ec2(x,x + width + -1,y,y + width + -1);
  this_ptr_01 = &this_ptr->reel_model;
  pCVar2 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_004625a0(this_ptr_01);
  pCVar4 = pCVar2->frame_bounds;
  pfVar5 = (float *)&stack0xffffff90;
  for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
    *pfVar5 = (pCVar4->min).x;
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + (uint)bVar6 * -8 + 4);
    pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
  }
  engine_drender_cpp_CDemonRenderer_pushViewport_FUN_0046d2f0
            (g_CDemonRenderer_PTR_005f2afc,x,y,width,width);
  CStack_4c.z = -2.0;
  CStack_4c.x = 0.0;
  CStack_4c.y = 0.0;
  engine_drender_cpp_CDemonRenderer_setCameraOriginFromScaledPoint_FUN_0046cb90
            (g_CDemonRenderer_PTR_005f2afc,&CStack_4c);
  engine_drender_cpp_CDemonRenderer_setProjectionScale_FUN_0046d090
            (g_CDemonRenderer_PTR_005f2afc,36.0);
  engine_drender_cpp_CDemonRenderer_setupSceneRendering_FUN_0046cc10
            (g_CDemonRenderer_PTR_005f2afc,&g_ZeroVector);
  engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046ce90
            (g_CDemonRenderer_PTR_005f2afc,&g_ZeroVector);
  afStack_3c[2] = in_stack_ffffff90 + fStack_64;
  afStack_3c[3] = in_stack_ffffff94 + fStack_60;
  fStack_2c = fStack_68 + fStack_5c;
  fStack_28 = in_stack_ffffff90 + fStack_64;
  afStack_3c[(uint)bVar6 * -2 + 6] = afStack_3c[(uint)bVar6 * -2 + 3];
  afStack_3c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 7] =
       afStack_3c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4];
  translation = (CVector3f *)0x0;
  CStack_1c.z = angle;
  euler_angles = &CStack_1c;
  g_PerspectiveReciprocal = 0;
  fStack_40 = fStack_28 * -0.5f;
  afStack_3c[0] = fStack_24 * -0.5f;
  afStack_3c[1] = fStack_20 * -0.5f;
  CStack_58.x = fStack_28 * -0.5f;
  *(float *)((int)&CStack_58 + (uint)bVar6 * -8 + 4) = afStack_3c[(uint)bVar6 * -2];
  this_ptr_00 = g_CDemonRenderer_PTR_005f2afc;
  *(float *)((int)&CStack_58 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
       afStack_3c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
  engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0046cf30
            (this_ptr_00,euler_angles,translation);
  engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0046cf30
            (g_CDemonRenderer_PTR_005f2afc,&g_ZeroVector,&CStack_58);
  if (draw_reel == 0) {
    this_ptr_01 = &this_ptr->reel_shadow_model;
  }
  core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_00462540(this_ptr_01,0.0,-1);
  engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046d080(g_CDemonRenderer_PTR_005f2afc);
  engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046d080(g_CDemonRenderer_PTR_005f2afc);
  engine_drender_cpp_CDemonRenderer_popViewport_FUN_0046d320(g_CDemonRenderer_PTR_005f2afc);
  g_CDemonSetPtr->rendering_mode = 0;
  return;
}
