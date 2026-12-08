// Name: core_flame.cpp_CFlame_renderBackground_FUN_004b8ac0
// Address: 004b8ac0
// Address Range: [[004b8ac0, 004b8c81]]
// Convention: __cdecl
// Signature: void __cdecl core_flame_cpp_CFlame_renderBackground_FUN_004b8ac0(CFlame *this_ptr,int layer_flag)

#include "nocturne.h"

void __cdecl core_flame_cpp_CFlame_renderBackground_FUN_004b8ac0(CFlame *this_ptr,int layer_flag)

{
  float fVar1;
  float fVar2;
  float fVar3;
  CDemonRenderer *this_ptr_00;
  int iVar4;
  CDemonActor *pCVar5;
  CBoundingBox3D *pCVar6;
  CBoundingBox3D *pCVar7;
  byte bVar8;
  float afStackY_1020 [1004];
  int skip_shadow_test;
  CBoundingBox3D CStack_68;
  CBoundingBox3D CStack_50;
  float fStack_38;
  float afStack_34 [4];
  float fStack_24;
  int iStack_20;
  CLocation *pCStack_1c;
  int iStack_18;
  
  this_ptr_00 = g_CDemonRenderer_PTR_00612560;
  bVar8 = 0;
  this_ptr->render_corona = 0;
  this_ptr->do_visibility_check = 0;
  iVar4 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00483e60(this_ptr_00);
  if ((iVar4 == 0) && (layer_flag != 0)) {
    core_actor_cpp_CDemonActor_setupRenderState_FUN_004087b0(&this_ptr->base);
    skip_shadow_test = 0;
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_50);
    pCVar6 = &CStack_50;
    pCVar7 = &CStack_68;
    for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
      (pCVar7->min).x = (pCVar6->min).x;
      pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
      pCVar7 = (CBoundingBox3D *)((int)pCVar7 + ((uint)bVar8 * -2 + 1) * 4);
    }
    iVar4 = core_box_cpp_CBoundingBox3D_isVisible_FUN_004207b0(&CStack_68,skip_shadow_test);
    this_ptr->is_visible = iVar4;
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_004087f0(&this_ptr->base);
    if ((((this_ptr->is_visible != 0) &&
         (fVar1 = (this_ptr->flame_size).y, fVar2 = (this_ptr->flame_size).x,
         fVar3 = (this_ptr->flame_size).z, 1.0 < SQRT(fVar3 * fVar3 + fVar2 * fVar2 + fVar1 * fVar1)
         )) && (0.0 < this_ptr->globe_scalar)) && (this_ptr->which_flame == FLAME_TYPE_TORCH)) {
      pCStack_1c = &(this_ptr->base).location;
      iVar4 = 0;
      iStack_20 = 0;
      for (iStack_18 = 0; iStack_18 < g_CDemonSetPtr->actor_count; iStack_18 = iStack_18 + 1) {
        pCVar5 = core_actor_cpp_castToClassHash_FUN_0040c600
                           (*(CDemonActor **)((int)g_CDemonSetPtr->actors + iVar4),
                            g_CFlameClassInfo.name_hash);
        if (pCVar5 != (CDemonActor *)0x0) {
          afStack_34[2] = (pCStack_1c->position).x - (pCVar5->location).position.x;
          afStack_34[3] = (pCStack_1c->position).y - (pCVar5->location).position.y;
          fStack_24 = (pCStack_1c->position).z - (pCVar5->location).position.z;
          fStack_38 = afStack_34[2];
          afStack_34[(uint)bVar8 * -2] = afStack_34[(uint)bVar8 * -2 + 3];
          afStack_34[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 1] =
               afStack_34[(uint)bVar8 * -2 + (uint)bVar8 * -2 + 4];
          if ((SQRT(afStack_34[1] * afStack_34[1] +
                    fStack_38 * fStack_38 + afStack_34[0] * afStack_34[0]) <
               (float)5) && (pCVar5[1].render_needs_update == 1)) {
            return;
          }
        }
        iVar4 = iVar4 + 4;
      }
      if (iStack_20 == 0) {
        this_ptr->render_corona = 1;
        return;
      }
    }
  }
  return;
}
