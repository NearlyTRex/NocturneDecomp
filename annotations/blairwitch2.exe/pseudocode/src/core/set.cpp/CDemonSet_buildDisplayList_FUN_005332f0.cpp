// Name: core_set.cpp_CDemonSet_buildDisplayList_FUN_005332f0
// Address: 005332f0
// Address Range: [[005332f0, 005337a9]]
// Convention: __cdecl
// Signature: void __cdecl core_set_cpp_CDemonSet_buildDisplayList_FUN_005332f0(CDemonSet *this_ptr,uint dirty_flags_mask)

#include "nocturne.h"

void __cdecl core_set_cpp_CDemonSet_buildDisplayList_FUN_005332f0(CDemonSet *this_ptr,uint dirty_flags_mask)

{
  uint *puVar1;
  CHero *this_ptr_00;
  uint uVar2;
  int *piVar3;
  SDisplayListSortEntry *pSVar4;
  int iVar5;
  CDemonSet *pCVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  CBoundingBox3D *pCVar10;
  float *pfVar11;
  byte bVar12;
  float afStackY_108c [1001];
  CVector3f *input_local_point;
  CBoundingBox3D local_d4;
  float local_bc;
  float fStack_b8;
  float fStack_b4;
  float afStack_b0 [3];
  float local_a4;
  float afStack_a0 [4];
  float fStack_90;
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  CVector3f CStack_80;
  CVector3i local_74;
  CVector3f local_68;
  float fStack_5c;
  float afStack_58 [2];
  CVector3f CStack_50;
  float fStack_44;
  float fStack_40;
  float afStack_3c [5];
  uint local_28;
  CDemonSet *local_24;
  int local_20;
  float *local_18;
  int local_14;
  
  bVar12 = 0;
  if (g_CGamePtr->profile_mode != 0) {
    local_20 = wincore_winrun_cpp_getTime_FUN_0058e9e0();
  }
  g_INT_0208f774 = 0;
  engine_drender_cpp_CDemonRenderer_getCameraOriginFixed_FUN_0046b5c0
            (g_CDemonRenderer_PTR_0060b280,&local_74);
  engine_drender_cpp_CDemonRenderer_getCameraOriginWorld_FUN_0046b5e0
            (g_CDemonRenderer_PTR_0060b280,&local_68);
  local_a4 = local_68.x;
  afStack_a0[(uint)bVar12 * -2] = *(float *)((int)&local_68 + (uint)bVar12 * -8 + 4);
  afStack_a0[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1] =
       *(float *)((int)&local_68 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8);
  local_28 = 0xc;
  if ((g_INT_01fc9608 != 0) || (g_CGamePtr->goggles_active != 0)) {
    local_28 = 0xd;
  }
  if (g_SpotLightCount != 0) {
    local_28 = local_28 | 0x22;
  }
  iVar8 = 0;
  if (0 < this_ptr->renderable_actor_count) {
    local_18 = afStack_b0;
    local_24 = this_ptr;
    do {
      this_ptr_00 = (CHero *)local_24->renderable_actors[0];
      if (this_ptr_00 != g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]) {
        if ((g_CGamePtr->goggles_active == 0) &&
           (iVar9 = core_set_cpp_CDemonSet_isCameraPanning_FUN_00534b80(this_ptr), iVar9 != 0)) {
          if ((((this_ptr_00->base).base.location.position.x ==
                (this_ptr_00->base).base.previous_transform_state.position.x) &&
              ((((this_ptr_00->base).base.location.position.y ==
                 (this_ptr_00->base).base.previous_transform_state.position.y &&
                ((this_ptr_00->base).base.location.position.z ==
                 (this_ptr_00->base).base.previous_transform_state.position.z)) &&
               ((this_ptr_00->base).base.orient.vec.x ==
                (this_ptr_00->base).base.previous_transform_state.orientation.vec.x)))) &&
             (((this_ptr_00->base).base.orient.vec.y ==
               *(float *)((int)&(this_ptr_00->base).base.previous_transform_state.orientation + 4)
              && ((this_ptr_00->base).base.orient.vec.z ==
                  *(float *)((int)&(this_ptr_00->base).base.previous_transform_state.orientation + 8
                            ))))) {
            uVar2 = (this_ptr_00->base).base.render_needs_update;
            goto LAB_005334fa;
          }
          (this_ptr_00->base).base.render_needs_update = 1;
        }
        else {
          if ((((this_ptr_00->base).base.location.position.x ==
                (this_ptr_00->base).base.previous_transform_state.position.x) &&
              ((this_ptr_00->base).base.location.position.y ==
               (this_ptr_00->base).base.previous_transform_state.position.y)) &&
             (((this_ptr_00->base).base.location.position.z ==
               (this_ptr_00->base).base.previous_transform_state.position.z &&
              ((((this_ptr_00->base).base.orient.vec.x ==
                 (this_ptr_00->base).base.previous_transform_state.orientation.vec.x &&
                ((this_ptr_00->base).base.orient.vec.y ==
                 *(float *)((int)&(this_ptr_00->base).base.previous_transform_state.orientation + 4)
                )) && ((this_ptr_00->base).base.orient.vec.z ==
                       *(float *)((int)&(this_ptr_00->base).base.previous_transform_state.
                                        orientation + 8))))))) {
            if (((this_ptr_00->base).base.previous_transform_state.dirty_flags & local_28) == 0)
            goto LAB_005333c8;
          }
          else {
            piVar3 = &(this_ptr_00->base).base.previous_transform_state.dirty_flags;
            *piVar3 = *piVar3 | dirty_flags_mask;
          }
          uVar2 = (this_ptr_00->base).base.previous_transform_state.dirty_flags & local_28;
LAB_005334fa:
          if (uVar2 == 0) goto LAB_005333c8;
        }
        (*((this_ptr_00->base).base.vtable._ub)->getBoundingBox)
                  ((CDemonActor *)this_ptr_00,&local_d4);
        pCVar10 = &local_d4;
        pfVar11 = &local_bc;
        for (iVar9 = 6; iVar9 != 0; iVar9 = iVar9 + -1) {
          *pfVar11 = *(float *)pCVar10;
          pCVar10 = (CBoundingBox3D *)((int)pCVar10 + ((uint)bVar12 * -2 + 1) * 4);
          pfVar11 = pfVar11 + (uint)bVar12 * -2 + 1;
        }
        fStack_8c = local_bc + *local_18;
        fStack_88 = fStack_b8 + local_18[1];
        fStack_84 = fStack_b4 + local_18[2];
        fStack_44 = local_bc + *local_18;
        afStack_3c[(uint)bVar12 * -2 + -1] = afStack_a0[(uint)bVar12 * -2 + 6];
        afStack_3c[(uint)bVar12 * -2 + (uint)bVar12 * -2] =
             afStack_a0[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 7];
        input_local_point = &CStack_50;
        fStack_5c = fStack_44 * 0.5f;
        afStack_58[0] = fStack_40 * 0.5f;
        afStack_58[1] = afStack_3c[0] * 0.5f;
        CStack_50.x = fStack_44 * 0.5f;
        *(float *)((int)&CStack_50 + (uint)bVar12 * -8 + 4) = afStack_58[(uint)bVar12 * -2];
        *(float *)((int)&CStack_50 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8) =
             afStack_58[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 1];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
                  ((CDemonActor *)this_ptr_00,input_local_point,&CStack_80);
        afStack_a0[2] = CStack_80.x;
        afStack_a0[(uint)bVar12 * -2 + 3] = *(float *)((int)&CStack_80 + (uint)bVar12 * -8 + 4);
        afStack_a0[(uint)bVar12 * -2 + (uint)bVar12 * -2 + 4] =
             *(float *)((int)&CStack_80 + (uint)bVar12 * -8 + (uint)bVar12 * -8 + 8);
        g_SetDisplayListSortBuffer[g_INT_0208f774].actor = (CDemonActor *)this_ptr_00;
        pSVar4 = g_SetDisplayListSortBuffer + g_INT_0208f774;
        g_INT_0208f774 = g_INT_0208f774 + 1;
        pSVar4->distance_sq =
             (afStack_a0[1] - fStack_90) * (afStack_a0[1] - fStack_90) +
             (afStack_a0[0] - afStack_a0[3]) * (afStack_a0[0] - afStack_a0[3]) +
             (local_a4 - afStack_a0[2]) * (local_a4 - afStack_a0[2]);
      }
LAB_005333c8:
      iVar8 = iVar8 + 1;
      local_24 = (CDemonSet *)local_24->cameras;
    } while (iVar8 < this_ptr->renderable_actor_count);
  }
  _qsort
            (g_SetDisplayListSortBuffer,g_INT_0208f774,8,
             core_set_cpp_qsortByDisplayListEntry_FUN_005332c0);
  iVar8 = g_INT_0208f774;
  if (g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4] == (CHero *)0x0) {
    iVar9 = 0;
    if (0 < g_INT_0208f774) {
      iVar7 = 0;
      pCVar6 = this_ptr;
      do {
        iVar5 = g_INT_0208f774;
        puVar1 = (uint *)((int)&g_SetDisplayListSortBuffer[0].actor + iVar7);
        iVar7 = iVar7 + 8;
        iVar9 = iVar9 + 1;
        pCVar6->sorted_render_actors[0] = (CDemonActor *)*puVar1;
        iVar8 = g_INT_0208f774;
        pCVar6 = (CDemonSet *)pCVar6->cameras;
      } while (iVar9 < iVar5);
    }
  }
  else {
    iVar9 = 0;
    this_ptr->sorted_render_actors[0] = (CDemonActor *)g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4];
    if (0 < iVar8) {
      iVar8 = 0;
      pCVar6 = this_ptr;
      do {
        iVar7 = g_INT_0208f774;
        puVar1 = (uint *)((int)&g_SetDisplayListSortBuffer[0].actor + iVar8);
        iVar8 = iVar8 + 8;
        iVar9 = iVar9 + 1;
        pCVar6->sorted_render_actors[1] = (CDemonActor *)*puVar1;
        pCVar6 = (CDemonSet *)pCVar6->cameras;
      } while (iVar9 < iVar7);
    }
    iVar8 = g_INT_0208f774 + 1;
  }
  this_ptr->sorted_render_actor_count = iVar8;
  if (g_CGamePtr->profile_mode != 0) {
    local_14 = wincore_winrun_cpp_getTime_FUN_0058e9e0();
    local_14 = local_14 - local_20;
    engine_console_cpp_CConsole_printf_FUN_00436710
              (g_CConsolePtr,"buildDispList %d items : %3.2f ms\n",g_INT_0208f774,
               ((double)local_14 * 0.055555555555555601 * 1.52587890625e-05 * 1000) /
               (double)g_CGamePtr->delta_time_float);
    return;
  }
  return;
}
