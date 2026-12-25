// Name: core_bmppuzzl.cpp_CAudioRecPuzzle_renderReel_FUN_00416fa0
// Address: 00416fa0
// Address Range: [[00416fa0, 0041722c]]
// Convention: __cdecl
// Signature: void __cdecl core_bmppuzzl_cpp_CAudioRecPuzzle_renderReel_FUN_00416fa0(CAudioRecPuzzle *this_ptr,int x,int y,float angle,int draw_reel)

#include "nocturne.h"

void __cdecl core_bmppuzzl_cpp_CAudioRecPuzzle_renderReel_FUN_00416fa0(CAudioRecPuzzle *this_ptr,int x,int y,float angle,int draw_reel)

{
  CDemonSet *pCVar1;
  CKeyFramedModel *pCVar2;
  int iVar3;
  int width;
  CBoundingBox3D *pCVar4;
  float *pfVar5;
  byte bVar6;
  float afStackY_1028 [1001];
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
  if (0x280 < g_INT_0061b498) {
    x = (x * 0x280) / g_INT_0061b498;
    y = (y * 0x1e0) / g_INT_0061b49c;
    width = (int)(0x27600 / (longlong)g_INT_0061b498);
  }
  g_CDemonSetPtr->rendering_mode = 1;
  (pCVar1->light_direction).x = -0x482b;
  (pCVar1->light_direction).y = -0x482b;
  (pCVar1->light_direction).z = 0x482b;
  pCVar1->ambient_base_quick = 32000;
  engine_special_cpp_fillDepthRegion_FUN_0057dd92(x,x + width + -1,y,y + width + -1);
  this_ptr_01 = &this_ptr->reel_model;
  pCVar2 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_00468900(this_ptr_01);
  pCVar4 = pCVar2->frame_bounds;
  pfVar5 = (float *)&stack0xffffff90;
  for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
    *pfVar5 = (pCVar4->min).x;
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + (uint)bVar6 * -8 + 4);
    pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
  }
  engine_drender_cpp_CDemonRenderer_pushViewport_FUN_00483c10
            (g_CDemonRenderer_PTR_00612560,x,y,width,width);
  CStack_58.z = -2.0;
  CStack_58.x = 0.0;
  CStack_58.y = 0.0;
  engine_drender_cpp_CDemonRenderer_setCameraOriginFromScaledPoint_FUN_004834b0
            (g_CDemonRenderer_PTR_00612560,&CStack_58);
  engine_drender_cpp_CDemonRenderer_setProjectionScale_FUN_004839b0
            (g_CDemonRenderer_PTR_00612560,36.0);
  engine_drender_cpp_CDemonRenderer_setupSceneRendering_FUN_00483530
            (g_CDemonRenderer_PTR_00612560,&g_ZeroVector);
  engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_004837b0
            (g_CDemonRenderer_PTR_00612560,&g_ZeroVector);
  fStack_40 = in_stack_ffffff90 + fStack_64;
  afStack_3c[0] = in_stack_ffffff94 + fStack_60;
  afStack_3c[1] = fStack_68 + fStack_5c;
  afStack_3c[2] = in_stack_ffffff90 + fStack_64;
  afStack_3c[(uint)bVar6 * -2 + 3] = afStack_3c[(uint)bVar6 * -2];
  afStack_3c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4] =
       afStack_3c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
  g_PerspectiveReciprocal = 0;
  CStack_4c.x = 0.0;
  CStack_4c.y = 0.0;
  translation = (CVector3f *)0x0;
  CStack_4c.z = angle;
  euler_angles = &CStack_4c;
  fStack_28 = afStack_3c[2] * -0.5f;
  fStack_24 = afStack_3c[3] * -0.5f;
  fStack_20 = fStack_2c * -0.5f;
  CStack_1c.x = afStack_3c[2] * -0.5f;
  *(float *)((int)&CStack_1c + (uint)bVar6 * -8 + 4) = afStack_3c[(uint)bVar6 * -2 + 6];
  this_ptr_00 = g_CDemonRenderer_PTR_00612560;
  *(float *)((int)&CStack_1c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
       afStack_3c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 7];
  engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_00483850
            (this_ptr_00,euler_angles,translation);
  engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_00483850
            (g_CDemonRenderer_PTR_00612560,&g_ZeroVector,&CStack_1c);
  if (draw_reel == 0) {
    this_ptr_01 = &this_ptr->reel_shadow_model;
  }
  core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004688a0(this_ptr_01,0.0,-1);
  engine_drender_cpp_CDemonRenderer_matrixPop_FUN_004839a0(g_CDemonRenderer_PTR_00612560);
  engine_drender_cpp_CDemonRenderer_matrixPop_FUN_004839a0(g_CDemonRenderer_PTR_00612560);
  engine_drender_cpp_CDemonRenderer_popViewport_FUN_00483c40(g_CDemonRenderer_PTR_00612560);
  g_CDemonSetPtr->rendering_mode = 0;
  return;
}
