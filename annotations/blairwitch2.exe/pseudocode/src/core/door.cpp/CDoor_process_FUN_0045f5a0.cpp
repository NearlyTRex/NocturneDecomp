// Name: core_door.cpp_CDoor_process_FUN_0045f5a0
// Address: 0045f5a0
// Address Range: [[0045f5a0, 0045fd09]]
// Convention: __cdecl
// Signature: void __cdecl core_door_cpp_CDoor_process_FUN_0045f5a0(CDoor *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_door_cpp_CDoor_process_FUN_0045f5a0(CDoor *this_ptr,float delta_time)

{
  CMatrix3x3f *this_ptr_00;
  int iVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_108c [991];
  char *commands;
  CVector3f *input;
  SCollisionInfo SStack_108;
  CBoundingBox3D CStack_e0;
  float fStack_c8;
  float fStack_c4;
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  float fStack_a8;
  float fStack_a4;
  float afStack_a0 [2];
  CVector3f CStack_98;
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  float fStack_80;
  float afStack_7c [2];
  CVector3f aCStack_74 [2];
  int iStack_5c;
  float fStack_58;
  CMatrix3x3f *pCStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  int iStack_24;
  int iStack_20;
  CLocation *pCStack_1c;
  float fStack_18;
  float fStack_14;
  
  bVar5 = 0;
  fStack_8c = (this_ptr->base).location.position.x;
  fStack_88 = (this_ptr->base).location.position.y;
  fStack_84 = (this_ptr->base).location.position.z;
  fStack_58 = this_ptr->param;
  if (1 < (int)this_ptr->one_shot) {
    return;
  }
  switch(this_ptr->door_state) {
  case DOOR_STATE_CLOSED:
    iVar2 = core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                      (g_CEventListPtr,this_ptr->open_condition);
    if (iVar2 != 0) {
      this_ptr->door_state = DOOR_STATE_OPENING;
      if (this_ptr->open_sound[0] != '\0') {
        (*((this_ptr->base).vtable._ub)->playSound)(&this_ptr->base,this_ptr->open_sound);
      }
      core_setcolid_cpp_CDemonSet_transferVoxelShadow_FUN_005380c0(g_CDemonSetPtr,&this_ptr->base);
    }
    this_ptr->param = 0.0;
    break;
  case DOOR_STATE_OPENING:
    this_ptr->param = (delta_time * this_ptr->max_param) / this_ptr->open_speed + fStack_58;
    if (this_ptr->max_param <= 0.0) {
      if (this_ptr->param < this_ptr->max_param) {
        this_ptr->door_state = DOOR_STATE_OPEN;
        this_ptr->param = this_ptr->max_param;
        if (this_ptr->one_shot != ONE_SHOT_NO) {
          this_ptr->one_shot = ONE_SHOT_DONE;
        }
      }
    }
    else if (this_ptr->max_param < this_ptr->param) {
      this_ptr->door_state = DOOR_STATE_OPEN;
      this_ptr->param = this_ptr->max_param;
      if (this_ptr->one_shot != ONE_SHOT_NO) {
        this_ptr->one_shot = ONE_SHOT_DONE;
      }
    }
    break;
  case DOOR_STATE_OPEN:
    iVar2 = core_event_cpp_CEventList_evaluateCondition_FUN_0048e340
                      (g_CEventListPtr,this_ptr->close_condition);
    if ((iVar2 != 0) &&
       (this_ptr->door_state = DOOR_STATE_CLOSING, this_ptr->close_sound[0] != '\0')) {
      (*((this_ptr->base).vtable._ub)->playSound)(&this_ptr->base,this_ptr->close_sound);
    }
    this_ptr->param = this_ptr->max_param;
    break;
  case DOOR_STATE_CLOSING:
    this_ptr->param = fStack_58 - (delta_time * this_ptr->max_param) / this_ptr->close_speed;
    if (this_ptr->max_param <= 0.0) {
      if (0.0 < this_ptr->param) {
        this_ptr->door_state = DOOR_STATE_CLOSED;
        this_ptr->param = 0.0;
        if (this_ptr->one_shot != ONE_SHOT_NO) {
          this_ptr->one_shot = ONE_SHOT_DONE;
        }
        core_setcolid_cpp_CDemonSet_castVoxelShadow_FUN_00538020(g_CDemonSetPtr,&this_ptr->base);
      }
    }
    else if (this_ptr->param < 0.0) {
      this_ptr->door_state = DOOR_STATE_CLOSED;
      this_ptr->param = 0.0;
      if (this_ptr->one_shot != ONE_SHOT_NO) {
        this_ptr->one_shot = ONE_SHOT_DONE;
      }
      core_setcolid_cpp_CDemonSet_castVoxelShadow_FUN_00538020(g_CDemonSetPtr,&this_ptr->base);
    }
  }
  if (this_ptr->door_state == DOOR_STATE_CLOSED) {
    if (this_ptr->on_close_trigger_event[0] == '\0') goto LAB_0045f677;
    commands = this_ptr->on_close_trigger_event;
  }
  else {
    if ((this_ptr->door_state != DOOR_STATE_OPEN) || (this_ptr->on_open_trigger_event[0] == '\0'))
    goto LAB_0045f677;
    commands = this_ptr->on_open_trigger_event;
  }
  core_event_cpp_CEventList_executeCommands_FUN_004894f0(g_CEventListPtr,commands);
LAB_0045f677:
  core_door_cpp_CDoor_reposition_FUN_0045f030(this_ptr);
  if ((this_ptr->param != fStack_58) && (this_ptr->door_type != DOOR_TYPE_TILT)) {
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_e0);
    pCStack_1c = &(this_ptr->base).location;
    pCVar3 = &CStack_e0;
    pfVar4 = &fStack_c8;
    for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
      *pfVar4 = (pCVar3->min).x;
      pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
      pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
    }
    pCStack_54 = &(this_ptr->base).orient_matrix;
    iStack_5c = 0;
    iStack_24 = 0;
    iStack_20 = 0;
    while( true ) {
      if (g_CDemonSetPtr->character_count <= iStack_24) break;
      iVar2 = *(int *)((int)g_CDemonSetPtr->characters + iStack_20);
      core_setcolid_cpp_SCollisionInfo_ctor_FUN_00537fa0(&SStack_108);
      iVar1 = (**(code **)(*(int *)(iVar2 + 0x2b0) + 0x44))(iVar2,&SStack_108);
      this_ptr_00 = pCStack_54;
      if (((iVar1 == 2) &&
          (SStack_108.cylinder_bottom_y + *(float *)(iVar2 + 0x24) <=
           (this_ptr->base).location.position.y + fStack_b8)) &&
         ((this_ptr->base).location.position.y + fStack_c4 <=
          SStack_108.cylinder_top_y + *(float *)(iVar2 + 0x24))) {
        fStack_a4 = *(float *)(iVar2 + 0x20) - (pCStack_1c->position).x;
        afStack_a0[0] = *(float *)(iVar2 + 0x24) - (pCStack_1c->position).y;
        input = aCStack_74;
        afStack_a0[1] = *(float *)(iVar2 + 0x28) - (pCStack_1c->position).z;
        aCStack_74[0].x = fStack_a4;
        *(float *)((int)aCStack_74 + (uint)bVar5 * -8 + 4) = afStack_a0[(uint)bVar5 * -2];
        *(float *)((int)aCStack_74 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
             afStack_a0[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
        core_dirmat_cpp_CMatrix3x3f_transformVectorTranspose_FUN_004495a0
                  (this_ptr_00,input,&CStack_98);
        fStack_80 = CStack_98.x;
        afStack_7c[(uint)bVar5 * -2] = *(float *)((int)&CStack_98 + (uint)bVar5 * -8 + 4);
        afStack_7c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
             *(float *)((int)&CStack_98 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
        if (&fStack_b0 != &fStack_80) {
          fStack_b0 = fStack_80;
          fStack_ac = afStack_7c[0];
          fStack_a8 = afStack_7c[1];
        }
        fStack_48 = fStack_b0 + SStack_108.cylinder_radius;
        if (((fStack_c8 <= fStack_48) &&
            (fStack_50 = fStack_b0 - SStack_108.cylinder_radius, fStack_50 <= fStack_bc)) &&
           ((fStack_14 = fStack_a8 + SStack_108.cylinder_radius, fStack_c0 <= fStack_14 &&
            (fStack_4c = fStack_a8 - SStack_108.cylinder_radius, fStack_4c <= fStack_b4)))) {
          if (((fStack_c8 <= fStack_50) && (fStack_48 <= fStack_bc)) &&
             ((fStack_c0 <= fStack_4c && (fStack_14 <= fStack_b4)))) goto LAB_0045fae0;
          fStack_18 = SStack_108.cylinder_radius * SStack_108.cylinder_radius;
          fStack_30 = SQRT(fStack_18 - (fStack_bc - fStack_b0) * (fStack_bc - fStack_b0));
          fStack_40 = fStack_a8 + fStack_30;
          fStack_30 = fStack_a8 - fStack_30;
          if (((fStack_c0 <= fStack_40) && (fStack_40 <= fStack_b4)) ||
             ((fStack_c0 <= fStack_30 && (fStack_30 <= fStack_b4)))) goto LAB_0045fae0;
          fStack_3c = SQRT(fStack_18 - (fStack_c8 - fStack_b0) * (fStack_c8 - fStack_b0));
          fStack_28 = fStack_a8 + fStack_3c;
          fStack_3c = fStack_a8 - fStack_3c;
          if (((fStack_c0 <= fStack_28) && (fStack_28 <= fStack_b4)) ||
             ((fStack_c0 <= fStack_3c && (fStack_3c <= fStack_b4)))) goto LAB_0045fae0;
          fStack_38 = SQRT(fStack_18 - (fStack_b4 - fStack_a8) * (fStack_b4 - fStack_a8));
          fStack_34 = fStack_b0 + fStack_38;
          fStack_38 = fStack_b0 - fStack_38;
          if (((fStack_c8 <= fStack_34) && (fStack_34 <= fStack_bc)) ||
             ((fStack_c8 <= fStack_38 && (fStack_38 <= fStack_bc)))) goto LAB_0045fae0;
          fStack_44 = SQRT(fStack_18 - (fStack_c0 - fStack_a8) * (fStack_c0 - fStack_a8));
          fStack_2c = fStack_b0 + fStack_44;
          fStack_44 = fStack_b0 - fStack_44;
          if (((fStack_c8 <= fStack_2c) && (fStack_2c <= fStack_bc)) ||
             ((fStack_c8 <= fStack_44 && (fStack_44 <= fStack_bc)))) goto LAB_0045fae0;
        }
      }
      iStack_24 = iStack_24 + 1;
      iStack_20 = iStack_20 + 4;
    }
    if (iStack_5c != 0) {
LAB_0045fae0:
      (this_ptr->base).location.position.x = fStack_8c;
      (this_ptr->base).location.position.y = fStack_88;
      (this_ptr->base).location.position.z = fStack_84;
      this_ptr->param = fStack_58;
      core_door_cpp_CDoor_reposition_FUN_0045f030(this_ptr);
      return;
    }
  }
  return;
}
