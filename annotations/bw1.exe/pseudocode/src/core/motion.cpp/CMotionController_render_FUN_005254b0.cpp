// Name: core_motion.cpp_CMotionController_render_FUN_005254b0
// Address: 005254b0
// Address Range: [[005254b0, 0052568f]]
// Convention: __cdecl
// Signature: void __cdecl core_motion_cpp_CMotionController_render_FUN_005254b0(CMotionController *this_ptr,CDemonActor *actor)

#include "nocturne.h"

void __cdecl core_motion_cpp_CMotionController_render_FUN_005254b0(CMotionController *this_ptr,CDemonActor *actor)

{
  char cVar1;
  SRenderVertex *pSVar2;
  int x;
  SMotion *pSVar3;
  char *pcVar4;
  char *pcVar5;
  int iVar6;
  CBoundingBox3D *pCVar7;
  float *pfVar8;
  byte bVar9;
  double dVar10;
  char local_c0 [100];
  CBoundingBox3D local_5c;
  float local_44 [4];
  float local_34;
  CVector3i local_2c;
  float local_20;
  float local_1c;
  uint local_18;
  int local_14;
  
  bVar9 = 0;
  if ((g_RenderMotionDebug != 0) &&
     (local_20 = (float)engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00483e60
                                  (g_CDemonRenderer_PTR_00612560), local_20 == 0.0)) {
    (*((actor->vtable)._ub)->getBoundingBox)(actor,&local_5c);
    pCVar7 = &local_5c;
    pfVar8 = local_44;
    for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
      *pfVar8 = (pCVar7->min).x;
      pCVar7 = (CBoundingBox3D *)((int)pCVar7 + ((uint)bVar9 * -2 + 1) * 4);
      pfVar8 = pfVar8 + (uint)bVar9 * -2 + 1;
    }
    local_1c = local_34;
    local_18 = 0;
    local_2c.x = (int)ROUND(local_20 * 256.0f);
    local_2c.y = (int)ROUND(local_34 * 256.0f);
    local_2c.z = (int)ROUND(256.0f * 0.0);
    engine_special_cpp_transformAndProjectPoint_FUN_00580173
              (&g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr[19999].projected_vertex,&local_2c);
    pSVar2 = g_CDemonRenderer_PTR_00612560->vertex_buffer_ptr;
    if ((int)(pSVar2[19999].projected_vertex.screen_x & -0x80000000) == 0) {
      iVar6 = pSVar2[19999].projected_vertex.screen_y >> 0x10;
      local_14 = (pSVar2[19999].projected_vertex.screen_x >> 0x10) + -0x23;
      engine_2d_c_drawText_FUN_00401fe0(actor->actor_name,local_14,iVar6 + -0x21);
      if ((this_ptr->state_index < 0) ||
         (pSVar3 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770(this_ptr),
         pSVar3->state_index == this_ptr->state_index)) {
        pcVar5 = core_motion_cpp_CMotionController_getCurrentStateName_FUN_00524a10(this_ptr);
        pcVar4 = local_c0;
        do {
          cVar1 = *pcVar5;
          *pcVar4 = cVar1;
          if (cVar1 == '\0') break;
          cVar1 = pcVar5[1];
          pcVar5 = pcVar5 + 2;
          pcVar4[1] = cVar1;
          pcVar4 = pcVar4 + 2;
        } while (cVar1 != '\0');
      }
      else {
        core_motion_cpp_CMotionController_getMotionList_FUN_00524a00(this_ptr);
        pcVar4 = core_motion_cpp_CMotionController_getCurrentStateName_FUN_00524a10(this_ptr);
        _sprintf(local_c0,"%s -> %s",pcVar4);
      }
      x = local_14;
      engine_2d_c_drawText_FUN_00401fe0(local_c0,local_14,iVar6 + -0x16);
      dVar10 = (double)this_ptr->current_frame_number;
      pSVar3 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770(this_ptr);
      _sprintf(local_c0,"%s : %5.2f",pSVar3,dVar10);
      engine_2d_c_drawText_FUN_00401fe0(local_c0,x,iVar6 + -0xb);
      return;
    }
  }
  return;
}
