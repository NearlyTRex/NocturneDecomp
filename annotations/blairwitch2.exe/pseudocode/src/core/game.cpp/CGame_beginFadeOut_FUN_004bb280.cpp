// Name: core_game.cpp_CGame_beginFadeOut_FUN_004bb280
// Address: 004bb280
// Address Range: [[004bb280, 004bb2bf]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_CGame_beginFadeOut_FUN_004bb280(CGame *this_ptr)

#include "nocturne.h"

void __cdecl core_game_cpp_CGame_beginFadeOut_FUN_004bb280(CGame *this_ptr)

{
  CDemonActor *this_ptr_00;
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float afStackY_1058 [3];
  int aiStackY_104c [3];
  float afStackY_1040 [12];
  int aiStackY_1010 [3];
  float afStackY_1004 [980];
  CVector3f *input_local_point;
  float fStack_ac;
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  CBoundingBox3D CStack_94;
  CVector3i CStack_7c;
  float fStack_70;
  float afStack_6c [2];
  int iStack_64;
  int aiStack_60 [2];
  float fStack_58;
  float afStack_54 [2];
  CVector3f CStack_4c;
  float fStack_40;
  float afStack_3c [2];
  CVector3f CStack_34;
  CVector3i CStack_28;
  float fStack_1c;
  float afStack_18 [2];
  
  bVar4 = 0;
  g_IrisFadeType = 3;
  g_IrisFadeCenterX = g_INT_006141b8 / 2;
  g_IrisFadeCenterY = g_INT_006141bc / 2;
  g_IrisFadeRadius = (float)g_INT_006141b8;
  this_ptr_00 = g_CScriptPtr->focus_actor;
  if (this_ptr_00 != (CDemonActor *)0x0) {
    (*((this_ptr_00->vtable)._ub)->getBoundingBox)(this_ptr_00,&CStack_94);
    pCVar2 = &CStack_94;
    pfVar3 = &stack0xffffff54;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      *pfVar3 = (pCVar2->min).x;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
    }
    fStack_40 = fStack_ac + fStack_a0;
    afStack_3c[0] = fStack_a8 + fStack_9c;
    afStack_3c[1] = fStack_a4 + fStack_98;
    fStack_1c = fStack_ac + fStack_a0;
    afStack_18[(uint)bVar4 * -2] = afStack_3c[(uint)bVar4 * -2];
    afStack_18[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
         afStack_3c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
    input_local_point = &CStack_4c;
    fStack_58 = fStack_1c * 0.5f;
    afStack_54[0] = afStack_18[0] * 0.5f;
    afStack_54[1] = afStack_18[1] * 0.5f;
    CStack_4c.x = fStack_1c * 0.5f;
    *(float *)((int)&CStack_4c + (uint)bVar4 * -8 + 4) = afStack_54[(uint)bVar4 * -2];
    *(float *)((int)&CStack_4c + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
         afStack_54[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
              (g_CScriptPtr->focus_actor,input_local_point,&CStack_34);
    fStack_70 = CStack_34.x;
    afStack_6c[(uint)bVar4 * -2] = *(float *)((int)&CStack_34 + (uint)bVar4 * -8 + 4);
    afStack_6c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
         *(float *)((int)&CStack_34 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
    CStack_7c.x = (int)ROUND(fStack_70 * 256.0f);
    CStack_7c.y = (int)ROUND(afStack_6c[0] * 256.0f);
    CStack_7c.z = (int)ROUND(afStack_6c[1] * 256.0f);
    core_dcamera_cpp_CDemonCamera_worldToScreenWithFrustumCull_FUN_0043cbe0
              (&g_CDemonCameraInstance,&CStack_7c,&CStack_28);
    iStack_64 = CStack_28.x;
    aiStack_60[(uint)bVar4 * -2] = *(int *)((int)&CStack_28 + (uint)bVar4 * -8 + 4);
    aiStack_60[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
         *(int *)((int)&CStack_28 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
    if (aiStack_60[1] != 0) {
      g_IrisFadeCenterX =
           (int)((iStack_64 + (iStack_64 >> 0x1f) * -0x10000) -
                (uint)((iStack_64 >> 0x1f) << 0xf < 0)) >> 0x10;
      g_IrisFadeCenterY =
           (int)((aiStack_60[0] + (aiStack_60[0] >> 0x1f) * -0x10000) -
                (uint)((aiStack_60[0] >> 0x1f) << 0xf < 0)) >> 0x10;
      if (0x1e0 < g_INT_006141bc) {
        g_IrisFadeCenterX = (g_IrisFadeCenterX * g_INT_006141b8) / 0x280;
        g_IrisFadeCenterY = (g_IrisFadeCenterY * g_INT_006141bc) / 0x1e0;
        return;
      }
    }
  }
  return;
}
