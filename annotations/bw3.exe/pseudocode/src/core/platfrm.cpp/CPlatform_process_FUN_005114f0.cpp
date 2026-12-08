// Name: core_platfrm.cpp_CPlatform_process_FUN_005114f0
// Address: 005114f0
// Address Range: [[005114f0, 00512014]]
// Convention: __cdecl
// Signature: void __cdecl core_platfrm_cpp_CPlatform_process_FUN_005114f0(CPlatform *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_platfrm_cpp_CPlatform_process_FUN_005114f0(CPlatform *this_ptr,float delta_time)

{
  CCharacter *this_ptr_00;
  float fVar1;
  float fVar2;
  int iVar3;
  uint uVar4;
  EDeathState EVar5;
  ECollisionType EVar6;
  float fVar7;
  int iVar8;
  UOrientationVector *euler_angles;
  char *name;
  char *pcVar9;
  CLocation *position;
  uint *puVar10;
  CMatrix3x4f *pCVar11;
  char *pcVar12;
  uint *puVar13;
  CMatrix3x4f *pCVar14;
  bool bVar15;
  byte bVar16;
  float afStackY_10dc [840];
  CCharacter *in_stack_fffffc58;
  char cVar17;
  uint in_stack_fffffc64;
  CVector3f *input_local_point;
  CMatrix3x4f CStack_29c;
  CMatrix3x4f CStack_26c;
  CMatrix3x4f CStack_23c;
  CMatrix3x4f CStack_20c;
  CMatrix3x4f CStack_1dc;
  CMatrix3x4f CStack_1ac;
  CMatrix3x4f CStack_17c;
  byte auStack_144 [36];
  CKeyFramedModelInstance *pCStack_120;
  uint auStack_10c [3];
  float fStack_100;
  float fStack_f8;
  float fStack_f4;
  uint uStack_f0;
  float afStack_ec [4];
  float afStack_dc [2];
  UOrientationVector UStack_d4;
  float afStack_c8 [3];
  CVector3f CStack_bc;
  CVector3f CStack_b0;
  float fStack_a4;
  float afStack_a0 [4];
  byte auStack_90 [8];
  float afStack_88 [4];
  CVector3f CStack_78;
  float fStack_64;
  float afStack_60 [7];
  float fStack_44;
  float afStack_40 [4];
  CVector3f CStack_30;
  int iStack_24;
  int iStack_20;
  int iStack_1c;
  int iStack_18;
  
  bVar16 = 0;
  if (1 < (int)this_ptr->one_shot) {
    return;
  }
  bVar15 = false;
  afStack_40[2] = this_ptr->param;
  CStack_30.x = 0.0;
  afStack_40[3] = 0.0;
  switch(this_ptr->state) {
  case PLATFORM_STATE_TYPE_AT_START:
    iVar3 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                      (g_CEventListPtr,this_ptr->to_end_event);
    bVar15 = iVar3 != 0;
    if (bVar15) {
      core_platfrm_cpp_CPlatform_startMovement_FUN_00512020
                (this_ptr,1.0,1.0 / this_ptr->travel_time_to_end);
    }
    this_ptr->param = 0.0;
    break;
  case PLATFORM_STATE_TYPE_AT_END:
    iVar3 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                      (g_CEventListPtr,this_ptr->to_start_event);
    bVar15 = iVar3 != 0;
    if (bVar15) {
      core_platfrm_cpp_CPlatform_startMovement_FUN_00512020
                (this_ptr,0.0,1.0 / this_ptr->travel_time_to_start);
    }
    this_ptr->param = 1.0;
    break;
  case PLATFORM_STATE_TYPE_STOPPED:
    iVar3 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                      (g_CEventListPtr,this_ptr->to_end_event);
    if (iVar3 == 0) {
      iVar3 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                        (g_CEventListPtr,this_ptr->to_start_event);
      if (iVar3 != 0) {
        core_platfrm_cpp_CPlatform_startMovement_FUN_00512020
                  (this_ptr,0.0,1.0 / this_ptr->travel_time_to_start);
      }
    }
    else {
      core_platfrm_cpp_CPlatform_startMovement_FUN_00512020
                (this_ptr,1.0,1.0 / this_ptr->travel_time_to_end);
    }
    break;
  case PLATFORM_STATE_TYPE_MOVING_TO_END:
    iVar3 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                      (g_CEventListPtr,this_ptr->stop_event);
    if (iVar3 != 0) {
      this_ptr->state = PLATFORM_STATE_TYPE_STOPPED;
      if (this_ptr->stop_sound[0] != '\0') {
        (*((this_ptr->base).vtable._ub)->playSound)(&this_ptr->base,this_ptr->stop_sound);
      }
      break;
    }
    fVar7 = delta_time * this_ptr->current_movement_rate + this_ptr->param;
    this_ptr->param = fVar7;
    if (fVar7 <= this_ptr->goal_param) {
LAB_00511982:
      afStack_40[3] = 1.4013e-45;
      break;
    }
    this_ptr->param = this_ptr->goal_param;
    if (1.0 <= this_ptr->param) {
      this_ptr->state = PLATFORM_STATE_TYPE_AT_END;
      if (this_ptr->one_shot != ONE_SHOT_NO) {
        this_ptr->one_shot = ONE_SHOT_DONE;
      }
      CStack_30.x = 1.4013e-45;
      break;
    }
    goto LAB_00511970;
  case PLATFORM_STATE_TYPE_MOVING_TO_START:
    iVar3 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                      (g_CEventListPtr,this_ptr->stop_event);
    if (iVar3 != 0) {
      this_ptr->state = PLATFORM_STATE_TYPE_STOPPED;
      if (this_ptr->stop_sound[0] != '\0') {
        (*((this_ptr->base).vtable._ub)->playSound)(&this_ptr->base,this_ptr->stop_sound);
      }
      break;
    }
    fVar7 = this_ptr->param - delta_time * this_ptr->current_movement_rate;
    this_ptr->param = fVar7;
    if (this_ptr->goal_param <= fVar7) goto LAB_00511982;
    this_ptr->param = this_ptr->goal_param;
    if (this_ptr->param <= 0.0) {
      this_ptr->state = PLATFORM_STATE_TYPE_AT_START;
      if (this_ptr->one_shot != ONE_SHOT_NO) {
        this_ptr->one_shot = ONE_SHOT_DONE;
      }
      CStack_30.x = 1.4013e-45;
      break;
    }
LAB_00511970:
    this_ptr->state = PLATFORM_STATE_TYPE_STOPPED;
  }
  if (this_ptr->render_in_background_when_not_moving_flag != 0) {
    if (bVar15) {
      pcVar12 = &stack0xfffffc64;
      pcVar9 = this_ptr->camera_while_moving;
      name = &stack0xfffffc64;
      do {
        cVar17 = *pcVar9;
        *pcVar12 = cVar17;
        if (cVar17 == '\0') break;
        cVar17 = pcVar9[1];
        pcVar9 = pcVar9 + 2;
        pcVar12[1] = cVar17;
        pcVar12 = pcVar12 + 2;
      } while (cVar17 != '\0');
      cVar17 = (char)in_stack_fffffc64;
      while (pcVar9 = name, cVar17 != '\0') {
        while (*pcVar9 != ';') {
          pcVar9 = pcVar9 + 1;
          if (*pcVar9 == '\0') goto LAB_00511630;
        }
        *pcVar9 = '\0';
        iVar3 = core_set_cpp_CDemonSet_findCameraByName_FUN_00535360(g_CDemonSetPtr,name);
        if ((iVar3 != -1) && (iVar3 != g_CDemonSetPtr->selected_camera_index)) {
          core_setdir_cpp_CDemonSet_setPendingCamera_FUN_00540ba0(g_CDemonSetPtr,iVar3,999.0);
          this_ptr->rendered_in_background = 0;
          break;
        }
        name = pcVar9 + 1;
        cVar17 = *name;
      }
LAB_00511630:
      iVar3 = core_set_cpp_CDemonSet_findCameraByName_FUN_00535360(g_CDemonSetPtr,name);
      if ((iVar3 != -1) && (iVar3 != g_CDemonSetPtr->selected_camera_index)) {
        core_setdir_cpp_CDemonSet_setPendingCamera_FUN_00540ba0(g_CDemonSetPtr,iVar3,999.0);
        this_ptr->rendered_in_background = 0;
      }
    }
    if (CStack_30.z != 0.0) {
      core_setdir_cpp_CDemonSet_clearCameraSwitchCooldown_FUN_00540bc0(g_CDemonSetPtr);
    }
  }
  if (this_ptr->param != CStack_30.x) {
    if ((CStack_30.y == 0.0) || (this_ptr->active_sound[0] == '\0')) {
      core_sound_cpp_CSound_killSound_FUN_00560b00(g_CSound_PTR_006045f8,this_ptr->sfx_handle);
    }
    else {
      iVar3 = core_sound_cpp_CSound_isSoundPlaying_FUN_00560af0
                        (g_CSound_PTR_006045f8,this_ptr->sfx_handle);
      if (iVar3 == 0) {
        uVar4 = (*((this_ptr->base).vtable._ub)->playAmbientSound)
                          (&this_ptr->base,this_ptr->active_sound);
        this_ptr->sfx_handle = uVar4;
      }
    }
    euler_angles = &(this_ptr->base).orient;
    position = &(this_ptr->base).location;
    afStack_40[3] = (this_ptr->base).location.position.y;
    core_xform_cpp_buildMatrixFromEulerAndPosition_FUN_00583800
              (&CStack_26c,&position->position,&euler_angles->vec);
    core_platfrm_cpp_CPlatform_evaluatePosition_FUN_00511340(this_ptr);
    core_xform_cpp_buildMatrixFromEulerAndPositionDirect_FUN_00583940
              (&CStack_29c,&position->position,&euler_angles->vec);
    (*((this_ptr->base).vtable._ub)->getBoundingBox)
              (&this_ptr->base,(CBoundingBox3D *)(auStack_144 + 0x20));
    puVar10 = (uint *)(auStack_144 + 0x20);
    puVar13 = auStack_10c;
    for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar13 = *puVar10;
      puVar10 = puVar10 + (uint)bVar16 * -2 + 1;
      puVar13 = puVar13 + (uint)bVar16 * -2 + 1;
    }
    iStack_20 = 0;
    for (iStack_18 = 0; iStack_18 < g_CDemonSetPtr->character_count; iStack_18 = iStack_18 + 1) {
      this_ptr_00 = *(CCharacter **)((int)g_CDemonSetPtr->characters + iStack_20);
      EVar5 = (*(((this_ptr_00->base).vtable._uc)->_uc).getDeathState)(this_ptr_00);
      if (((int)EVar5 < 1) &&
         (in_stack_fffffc58 = this_ptr_00,
         iVar3 = (*((this_ptr_00->base).vtable._ub)->shouldIgnoreForTargeting)(&this_ptr_00->base),
         iVar3 == 0)) {
        if (this_ptr->push_flag == 0) {
          if (((this_ptr->base).location.position.y < CStack_30.y) &&
             (in_stack_fffffc58 = (CCharacter *)this_ptr,
             iVar3 = core_platfrm_cpp_CPlatform_isActorOnPlatform_FUN_005127f0
                               (this_ptr,&this_ptr_00->base), iVar3 != 0)) {
            in_stack_fffffc58 = (CCharacter *)0x0;
            (*(((this_ptr_00->base).vtable._uc)->_uc).kill)(this_ptr_00,8,(CVector3f *)0x0,-1.0);
          }
        }
        else {
          in_stack_fffffc58 = (CCharacter *)this_ptr;
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                    (&this_ptr->base,&(this_ptr_00->base).location.position,
                     (CVector3f *)(auStack_90 + 4));
          CStack_bc.x = (float)auStack_90._4_4_;
          *(float *)((int)&CStack_bc + (uint)bVar16 * -8 + 4) = afStack_88[(uint)bVar16 * -2];
          *(float *)((int)&CStack_bc + ((uint)bVar16 * -2 + (uint)bVar16 * -2) * 4 + 8) =
               afStack_88[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 1];
          if ((CStack_bc.y <= fStack_f4) && (fStack_100 + (float)-20 <= CStack_bc.y))
          {
            in_stack_fffffc58 = (CCharacter *)(auStack_10c + 2);
            core_box_cpp_CBoundingBox3D_clampPoint_FUN_0041ee30
                      ((CBoundingBox3D *)in_stack_fffffc58,&CStack_bc,&CStack_b0);
            fVar1 = CStack_bc.y;
            fVar7 = CStack_bc.x;
            fStack_a4 = CStack_b0.x;
            afStack_a0[(uint)bVar16 * -2] = *(float *)((int)&CStack_b0 + (uint)bVar16 * -8 + 4);
            afStack_a0[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 1] =
                 *(float *)((int)&CStack_b0 + (uint)bVar16 * -8 + (uint)bVar16 * -8 + 8);
            afStack_ec[3] = fVar7 - fStack_a4;
            afStack_dc[0] = fVar1 - afStack_a0[0];
            afStack_dc[1] = CStack_bc.z - afStack_a0[1];
            fStack_44 = fVar7 - fStack_a4;
            afStack_40[(uint)bVar16 * -2] = afStack_dc[(uint)bVar16 * -2];
            afStack_40[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 1] =
                 afStack_dc[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 1];
            if ((ABS(fStack_44) <= (float)10) &&
               (ABS(afStack_40[1]) <= (float)10)) {
              afStack_40[0] = 0.0;
              core_setcolid_cpp_SCollisionInfo_ctor_FUN_0053ed80((SCollisionInfo *)auStack_144);
              auStack_144._0_4_ = 0;
              in_stack_fffffc58 = this_ptr_00;
              EVar6 = (*((this_ptr_00->base).vtable._ub)->getCollisionType)
                                (&this_ptr_00->base,(SCollisionInfo *)auStack_144);
              if ((((EVar6 == COLLISION_TYPE_CYLINDER) &&
                   (CStack_b0.x + (float)auStack_144._28_4_ <= afStack_ec[0])) &&
                  (fStack_f8 <= CStack_b0.x + (float)auStack_144._32_4_)) &&
                 ((fVar7 = afStack_40[1] * afStack_40[1] + afStack_40[3] * afStack_40[3],
                  fVar7 <= (float)pCStack_120 * (float)pCStack_120 &&
                  (fVar7 = SQRT(fVar7), 0.0 < fVar7)))) {
                fVar7 = ((float)pCStack_120 + (float)0.050000000000000003) / fVar7;
                afStack_40[1] = afStack_40[1] * fVar7;
                afStack_40[3] = afStack_40[3] * fVar7;
                input_local_point = (CVector3f *)auStack_90;
                afStack_40[2] = fVar7 * 0.0;
                afStack_60[0] = afStack_a0[1] + afStack_40[1];
                afStack_60[1] = afStack_a0[2] + fVar7 * 0.0;
                afStack_60[2] = afStack_a0[3] + afStack_40[3];
                auStack_90._0_4_ = afStack_60[0];
                afStack_88[(uint)bVar16 * -2 + -1] = afStack_60[(uint)bVar16 * -2 + 1];
                afStack_88[(uint)bVar16 * -2 + (uint)bVar16 * -2] =
                     afStack_60[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 2];
                core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                          (&this_ptr->base,input_local_point,&CStack_30);
                CStack_78.x = CStack_30.x;
                *(uint *)((int)&CStack_78 + (uint)bVar16 * -8 + 4) =
                     *(uint *)((int)&CStack_30 + (uint)bVar16 * -8 + 4);
                *(uint *)((int)&CStack_78 + (uint)bVar16 * -8 + (uint)bVar16 * -8 + 8) =
                     *(uint *)
                      ((int)&CStack_30 + ((uint)bVar16 * -2 + (uint)bVar16 * -2) * 4 + 8);
                CStack_78.y = (this_ptr_00->base).location.position.y;
                in_stack_fffffc58 = (CCharacter *)0x511dee;
                (*((this_ptr_00->base).vtable._ub)->setPositionAndOrientation)
                          (&this_ptr_00->base,&CStack_78,&(this_ptr_00->base).orient.vec);
              }
            }
          }
        }
      }
      iStack_20 = iStack_20 + 4;
    }
    iStack_24 = 0;
    for (iStack_1c = 0; iStack_1c < g_CDemonSetPtr->actor_count; iStack_1c = iStack_1c + 1) {
      iVar3 = *(int *)((int)g_CDemonSetPtr->actors + iStack_24);
      if (this_ptr == *(CPlatform **)(iVar3 + 0xdc)) {
        core_xform_cpp_buildMatrixFromEulerAndPositionDirect_FUN_00583940
                  (&CStack_20c,(CVector3f *)(iVar3 + 0x20),(CVector3f *)(iVar3 + 0x30));
        core_xform_cpp_multiplyMatrix3x4_FUN_005833e0(&CStack_20c,&CStack_26c,&CStack_1ac);
        pCVar11 = &CStack_1ac;
        pCVar14 = &CStack_1dc;
        for (iVar8 = 0xc; iVar8 != 0; iVar8 = iVar8 + -1) {
          pCVar14->m[0].w = pCVar11->m[0].w;
          pCVar11 = (CMatrix3x4f *)((int)pCVar11 + ((uint)bVar16 * -2 + 1) * 4);
          pCVar14 = (CMatrix3x4f *)((int)pCVar14 + ((uint)bVar16 * -2 + 1) * 4);
        }
        core_xform_cpp_multiplyMatrix3x4_FUN_005833e0(&CStack_1dc,&CStack_29c,&CStack_17c);
        pCVar11 = &CStack_17c;
        pCVar14 = &CStack_23c;
        for (iVar8 = 0xc; iVar8 != 0; iVar8 = iVar8 + -1) {
          pCVar14->m[0].w = pCVar11->m[0].w;
          pCVar11 = (CMatrix3x4f *)((int)pCVar11 + ((uint)bVar16 * -2 + 1) * 4);
          pCVar14 = (CMatrix3x4f *)((int)pCVar14 + ((uint)bVar16 * -2 + 1) * 4);
        }
        afStack_88[3] = CStack_23c.m[0].z;
        CStack_78.x = CStack_23c.m[1].z;
        CStack_78.y = CStack_23c.m[2].z;
        fStack_64 = CStack_23c.m[0].z;
        afStack_60[(uint)bVar16 * -2] = *(float *)((int)&CStack_78 + (uint)bVar16 * -8);
        afStack_60[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 1] =
             *(float *)((int)&CStack_78 + (uint)bVar16 * -8 + (uint)bVar16 * -8 + 4);
        core_xform_cpp_matrixToEulerAngles_FUN_00583b10(&CStack_23c,(CVector3f *)in_stack_fffffc58);
        fVar2 = afStack_60[1];
        fVar1 = afStack_60[0];
        fVar7 = fStack_64;
        afStack_60[2] = UStack_d4.vec.y;
        afStack_60[(uint)bVar16 * -2 + 3] = afStack_c8[(uint)bVar16 * -2 + -1];
        afStack_60[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 4] =
             afStack_c8[(uint)bVar16 * -2 + (uint)bVar16 * -2];
        afStack_dc[0] = fVar7 - ((CVector3f *)(iVar3 + 0x20))->x;
        afStack_dc[1] = fVar1 - *(float *)(iVar3 + 0x24);
        UStack_d4.vec.x = fVar2 - *(float *)(iVar3 + 0x28);
        fStack_f4 = afStack_dc[0];
        afStack_ec[(uint)bVar16 * -2 + -1] = afStack_dc[(uint)bVar16 * -2 + 1];
        afStack_ec[(uint)bVar16 * -2 + (uint)bVar16 * -2] =
             *(float *)((int)&UStack_d4 + ((uint)bVar16 * -2 + (uint)bVar16 * -2) * 4);
        if ((float *)(iVar3 + 0xe0) != &fStack_f4) {
          *(float *)(iVar3 + 0xe0) = fStack_f4;
          *(uint *)(iVar3 + 0xe4) = uStack_f0;
          *(float *)(iVar3 + 0xe8) = afStack_ec[0];
        }
        *(uint *)(iVar3 + 0xec) = 0;
        *(uint *)(iVar3 + 0xf4) = 0;
        fVar7 = core_actor_cpp_normalizeAngleToPi_FUN_0040cfa0
                          (afStack_60[3] - *(float *)(iVar3 + 0x34));
        *(float *)(iVar3 + 0xf0) = fVar7;
      }
      iStack_24 = iStack_24 + 4;
    }
    core_platfrm_cpp_CPlatform_updateAttachedActors_FUN_00512be0(this_ptr);
  }
  return;
}
