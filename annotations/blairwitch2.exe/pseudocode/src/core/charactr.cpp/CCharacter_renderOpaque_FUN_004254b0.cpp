// Name: core_charactr.cpp_CCharacter_renderOpaque_FUN_004254b0
// Address: 004254b0
// Address Range: [[004254b0, 004259f2]]
// Convention: __cdecl
// Signature: int __cdecl core_charactr_cpp_CCharacter_renderOpaque_FUN_004254b0(CCharacter *this_ptr)

#include "nocturne.h"

int __cdecl core_charactr_cpp_CCharacter_renderOpaque_FUN_004254b0(CCharacter *this_ptr)

{
  SRenderVertex *pSVar1;
  int iVar2;
  CVector3i *input;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float10 fVar6;
  float10 fVar7;
  float afStackY_1054 [988];
  int skip_shadow_test;
  CBoundingBox3D local_c0;
  CVector3i CStack_a8;
  CVector3i CStack_9c;
  CVector3i CStack_90;
  CVector3i CStack_84;
  float fStack_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float afStack_68 [5];
  CVector3i CStack_54;
  CVector3i CStack_48;
  CVector3i aCStack_3c [2];
  int iStack_24;
  SFollowSlotStruct *pSStack_20;
  SFollowSlotStruct *pSStack_1c;
  int iStack_18;
  
  bVar5 = 0;
  iVar2 = engine_drender_cpp_CDemonRenderer_getAlphaMask_FUN_0046bc80(g_CDemonRenderer_PTR_0060b280)
  ;
  if (iVar2 == 0) {
    this_ptr->was_rendered_opaque = 0;
  }
  if (this_ptr->render_active == 0) {
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004089d0(&this_ptr->base);
    skip_shadow_test = 0;
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_c0);
    pCVar3 = &local_c0;
    pfVar4 = (float *)&stack0xffffff28;
    for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar4 = (pCVar3->min).x;
      pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
      pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
    }
    iStack_24 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041a840
                          ((CBoundingBox3D *)&stack0xffffff28,skip_shadow_test);
    if (iStack_24 != 0) {
      this_ptr->was_rendered_opaque = 1;
      core_charactr_cpp_CCharacter_renderCharacter_FUN_00424bd0(this_ptr);
      core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10(&this_ptr->base);
      iVar2 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046b960
                        (g_CDemonRenderer_PTR_0060b280);
      if ((iVar2 == 0) && (g_CGameHookPtr->debug_follow_slot_display != 0)) {
        afStack_68[2] = 0.0;
        afStack_68[3] = 0.0;
        afStack_68[4] = 0.0;
        pSStack_1c = core_muzzle_cpp_SFollowFormation_getSlots_FUN_0059e0f0
                               (&this_ptr->follow_formation);
        pSStack_20 = pSStack_1c;
        for (; (pSStack_1c != (SFollowSlotStruct *)0x0 &&
               (pSStack_1c->follower != (CCharacter *)0x0)); pSStack_1c = pSStack_1c->next) {
          pfVar4 = (float *)((int)pSStack_1c + (uint)bVar5 * -8 + 0xc);
          fStack_6c = (pSStack_1c->offset).x;
          afStack_68[(uint)bVar5 * -2] = *pfVar4;
          afStack_68[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] = pfVar4[(uint)bVar5 * -2 + 1];
          afStack_68[0] = 0.0;
          aCStack_3c[0].x = (int)ROUND(afStack_68[2] * 256.0f);
          aCStack_3c[0].y = (int)ROUND(afStack_68[3] * 256.0f);
          aCStack_3c[0].z = (int)ROUND(afStack_68[4] * 256.0f);
          engine_special_cpp_transformAndProjectPoint_FUN_0055d723
                    (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr->projected_vertex,aCStack_3c)
          ;
          CStack_48.x = (int)ROUND(fStack_6c * 256.0f);
          CStack_48.y = (int)ROUND(afStack_68[0] * 256.0f);
          CStack_48.z = (int)ROUND(afStack_68[1] * 256.0f);
          engine_special_cpp_transformAndProjectPoint_FUN_0055d723
                    (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[1].projected_vertex,
                     &CStack_48);
          g_INT_01c35e60 = 1;
          engine_3d_c_drawLine2DFromIndices_FUN_00407c40(0,1);
          g_INT_01c35e60 = 2;
          if (pSStack_1c == pSStack_20) {
            g_INT_01c35e60 = 0xfc;
          }
          fVar6 = (float10)fsin((float10)pSStack_1c->heading -
                                (float10)pSStack_1c->spread_angle * (float10)0.5f);
          fStack_6c = (float)(fVar6 * (float10)pSStack_1c->follow_distance);
          fVar6 = (float10)fcos((float10)pSStack_1c->heading -
                                (float10)pSStack_1c->spread_angle * (float10)0.5f);
          afStack_68[1] = (float)(fVar6 * (float10)pSStack_1c->follow_distance);
          CStack_a8.x = (int)ROUND(fStack_6c * 256.0f);
          CStack_a8.y = (int)ROUND(afStack_68[0] * 256.0f);
          CStack_a8.z = (int)ROUND(afStack_68[1] * 256.0f);
          engine_special_cpp_transformAndProjectPoint_FUN_0055d723
                    (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[2].projected_vertex,
                     &CStack_a8);
          engine_3d_c_drawLine2DFromIndices_FUN_00407c40(0,2);
          fVar6 = (float10)fsin((float10)pSStack_1c->spread_angle * (float10)0.5f +
                                (float10)pSStack_1c->heading);
          fStack_6c = (float)(fVar6 * (float10)pSStack_1c->follow_distance);
          fVar6 = (float10)fcos((float10)pSStack_1c->spread_angle * (float10)0.5f +
                                (float10)pSStack_1c->heading);
          afStack_68[1] = (float)(fVar6 * (float10)pSStack_1c->follow_distance);
          CStack_9c.x = (int)ROUND(fStack_6c * 256.0f);
          CStack_9c.y = (int)ROUND(afStack_68[0] * 256.0f);
          CStack_9c.z = (int)ROUND(afStack_68[1] * 256.0f);
          engine_special_cpp_transformAndProjectPoint_FUN_0055d723
                    (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[3].projected_vertex,
                     &CStack_9c);
          engine_3d_c_drawLine2DFromIndices_FUN_00407c40(0,3);
          if ((CVector3f *)&fStack_6c != &pSStack_1c->offset) {
            fStack_6c = (pSStack_1c->offset).x;
            afStack_68[0] = (pSStack_1c->offset).y;
            afStack_68[1] = (pSStack_1c->offset).z;
          }
          iVar2 = 0;
          do {
            fStack_74 = 0.0;
            fVar6 = (float10)fsin((float10)iVar2 * (float10)0.3141593f);
            fVar7 = (float10)fcos((float10)iVar2 * (float10)0.3141593f);
            fStack_78 = (float)(fVar6 * (float10)pSStack_1c->follower_radius + (float10)fStack_6c);
            fStack_70 = (float)(fVar7 * (float10)pSStack_1c->follower_radius +
                               (float10)afStack_68[1]);
            iStack_18 = iVar2;
            if (iVar2 == 0) {
              CStack_90.x = (int)ROUND(fStack_78 * 256.0f);
              CStack_90.y = (int)ROUND(256.0f * 0.0);
              CStack_90.z = (int)ROUND(fStack_70 * 256.0f);
              input = &CStack_90;
            }
            else {
              CStack_54.x = (int)ROUND(fStack_78 * 256.0f);
              CStack_54.y = (int)ROUND(256.0f * 0.0);
              CStack_54.z = (int)ROUND(fStack_70 * 256.0f);
              engine_special_cpp_transformAndProjectPoint_FUN_0055d723
                        (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[1].projected_vertex,
                         &CStack_54);
              g_INT_01c35e60 = 4;
              engine_3d_c_drawLine2DFromIndices_FUN_00407c40(0,1);
              CStack_84.x = (int)ROUND(fStack_78 * 256.0f);
              CStack_84.y = (int)ROUND(fStack_74 * 256.0f);
              CStack_84.z = (int)ROUND(fStack_70 * 256.0f);
              input = &CStack_84;
            }
            engine_special_cpp_transformAndProjectPoint_FUN_0055d723
                      (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr->projected_vertex,input);
            iVar2 = iVar2 + 1;
          } while (iVar2 < 0x15);
          pSVar1 = g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr;
          if ((int)(pSVar1[1].projected_vertex.screen_x & -0x80000000) == 0) {
            engine_2d_c_drawText_FUN_00401fe0
                      ((char *)pSStack_1c->follower,pSVar1[1].projected_vertex.screen_x >> 0x10,
                       pSVar1[1].projected_vertex.screen_y >> 0x10);
          }
        }
      }
      core_actor_cpp_CDemonActor_setupRenderState_FUN_004089d0(&this_ptr->base);
      if ((g_RenderMotionDebug != 0) &&
         (iVar2 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046b960
                            (g_CDemonRenderer_PTR_0060b280), iVar2 == 0)) {
        core_motion_cpp_CMotionController_render_FUN_005042e0
                  (&(this_ptr->model).base,&this_ptr->base);
        (*((this_ptr->base).vtable._ub)->renderTargetPoints)(&this_ptr->base);
      }
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10(&this_ptr->base);
    return (int)pSStack_20;
  }
  return 0;
}
