// Name: core_waypoint.cpp_CWayPoint_renderOpaque_FUN_00587e90
// Address: 00587e90
// Address Range: [[00587e90, 0058822a]]
// Convention: __cdecl
// Signature: int __cdecl core_waypoint_cpp_CWayPoint_renderOpaque_FUN_00587e90(CWayPoint *this_ptr)

#include "nocturne.h"

int __cdecl core_waypoint_cpp_CWayPoint_renderOpaque_FUN_00587e90(CWayPoint *this_ptr)

{
  CWayPoint *this_ptr_00;
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float afStackY_10a0 [983];
  CVector3f *pCVar5;
  CBoundingBox3D CStack_130;
  CBoundingBox3D CStack_118;
  float fStack_100;
  float fStack_fc;
  float fStack_f8;
  float fStack_f4;
  float fStack_f0;
  float fStack_ec;
  float fStack_e8;
  float fStack_e4;
  float fStack_e0;
  float afStack_dc [3];
  CVector3i CStack_d0;
  float fStack_c4;
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  float afStack_b4 [2];
  CVector3f CStack_ac;
  CVector3f CStack_a0;
  float fStack_94;
  float fStack_90;
  float fStack_8c;
  CVector3i CStack_88;
  float fStack_7c;
  float afStack_78 [4];
  float fStack_68;
  CVector3f CStack_64;
  float fStack_58;
  float afStack_54 [4];
  float fStack_44;
  CVector3f CStack_40;
  float fStack_34;
  float afStack_30 [4];
  float fStack_20;
  float fStack_1c;
  float fStack_18;
  float fStack_14;
  float *pfStack_10;
  CWayPoint *pCStack_c;
  int iStack_8;
  
  bVar4 = 0;
  iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046b960(g_CDemonRenderer_PTR_0060b280)
  ;
  if (((iVar1 == 0) && (g_CDemonMission_PTR_00618170->is_in_editor == 0)) &&
     (g_CGameHookPtr->debug_waypoint_display != 0)) {
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004089d0((CDemonActor *)this_ptr);
    (*((this_ptr->base).base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_118);
    pCVar2 = &CStack_118;
    pfVar3 = &fStack_100;
    for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
      *pfVar3 = (pCVar2->min).x;
      pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
      pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
    }
    fStack_34 = fStack_100 + fStack_f4;
    afStack_30[0] = fStack_fc + fStack_f0;
    afStack_30[1] = fStack_f8 + fStack_ec;
    afStack_30[2] = fStack_100 + fStack_f4;
    afStack_30[(uint)bVar4 * -2 + 3] = afStack_30[(uint)bVar4 * -2];
    afStack_30[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4] =
         afStack_30[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
    fStack_7c = afStack_30[2] * 0.5f;
    afStack_78[0] = afStack_30[3] * 0.5f;
    afStack_78[1] = fStack_20 * 0.5f;
    fStack_1c = afStack_30[2] * 0.5f;
    afStack_30[(uint)bVar4 * -2 + 6] = afStack_78[(uint)bVar4 * -2];
    afStack_30[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 7] =
         afStack_78[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
    if (&fStack_94 != afStack_30 + 5) {
      fStack_94 = fStack_1c;
      fStack_90 = fStack_18;
      fStack_8c = fStack_14;
    }
    CStack_d0.x = (int)ROUND(fStack_94 * 256.0f);
    CStack_d0.y = (int)ROUND(fStack_90 * 256.0f);
    CStack_d0.z = (int)ROUND(fStack_8c * 256.0f);
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr->projected_vertex,&CStack_d0);
    iStack_8 = 0;
    if (0 < this_ptr->num_adjacent_waypoints) {
      pfStack_10 = afStack_dc;
      pCStack_c = this_ptr;
      do {
        this_ptr_00 = pCStack_c->adjacency[0].waypoint;
        if (this_ptr <= this_ptr_00) {
          g_INT_01c35e60 = 2;
          (*((this_ptr_00->base).base.vtable._ub)->getBoundingBox)
                    ((CDemonActor *)this_ptr_00,&CStack_130);
          pCVar2 = &CStack_130;
          pfVar3 = &fStack_e8;
          for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
            *pfVar3 = (pCVar2->min).x;
            pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
            pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
          }
          afStack_78[2] = fStack_e8 + *pfStack_10;
          afStack_78[3] = fStack_e4 + pfStack_10[1];
          fStack_68 = fStack_e0 + pfStack_10[2];
          fStack_b8 = fStack_e8 + *pfStack_10;
          afStack_b4[(uint)bVar4 * -2] = afStack_78[(uint)bVar4 * -2 + 3];
          afStack_b4[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
               afStack_78[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4];
          pCVar5 = &CStack_ac;
          fStack_58 = fStack_b8 * 0.5f;
          afStack_54[0] = afStack_b4[0] * 0.5f;
          afStack_54[1] = afStack_b4[1] * 0.5f;
          CStack_ac.x = fStack_b8 * 0.5f;
          *(float *)((int)&CStack_ac + (uint)bVar4 * -8 + 4) = afStack_54[(uint)bVar4 * -2];
          *(float *)((int)&CStack_ac + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
               afStack_54[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
                    ((CDemonActor *)this_ptr_00,pCVar5,&CStack_64);
          pCVar5 = &CStack_a0;
          CStack_a0.x = CStack_64.x;
          *(uint *)((int)&CStack_a0 + (uint)bVar4 * -8 + 4) =
               *(uint *)((int)&CStack_64 + (uint)bVar4 * -8 + 4);
          *(uint *)((int)&CStack_a0 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
               *(uint *)((int)&CStack_64 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                    ((CDemonActor *)this_ptr,pCVar5,&CStack_40);
          afStack_54[2] = CStack_40.x;
          afStack_54[(uint)bVar4 * -2 + 3] = *(float *)((int)&CStack_40 + (uint)bVar4 * -8 + 4);
          afStack_54[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4] =
               *(float *)((int)&CStack_40 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
          if (&fStack_c4 != afStack_54 + 2) {
            fStack_c4 = afStack_54[2];
            fStack_c0 = afStack_54[3];
            fStack_bc = fStack_44;
          }
          CStack_88.x = (int)ROUND(fStack_c4 * 256.0f);
          CStack_88.y = (int)ROUND(fStack_c0 * 256.0f);
          CStack_88.z = (int)ROUND(fStack_bc * 256.0f);
          engine_special_cpp_transformAndProjectPoint_FUN_0055d723
                    (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[1].projected_vertex,
                     &CStack_88);
          engine_3d_c_drawLine2DFromIndices_FUN_00407c40(0,1);
        }
        pCStack_c = (CWayPoint *)((pCStack_c->base).base.actor_name + 8);
        iStack_8 = iStack_8 + 1;
      } while (iStack_8 < this_ptr->num_adjacent_waypoints);
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10((CDemonActor *)this_ptr);
    return 1;
  }
  return 0;
}
