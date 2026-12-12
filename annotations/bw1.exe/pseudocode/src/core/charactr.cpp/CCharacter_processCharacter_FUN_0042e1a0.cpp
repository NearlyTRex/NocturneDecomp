// Name: core_charactr.cpp_CCharacter_processCharacter_FUN_0042e1a0
// Address: 0042e1a0
// Address Range: [[0042e1a0, 0042e40b]]
// Convention: __cdecl
// Signature: int __cdecl core_charactr_cpp_CCharacter_processCharacter_FUN_0042e1a0(CCharacter *this_ptr,float delta_time)

#include "nocturne.h"

int __cdecl core_charactr_cpp_CCharacter_processCharacter_FUN_0042e1a0(CCharacter *this_ptr,float delta_time)

{
  float fVar1;
  CPlatform *pCVar2;
  CScript *this_ptr_00;
  float fVar3;
  int iVar4;
  int iVar5;
  CCharacter *pCVar6;
  uint *puVar7;
  CBoundingBox3D *pCVar8;
  byte bVar9;
  CBoundingBox3D CStack_38;
  uint auStack_20 [4];
  
  bVar9 = 0;
  fVar3 = this_ptr->sound_cooldown - delta_time;
  this_ptr->sound_cooldown = fVar3;
  if (fVar3 < 0.0) {
    this_ptr->sound_cooldown = 0.0;
  }
  core_charactr_cpp_CCharacter_processFire_FUN_0042f8e0(this_ptr,delta_time);
  core_charactr_cpp_CCharacter_advanceGesture_FUN_00432e00(this_ptr,delta_time);
  fVar3 = this_ptr->stagger_amount - delta_time;
  this_ptr->stagger_amount = fVar3;
  if (fVar3 < 0.0) {
    this_ptr->stagger_amount = 0.0;
  }
  if ((0.0 < this_ptr->speech_timer) &&
     (fVar3 = this_ptr->speech_timer - delta_time, this_ptr->speech_timer = fVar3,
     this_ptr_00 = g_CScriptPtr, fVar3 < 0.0)) {
    this_ptr->speech_timer = 0.0;
    core_script_cpp_CScript_setSpeaker_FUN_0054aca0(this_ptr_00,&this_ptr->base);
  }
  if (this_ptr->health_bar_mode == HEALTH_BAR_ALWAYS) {
    core_game_cpp_CGame_setStatusDisplay_FUN_004d6340
              (g_CGamePtr,this_ptr->descriptive_name,this_ptr->hit_points / this_ptr->max_hit_points
               ,2.0);
  }
  if (this_ptr->render_active == 0) {
    if (this_ptr->closest_distance_threshold == 9999.0f) {
      iVar4 = 0;
      pCVar6 = this_ptr;
      do {
        if ((pCVar6->carry_hands[0].carry_actor != (CDemonActor *)0x0) &&
           (pCVar6->carry_hands[0].has_carry_offset == 0)) {
          core_charactr_cpp_CCharacter_computePickup_FUN_00432690
                    (this_ptr,iVar4,0.0,(CMatrix3x4f *)0x0);
        }
        iVar4 = iVar4 + 1;
        pCVar6 = (CCharacter *)(pCVar6->base).create_event;
      } while (iVar4 < 2);
    }
    fVar3 = (this_ptr->base).platform_position_delta.y;
    (this_ptr->base).platform_position_delta.y = 0.0;
    fVar1 = this_ptr->closest_distance_threshold;
    (this_ptr->base).location.position.y = fVar3 + (this_ptr->base).location.position.y;
    if ((fVar1 == 9999.0f) || ((this_ptr->base).standing_platform != (CPlatform *)0x0)) {
      fVar3 = (*((this_ptr->base).vtable._ub)->cylinderGroundCheck)
                        (&this_ptr->base,this_ptr->collision_cylinder_height,(CVector3f *)0x0);
      this_ptr->closest_distance_threshold = fVar3;
    }
    this_ptr->is_on_ground =
         (uint)((this_ptr->base).location.position.y <
               this_ptr->closest_distance_threshold + (float)0.01);
    (this_ptr->position_delta).z = 0.0;
    (this_ptr->position_delta).y = (this_ptr->position_delta).z;
    (this_ptr->position_delta).x = (this_ptr->position_delta).y;
    pCVar2 = (this_ptr->base).standing_platform;
    this_ptr->turn_angle_accumulator = 0.0;
    if (((pCVar2 == (CPlatform *)0x0) && (this_ptr->walk_to_target == (CDemonActor *)0x0)) &&
       (iVar4 = core_hero_cpp_isAnyHeroWithinCylinder_FUN_004ea770
                          (&(this_ptr->base).location.position,this_ptr->ai_detection_range_max,
                           this_ptr->ai_detection_range_min), iVar4 == 0)) {
      (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,(CBoundingBox3D *)auStack_20)
      ;
      puVar7 = auStack_20;
      pCVar8 = &CStack_38;
      for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
        *(uint *)pCVar8 = *puVar7;
        puVar7 = puVar7 + (uint)bVar9 * -2 + 1;
        pCVar8 = (CBoundingBox3D *)((int)pCVar8 + ((uint)bVar9 * -2 + 1) * 4);
      }
      iVar4 = core_box_cpp_CBoundingBox3D_isVisible_FUN_004207b0(&CStack_38,iVar4);
      if (iVar4 != 0) {
        sound_sndmain_cpp_killSfx_FUN_00573a80(this_ptr->sfx_handle);
        return 0;
      }
    }
    iVar4 = 1;
  }
  else {
    iVar4 = 0;
  }
  return iVar4;
}
