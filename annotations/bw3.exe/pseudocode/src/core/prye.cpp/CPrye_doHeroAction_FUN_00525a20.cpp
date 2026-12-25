// Name: core_prye.cpp_CPrye_doHeroAction_FUN_00525a20
// Address: 00525a20
// Address Range: [[00525a20, 00526075]]
// Convention: __cdecl
// Signature: void __cdecl core_prye_cpp_CPrye_doHeroAction_FUN_00525a20(CPrye *this_ptr)

#include "nocturne.h"

void __cdecl core_prye_cpp_CPrye_doHeroAction_FUN_00525a20(CPrye *this_ptr)

{
  CDeformableModelInstance *pCVar1;
  float fVar2;
  CDemonActor *pCVar3;
  uint uVar4;
  CLever *pCVar5;
  int iVar6;
  CDoor *pCVar7;
  int iVar8;
  uint *puVar9;
  float unaff_EDI;
  uint *puVar10;
  byte bVar11;
  float afStackY_1098 [1001];
  CVector3f *pCVar12;
  CConsole *this_ptr_00;
  char *in_stack_ffffff20;
  float fStack_c8;
  float fStack_c4;
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  float fStack_b4;
  CVector3f CStack_b0;
  CVector3f CStack_9c;
  float fStack_90;
  CVector3f CStack_8c;
  float afStack_74 [2];
  CVector3f CStack_6c;
  float afStack_60 [4];
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  CVector3f CStack_44;
  byte auStack_30 [8];
  float afStack_28 [4];
  float fStack_18;
  
  uVar4 = g_CDoorClassInfo.name_hash;
  bVar11 = 0;
  switch((this_ptr->base).hero_action) {
  case 1:
  case 2:
  case 10:
    core_hero_cpp_CHero_doHeroAction_FUN_004d4520(&this_ptr->base);
    core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
    return;
  case 3:
    pCVar3 = (this_ptr->base).hero_action_actor;
    (this_ptr->base).player_input.action_state.fire = 0;
    pCVar7 = (CDoor *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar3,uVar4);
    (this_ptr->base).door_to_open = pCVar7;
    if (pCVar7 == (CDoor *)0x0) {
      shape_edittool_cpp_CEditorTools_showError_FUN_0047cf40
                (g_CEditorToolsPtr,"CHero::doHeroAction - type=eHeroActionOpenDoor, but actor is NULL or isn't a door");
      core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
      return;
    }
    iVar6 = core_event_cpp_CRuleList_evaluateAndRun_FUN_00495db0(&pCVar7->open_rule);
    if (iVar6 == 0) {
      switch((this_ptr->base).hero_action_data) {
      case 0:
        break;
      default:
        core_hero_cpp_CHero_tryOpenDoor_FUN_004d3250(&this_ptr->base);
        core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
        return;
      case 2:
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                  (&(this_ptr->base).base.model.base,0x2a,1);
        (this_ptr->base).action_pending = 5;
        core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
        return;
      case 3:
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                  (&(this_ptr->base).base.model.base,0x2b,1);
        (this_ptr->base).action_pending = 5;
        core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
        return;
      case 4:
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                  (&(this_ptr->base).base.model.base,0x28,1);
        (this_ptr->base).action_pending = 5;
        core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
        return;
      case 5:
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                  (&(this_ptr->base).base.model.base,0x29,1);
        (this_ptr->base).action_pending = 5;
        core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
        return;
      }
    }
    (this_ptr->base).door_to_open = (CDoor *)0x0;
    core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
    return;
  case 4:
    pCVar3 = (this_ptr->base).hero_action_actor;
    (this_ptr->base).object_to_pick_up = pCVar3;
    if (pCVar3 != (CDemonActor *)0x0) {
      iVar6 = (*((pCVar3->vtable)._ub)->canPickup)(pCVar3,(CDemonActor *)this_ptr);
      pCVar3 = (this_ptr->base).object_to_pick_up;
      (*((pCVar3->vtable)._ub)->getBoundingBox)(pCVar3,(CBoundingBox3D *)&stack0xffffff20);
      puVar9 = (uint *)&stack0xffffff20;
      puVar10 = &stack0xffffff38;
      for (iVar8 = 6; iVar8 != 0; iVar8 = iVar8 + -1) {
        *puVar10 = *puVar9;
        puVar9 = puVar9 + (uint)bVar11 * -2 + 1;
        puVar10 = puVar10 + (uint)bVar11 * -2 + 1;
      }
      if (&this_ptr->carry_object_bbox != (CBoundingBox3D *)&stack0xffffff38) {
        (this_ptr->carry_object_bbox).min.x = fStack_c8;
        (this_ptr->carry_object_bbox).min.y = fStack_c4;
        (this_ptr->carry_object_bbox).min.z = fStack_c0;
      }
      pCVar12 = &(this_ptr->carry_object_bbox).max;
      if (pCVar12 != (CVector3f *)&stack0xffffff44) {
        pCVar12->x = fStack_bc;
        (this_ptr->carry_object_bbox).max.y = fStack_b8;
        (this_ptr->carry_object_bbox).max.z = fStack_b4;
      }
      afStack_28[2] = (this_ptr->carry_object_bbox).min.x + (this_ptr->carry_object_bbox).max.x;
      afStack_28[3] = (this_ptr->carry_object_bbox).min.y + (this_ptr->carry_object_bbox).max.y;
      fStack_18 = (this_ptr->carry_object_bbox).min.z + (this_ptr->carry_object_bbox).max.z;
      fStack_50 = afStack_28[2];
      afStack_60[(uint)bVar11 * -2 + 5] = afStack_28[(uint)bVar11 * -2 + 3];
      afStack_60[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 6] =
           afStack_28[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4];
      afStack_60[1] = fStack_50 * 0.5f;
      afStack_60[2] = fStack_4c * 0.5f;
      afStack_60[3] = fStack_48 * 0.5f;
      CStack_44.x = fStack_50 * 0.5f;
      *(float *)((int)&CStack_44 + (uint)bVar11 * -8 + 4) = afStack_60[(uint)bVar11 * -2 + 2];
      *(float *)((int)&CStack_44 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
           afStack_60[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 3];
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                ((this_ptr->base).object_to_pick_up,&CStack_44,&CStack_b0);
      pCVar12 = (CVector3f *)(auStack_30 + 4);
      auStack_30._4_4_ = CStack_b0.x;
      afStack_28[(uint)bVar11 * -2] = *(float *)((int)&CStack_b0 + (uint)bVar11 * -8 + 4);
      afStack_28[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
           *(float *)((int)&CStack_b0 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                ((CDemonActor *)this_ptr,pCVar12,&CStack_8c);
      CStack_6c.y = CStack_8c.x;
      afStack_60[(uint)bVar11 * -2 + -1] = *(float *)((int)&CStack_8c + (uint)bVar11 * -8 + 4);
      afStack_60[(uint)bVar11 * -2 + (uint)bVar11 * -2] =
           *(float *)((int)&CStack_8c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
      if (&this_ptr->carry_object_world_center != (CVector3f *)&CStack_6c.y) {
        (this_ptr->carry_object_world_center).x = CStack_6c.y;
        (this_ptr->carry_object_world_center).y = CStack_6c.z;
        (this_ptr->carry_object_world_center).z = afStack_60[0];
      }
      switch(iVar6) {
      case 1:
        core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                  (&(this_ptr->base).base.model.base,0x26,1);
        this_ptr_00 = (CConsole *)(this_ptr->base).object_to_pick_up;
        break;
      case 2:
      case 3:
      case 4:
        pCVar3 = (this_ptr->base).object_to_pick_up;
        if ((pCVar3 == (CDemonActor *)0x0) ||
           (iVar6 = (*((pCVar3->vtable)._ub)->canPickup)(pCVar3,(CDemonActor *)this_ptr), iVar6 != 4
           )) {
          pCVar1 = &(this_ptr->base).base.model;
          if ((this_ptr->carry_object_world_center).y <= (float)2) {
            core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&pCVar1->base,0x1e,1);
            in_stack_ffffff20 = "Picking up %s off ground\n";
            this_ptr_00 = g_CConsolePtr;
          }
          else {
            core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_0054dbd0
                      (pCVar1,g_StrangerIndices[10],&CStack_9c);
            core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_0054dbd0
                      (pCVar1,g_StrangerIndices[0],(CVector3f *)auStack_30);
            core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&pCVar1->base,0x20,1);
            in_stack_ffffff20 = "Picking up %s waist level\n";
            this_ptr_00 = g_CConsolePtr;
          }
        }
        else {
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                    ((this_ptr->base).object_to_pick_up,
                     &(this_ptr->base).base.base.location.position,&CStack_6c);
          fStack_90 = CStack_6c.x;
          *(float *)((int)&CStack_8c + (uint)bVar11 * -8) = afStack_60[(uint)bVar11 * -2 + -2];
          *(float *)((int)&CStack_8c + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 4) =
               afStack_60[(uint)bVar11 * -2 + (uint)bVar11 * -2 + -1];
          fVar2 = (this_ptr->carry_object_world_center).y;
          pCVar1 = &(this_ptr->base).base.model;
          this_ptr->pickup_facing_reversed = (uint)(0.0 < CStack_8c.y);
          if (fVar2 <= (float)2.5) {
            core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&pCVar1->base,0x22,1);
            in_stack_ffffff20 = "Picking up heavy %s crate\n";
            this_ptr_00 = g_CConsolePtr;
          }
          else {
            core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0(&pCVar1->base,0x23,1);
            core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                      ((CDemonActor *)this_ptr,
                       &(((this_ptr->base).object_to_pick_up)->location).position,
                       (CVector3f *)&stack0xfffffff4);
            afStack_74[(uint)bVar11 * -2] = *(float *)(&stack0xfffffff8 + (uint)bVar11 * -8);
            afStack_74[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
                 *(float *)(&stack0xfffffffc + (uint)bVar11 * -8 + (uint)bVar11 * -8);
            if (&this_ptr->carry_object_world_center != (CVector3f *)&stack0xffffff88) {
              (this_ptr->carry_object_world_center).x = unaff_EDI;
              (this_ptr->carry_object_world_center).y = afStack_74[0];
              (this_ptr->carry_object_world_center).z = afStack_74[1];
            }
            in_stack_ffffff20 = "Picking up heavy %s shelf\n";
            this_ptr_00 = g_CConsolePtr;
          }
        }
        break;
      default:
        (this_ptr->base).object_to_pick_up = (CDemonActor *)0x0;
        core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
        return;
      }
      engine_console_cpp_CConsole_printf_FUN_00441ff0(this_ptr_00,in_stack_ffffff20);
      if ((this_ptr->base).object_to_pick_up != (CDemonActor *)0x0) {
        (this_ptr->base).action_pending = 4;
        core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
        return;
      }
    }
    break;
  case 8:
    engine_console_cpp_CConsole_printf_FUN_00441ff0
              (g_CConsolePtr,"CPrye::doHeroAction - pull lever\n");
    uVar4 = g_CLeverClassInfo.name_hash;
    pCVar3 = (this_ptr->base).hero_action_actor;
    (this_ptr->base).player_input.action_state.fire = 0;
    pCVar5 = (CLever *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar3,uVar4);
    if (pCVar5 == (CLever *)0x0) {
      shape_edittool_cpp_CEditorTools_showError_FUN_0047cf40
                (g_CEditorToolsPtr,"CPrye::doHeroAction - type=eHeroActionPullLever, but actor is NULL or isn't a lever");
      core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
      return;
    }
    engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"  lever = %s\n",pCVar5);
    iVar6 = core_event_cpp_CRuleList_evaluateAndRun_FUN_00495db0(&pCVar5->rule);
    if (iVar6 == 0) {
      (this_ptr->base).lever_to_pull = pCVar5;
      core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                (&(this_ptr->base).base.model.base,0x2c,1);
      core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
      return;
    }
  }
  core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(&this_ptr->base);
  return;
}
