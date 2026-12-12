// Name: core_stranger.cpp_CStranger_updateProceduralAnimation_FUN_00588ad0
// Address: 00588ad0
// Address Range: [[00588ad0, 00589f0b]]
// Convention: __cdecl
// Signature: void __cdecl core_stranger_cpp_CStranger_updateProceduralAnimation_FUN_00588ad0(CStranger *this_ptr)

#include "nocturne.h"

void __cdecl core_stranger_cpp_CStranger_updateProceduralAnimation_FUN_00588ad0(CStranger *this_ptr)

{
  CDeformableModelInstance *pCVar1;
  CLever *this_ptr_00;
  CDemonActor *pCVar2;
  CVector3f *pCVar3;
  SMotion *pSVar4;
  CSkeleton *this_ptr_01;
  float *pfVar5;
  uint *puVar6;
  CBoundingBox3D *pCVar7;
  uint *puVar8;
  byte bVar9;
  float10 fVar10;
  double dVar11;
  CDeformableModelInstance *this_ptr_02;
  CQuaternion4f *pCVar12;
  float fVar13;
  char *motion_name;
  CDeformableModel_MotionBlendWeightFunc *blend_callback;
  code *blend_callback_00;
  int iVar14;
  CQuaternion4f *local_2050;
  CQuaternion4f *local_2040;
  float local_2038;
  float local_2034;
  float fStack_2030;
  float local_202c;
  CQuaternion4f *local_2028;
  CQuaternion4f *local_2020;
  float local_2010;
  SPose local_200c;
  CMatrix3x3f local_570;
  float fStack_548;
  float fStack_544;
  float fStack_540;
  float fStack_53c;
  float fStack_538;
  float fStack_534;
  CBoundingBox3D local_530;
  byte local_518 [16];
  float local_508 [4];
  byte local_4f8 [16];
  float local_4e8 [3];
  CQuaternion4f CStack_4dc;
  CQuaternion4f CStack_4cc;
  CQuaternion4f CStack_4bc;
  byte local_4a8 [16];
  float local_498 [3];
  CQuaternion4f CStack_48c;
  CQuaternion4f local_478;
  CQuaternion4f local_468;
  byte auStack_458 [16];
  float local_448 [3];
  CQuaternion4f CStack_43c;
  CQuaternion4f CStack_42c;
  CQuaternion4f CStack_41c;
  byte local_408 [16];
  float local_3f8 [3];
  CQuaternion4f CStack_3ec;
  CQuaternion4f CStack_3dc;
  CQuaternion4f local_3c8;
  byte local_3b8 [16];
  float local_3a8 [3];
  CQuaternion4f CStack_39c;
  CQuaternion4f CStack_38c;
  CQuaternion4f local_378;
  byte auStack_368 [16];
  uint local_358 [4];
  byte local_348 [16];
  float local_338 [3];
  CQuaternion4f CStack_32c;
  CQuaternion4f local_318;
  CQuaternion4f local_308;
  CQuaternion4f local_2f8;
  CQuaternion4f CStack_2e8;
  CQuaternion4f local_2d8;
  CQuaternion4f CStack_2c8;
  float fStack_2b8;
  float fStack_2b4;
  float fStack_2b0;
  float local_2ac;
  float local_2a8;
  float local_2a4;
  CVector3f CStack_2a0;
  CVector3f local_294;
  float fStack_288;
  float afStack_284 [2];
  CVector3f CStack_27c;
  CVector3f local_270;
  CVector3f local_264;
  float fStack_258;
  float afStack_254 [2];
  CVector3f local_24c;
  float local_240;
  float local_23c [4];
  float local_22c;
  float local_228;
  float local_224;
  float local_21c;
  float local_218;
  float local_214;
  float fStack_210;
  float fStack_20c;
  float fStack_208;
  CVector3f local_204;
  CVector3f CStack_1f8;
  CVector3f local_1ec;
  float local_1e0;
  float local_1dc [4];
  float fStack_1cc;
  float fStack_1c8;
  float fStack_1c4;
  float fStack_1c0;
  CVector3f local_1bc;
  float local_1b0;
  float local_1ac [2];
  CVector3f local_1a4;
  float fStack_198;
  float afStack_194 [4];
  float local_184;
  CVector3f CStack_180;
  CVector3f CStack_174;
  CVector3f local_168;
  float local_15c;
  float local_158 [4];
  float local_148;
  CVector3f local_144;
  float local_138;
  float local_134 [2];
  CVector3f local_12c;
  float local_120;
  float afStack_11c [5];
  CVector3f local_108;
  float fStack_fc;
  float afStack_f8 [5];
  CVector3f local_e4;
  float local_d8;
  float local_d4 [4];
  float local_c4;
  float local_c0;
  float local_bc;
  float local_b8;
  float local_b4;
  float local_b0;
  float local_ac;
  byte local_a8 [12];
  uint local_9c;
  uint local_98;
  CVector3f local_90;
  float local_84;
  float local_80 [4];
  float local_70;
  CVector3f local_6c;
  CVector3f local_60;
  CVector3f local_54;
  float fStack_44;
  float local_3c;
  float local_38;
  float local_34;
  float local_30;
  float local_28;
  float local_24;
  CVector3f *local_20;
  CDeformableModelInstance *local_1c;
  CQuaternion4f *local_18;
  
  bVar9 = 0;
  local_18 = (CQuaternion4f *)
             core_motion_cpp_CMotionController_getStateBlendWeight_FUN_00524a40
                       (&(this_ptr->base).base.model.base,0);
  local_2020 = local_18;
  if ((int)this_ptr->turn_blend_weight < 0x3e19999a) {
    local_2020 = (CQuaternion4f *)
                 ((this_ptr->turn_blend_weight / 0.15f) * (float)local_18);
  }
  if (0.85 < this_ptr->turn_blend_weight) {
    local_2020 = (CQuaternion4f *)(((1.0 - this_ptr->turn_blend_weight) / 0.15) * (float)local_2020)
    ;
  }
  pCVar1 = &(this_ptr->base).base.model;
  core_skeleton_cpp_CDeformableModelInstance_updateAnimation_FUN_005675a0(pCVar1);
  if ((0.0 < (float)local_2020) && (-1 < this_ptr->turn_motion_index)) {
    core_stranger_cpp_CStranger_extractTurnPose_FUN_00589f10(this_ptr,&local_200c);
    local_200c.pose_data.root_position.x = 0.0;
    local_200c.pose_data.root_position.z = 0.0;
    core_skeleton_cpp_CDeformableModelInstance_blendWithPoseData_FUN_00568830
              (pCVar1,&local_200c.pose_data,(float)local_2020,-1,
               core_skeleton_cpp_blendWeightCallback_FUN_00567360);
  }
  core_stranger_cpp_CStranger_makeDrawDecision_FUN_0058a360(this_ptr);
  local_1c = &(this_ptr->base).base.model;
  pSVar4 = core_motion_cpp_CMotionController_getCurrentMotion_FUN_00524770(&local_1c->base);
  pCVar1 = local_1c;
  iVar14 = pSVar4->state_index;
  if (iVar14 == 0x20) {
    pfVar5 = (float *)((int)this_ptr + (uint)bVar9 * -8 + 0x20070);
    local_84 = (this_ptr->carry_object_world_center).x;
    local_80[(uint)bVar9 * -2] = *pfVar5;
    local_80[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] = pfVar5[(uint)bVar9 * -2 + 1];
    core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
              (pCVar1,g_INT_ARRAY_02c83600[4],&local_270);
    fVar13 = local_84;
    local_2ac = local_270.x;
    *(uint *)((int)&CStack_2c8 + ((uint)bVar9 * -2 + 7) * 4 + 4) =
         *(uint *)((int)&local_270 + (uint)bVar9 * -8 + 4);
    *(uint *)((int)&CStack_2c8 + ((uint)bVar9 * -2 + (uint)bVar9 * -2 + 8) * 4 + 4) =
         *(uint *)((int)&local_270 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    local_23c[2] = fVar13 - local_2ac;
    local_23c[3] = local_80[0] - local_2a8;
    local_22c = local_80[1] - local_2a4;
    local_6c.x = fVar13 - local_2ac;
    *(float *)((int)&local_6c + (uint)bVar9 * -8 + 4) = local_23c[(uint)bVar9 * -2 + 3];
    *(float *)((int)&local_6c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
         local_23c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 4];
    core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520(&local_6c,&local_1bc);
    pCVar1 = local_1c;
    local_1b0 = local_1bc.x;
    local_1ac[(uint)bVar9 * -2] = *(float *)((int)&local_1bc + (uint)bVar9 * -8 + 4);
    local_1ac[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
         *(float *)((int)&local_1bc + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    local_2034 = (pCVar1->base).current_frame_number;
    if ((float)13 <= local_2034) {
      local_2034 = 1.0 - (local_2034 + (float)-13) * (float)0.0769230769230769;
      if (local_2034 < 0.0) {
        local_2034 = 0.0;
      }
    }
    else {
      local_2034 = local_2034 * (float)0.0769230769230769;
    }
    core_xform_cpp_quaternionFromAngleX_FUN_005b7af0(local_1b0,&local_478);
    local_308.w = local_478.w;
    puVar8 = (uint *)((int)&local_308 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    puVar6 = (uint *)((int)&local_478 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    *(uint *)((int)&local_308 + (uint)bVar9 * -8 + 4) =
         *(uint *)((int)&local_478 + (uint)bVar9 * -8 + 4);
    *puVar8 = *puVar6;
    puVar8[(uint)bVar9 * -2 + 1] = puVar6[(uint)bVar9 * -2 + 1];
    local_18 = (CQuaternion4f *)&(this_ptr->base).base.model;
    this_ptr_02 = (CDeformableModelInstance *)0x588d2b;
    core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
              ((CDeformableModelInstance *)local_18,&local_308,local_2034,g_INT_ARRAY_02c83600[0x11]
               ,core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(local_1ac[0],&local_318);
    pCVar12 = local_18;
    local_2028 = (CQuaternion4f *)(local_358 + 4);
    local_348._0_4_ = local_318.w;
    pfVar5 = (float *)((int)&local_318 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    *(uint *)(local_348 + (uint)bVar9 * -8 + 4) =
         *(uint *)((int)&local_318 + (uint)bVar9 * -8 + 4);
    local_338[(uint)bVar9 * -2 + (uint)bVar9 * -2 + -2] = *pfVar5;
    (local_338 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + -2)[(uint)bVar9 * -2 + 1] =
         pfVar5[(uint)bVar9 * -2 + 1];
    blend_callback = (CDeformableModel_MotionBlendWeightFunc *)g_INT_ARRAY_02c83600[4];
  }
  else if (iVar14 == 0x1e) {
    pfVar5 = (float *)((int)this_ptr + (uint)bVar9 * -8 + 0x20070);
    local_d4[2] = (this_ptr->carry_object_world_center).x;
    local_d4[(uint)bVar9 * -2 + 3] = *pfVar5;
    local_d4[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 4] = pfVar5[(uint)bVar9 * -2 + 1];
    core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
              (local_1c,g_INT_ARRAY_02c83600[4],&local_1ec);
    fVar13 = local_d4[2];
    local_1e0 = local_1ec.x;
    local_1dc[(uint)bVar9 * -2] = *(float *)((int)&local_1ec + (uint)bVar9 * -8 + 4);
    local_1dc[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
         *(float *)((int)&local_1ec + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    local_15c = fVar13 - local_1e0;
    local_158[0] = local_d4[3] - local_1dc[0];
    local_158[1] = local_c4 - local_1dc[1];
    local_a8._0_4_ = fVar13 - local_1e0;
    *(float *)(local_a8 + (uint)bVar9 * -8 + 4) = local_158[(uint)bVar9 * -2];
    *(float *)(local_a8 + ((uint)bVar9 * -2 + (uint)bVar9 * -2) * 4 + 8) =
         local_158[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
    core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520
              ((CVector3f *)local_a8,&local_12c);
    pCVar1 = local_1c;
    local_d8 = local_12c.x;
    local_d4[(uint)bVar9 * -2] = *(float *)((int)&local_12c + (uint)bVar9 * -8 + 4);
    local_d4[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
         *(float *)((int)&local_12c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    local_202c = (pCVar1->base).current_frame_number;
    if ((float)24 <= local_202c) {
      local_202c = 1.0 - (local_202c + (float)-24) * (float)0.10000000000000001;
      if (local_202c < 0.0) {
        local_202c = 0.0;
      }
    }
    else {
      local_202c = local_202c * (float)0.041666666666666699;
    }
    core_xform_cpp_quaternionFromAngleX_FUN_005b7af0(-local_d8,(CQuaternion4f *)local_4a8);
    pCVar1 = &(this_ptr->base).base.model;
    local_4f8._0_4_ = local_4a8._0_4_;
    *(uint *)(local_4f8 + (uint)bVar9 * -8 + 4) =
         *(uint *)(local_4a8 + (uint)bVar9 * -8 + 4);
    *(uint *)(local_4f8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
         *(uint *)(local_4a8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    *(uint *)
     ((int)(local_4f8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) + ((uint)bVar9 * -2 + 1) * 4) =
         *(uint *)
          ((int)(local_4a8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) + ((uint)bVar9 * -2 + 1) * 4);
    this_ptr_02 = (CDeformableModelInstance *)0x589358;
    local_18 = (CQuaternion4f *)pCVar1;
    core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
              (pCVar1,(CQuaternion4f *)local_4f8,local_202c,g_INT_ARRAY_02c83600[4],
               core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(local_d4[0],(CQuaternion4f *)local_3b8);
    local_3c8.w = (float)local_3b8._0_4_;
    *(uint *)(local_3b8 + (uint)bVar9 * -8 + -0xc) =
         *(uint *)(local_3b8 + (uint)bVar9 * -8 + 4);
    *(uint *)(local_3b8 + ((uint)bVar9 * -2 + (uint)bVar9 * -2 + 1) * 4 + -0xc) =
         *(uint *)(local_3b8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    *(uint *)
     ((int)(local_3b8 + ((uint)bVar9 * -2 + (uint)bVar9 * -2 + 1) * 4 + -0xc) +
     ((uint)bVar9 * -2 + 1) * 4) =
         *(uint *)
          ((int)(local_3b8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) + ((uint)bVar9 * -2 + 1) * 4);
    local_2028 = &local_3c8;
    pCVar12 = local_18;
    local_2034 = local_202c;
    blend_callback = (CDeformableModel_MotionBlendWeightFunc *)g_INT_ARRAY_02c83600[4];
  }
  else if (iVar14 == 0x21) {
    core_dirmat_cpp_CMatrix3x3f_buildRotationMatrix_FUN_0045f3e0
              (&local_570,&(this_ptr->base).target_orientation.vec);
    if ((g_StrangerBoundsCenterInit & 1) == 0) {
      g_StrangerBoundsCenterInit = g_StrangerBoundsCenterInit | 1;
    }
    pCVar2 = (this_ptr->base).target_actor;
    if (pCVar2 != (CDemonActor *)0x0) {
      (*((pCVar2->vtable)._ub)->getBoundingBox)(pCVar2,&local_530);
      pCVar7 = &local_530;
      pfVar5 = &fStack_548;
      for (iVar14 = 6; iVar14 != 0; iVar14 = iVar14 + -1) {
        *pfVar5 = (pCVar7->min).x;
        pCVar7 = (CBoundingBox3D *)((int)pCVar7 + ((uint)bVar9 * -2 + 1) * 4);
        pfVar5 = pfVar5 + (uint)bVar9 * -2 + 1;
      }
      fStack_258 = fStack_548 + fStack_53c;
      afStack_254[0] = fStack_544 + fStack_538;
      afStack_254[1] = fStack_540 + fStack_534;
      local_1dc[2] = fStack_548 + fStack_53c;
      local_1dc[(uint)bVar9 * -2 + 3] = afStack_254[(uint)bVar9 * -2];
      local_1dc[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 4] =
           afStack_254[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
      fStack_1c8 = local_1dc[2] * 0.5f;
      fStack_1c4 = local_1dc[3] * 0.5f;
      fStack_1c0 = fStack_1cc * 0.5f;
      fStack_210 = local_1dc[2] * 0.5f;
      local_23c[(uint)bVar9 * -2 + 0xc] = local_1dc[(uint)bVar9 * -2 + 6];
      local_23c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 0xd] =
           local_1dc[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 7];
      if (&stack0x00000000 != g_CDemonActorType_02c837cc.class_name + 0x14) {
        g_StrangerBoundsCenter.x = fStack_210;
        g_StrangerBoundsCenter.y = fStack_20c;
        g_StrangerBoundsCenter.z = fStack_208;
      }
    }
    core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_0045f690
              (&local_570,&g_StrangerBoundsCenter,&local_1a4);
    local_120 = local_1a4.x;
    afStack_11c[(uint)bVar9 * -2] = *(float *)((int)&local_1a4 + (uint)bVar9 * -8 + 4);
    afStack_11c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
         *(float *)((int)&local_1a4 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    fStack_fc = (this_ptr->base).target_position.x + local_120;
    afStack_f8[0] = (this_ptr->base).target_position.y + afStack_11c[0];
    afStack_f8[1] = (this_ptr->base).target_position.z + afStack_11c[1];
    CStack_174.x = fStack_fc;
    *(float *)((int)&CStack_174 + (uint)bVar9 * -8 + 4) = afStack_f8[(uint)bVar9 * -2];
    *(float *)((int)&CStack_174 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
         afStack_f8[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
    core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
              ((CDemonActor *)this_ptr,&CStack_174,&CStack_1f8);
    pCVar1 = &(this_ptr->base).base.model;
    local_18 = (CQuaternion4f *)pCVar1;
    fStack_288 = CStack_1f8.x;
    afStack_284[(uint)bVar9 * -2] = *(float *)((int)&CStack_1f8 + (uint)bVar9 * -8 + 4);
    afStack_284[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
         *(float *)((int)&CStack_1f8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
              (pCVar1,g_INT_ARRAY_02c83600[4],&CStack_2a0);
    fVar13 = fStack_288;
    fStack_2b8 = CStack_2a0.x;
    *(uint *)((int)&CStack_2c8 + ((uint)bVar9 * -2 + 4) * 4 + 4) =
         *(uint *)((int)&CStack_2a0 + (uint)bVar9 * -8 + 4);
    *(uint *)((int)&CStack_2c8 + ((uint)bVar9 * -2 + (uint)bVar9 * -2 + 5) * 4 + 4) =
         *(uint *)((int)&CStack_2a0 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    fStack_198 = fVar13 - fStack_2b8;
    afStack_194[0] = afStack_284[0] - fStack_2b4;
    afStack_194[1] = afStack_284[1] - fStack_2b0;
    CStack_180.x = fVar13 - fStack_2b8;
    *(float *)((int)&CStack_180 + (uint)bVar9 * -8 + 4) = afStack_194[(uint)bVar9 * -2];
    *(float *)((int)&CStack_180 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
         afStack_194[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
    core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520(&CStack_180,&CStack_27c);
    pCVar12 = local_18;
    afStack_f8[2] = CStack_27c.x;
    afStack_f8[(uint)bVar9 * -2 + 3] = *(float *)((int)&CStack_27c + (uint)bVar9 * -8 + 4);
    afStack_f8[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 4] =
         *(float *)((int)&CStack_27c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    fStack_2030 = ((CMotionController *)&pCVar12->w)->current_frame_number;
    if ((float)21 <= fStack_2030) {
      fStack_2030 = 1.0 - (fStack_2030 + (float)-21) * (float)0.071428571428571397;
      if (fStack_2030 < 0.0) {
        fStack_2030 = 0.0;
      }
    }
    else {
      fStack_2030 = fStack_2030 * (float)0.047619047619047603;
    }
    core_xform_cpp_quaternionFromAngleX_FUN_005b7af0(afStack_f8[2],(CQuaternion4f *)auStack_458);
    pCVar1 = &(this_ptr->base).base.model;
    CStack_2e8.w = (float)auStack_458._0_4_;
    puVar6 = (uint *)((int)&CStack_2e8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    *(uint *)((int)&CStack_2e8 + (uint)bVar9 * -8 + 4) =
         *(uint *)(auStack_458 + (uint)bVar9 * -8 + 4);
    *puVar6 = *(uint *)(auStack_458 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    puVar6[(uint)bVar9 * -2 + 1] =
         *(uint *)
          ((int)(auStack_458 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) + ((uint)bVar9 * -2 + 1) * 4
          );
    this_ptr_02 = (CDeformableModelInstance *)0x5896e4;
    local_18 = (CQuaternion4f *)pCVar1;
    core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
              (pCVar1,&CStack_2e8,fStack_2030,g_INT_ARRAY_02c83600[0x11],
               core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(afStack_f8[3],(CQuaternion4f *)auStack_368);
    local_2028 = &CStack_2c8;
    CStack_2c8.w = (float)auStack_368._0_4_;
    puVar6 = (uint *)((int)&CStack_2c8 + ((uint)bVar9 * -2 + (uint)bVar9 * -2 + 1) * 4 + 4);
    *(uint *)((int)&CStack_2c8 + (uint)bVar9 * -8 + 4) =
         *(uint *)(auStack_368 + (uint)bVar9 * -8 + 4);
    *puVar6 = *(uint *)(auStack_368 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    puVar6[(uint)bVar9 * -2 + 1] =
         *(uint *)
          ((int)(auStack_368 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) + ((uint)bVar9 * -2 + 1) * 4
          );
    pCVar12 = local_18;
    local_2034 = fStack_2030;
    blend_callback = (CDeformableModel_MotionBlendWeightFunc *)g_INT_ARRAY_02c83600[4];
  }
  else if (iVar14 == 0x2c) {
    local_20 = &this_ptr->carry_object_world_center;
    this_ptr_00 = (this_ptr->base).lever_to_pull;
    if (this_ptr_00 == (CLever *)0x0) {
      core_lever_cpp_CLever_getHandlePosition_FUN_004ff6b0(g_StrangerLeverHandle,&local_168);
      local_264.x = local_168.x;
      *(uint *)((int)&local_264 + (uint)bVar9 * -8 + 4) =
           *(uint *)((int)&local_168 + (uint)bVar9 * -8 + 4);
      *(uint *)((int)&local_264 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
           *(uint *)((int)&local_168 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                ((CDemonActor *)this_ptr,&local_264,&local_e4);
      pCVar3 = local_20;
      afStack_194[2] = local_e4.x;
      afStack_194[(uint)bVar9 * -2 + 3] = *(float *)((int)&local_e4 + (uint)bVar9 * -8 + 4);
      afStack_194[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 4] =
           *(float *)((int)&local_e4 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
      if ((CVector3f *)(afStack_194 + 2) != pCVar3) {
        pCVar3->x = afStack_194[2];
        pCVar3->y = afStack_194[3];
        pCVar3->z = local_184;
      }
    }
    else {
      core_lever_cpp_CLever_getHandlePosition_FUN_004ff6b0(this_ptr_00,&local_24c);
      local_144.x = local_24c.x;
      *(uint *)((int)&local_144 + (uint)bVar9 * -8 + 4) =
           *(uint *)((int)&local_24c + (uint)bVar9 * -8 + 4);
      *(uint *)((int)&local_144 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
           *(uint *)((int)&local_24c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                ((CDemonActor *)this_ptr,&local_144,&local_294);
      local_80[2] = local_294.x;
      local_80[(uint)bVar9 * -2 + 3] = *(float *)((int)&local_294 + (uint)bVar9 * -8 + 4);
      local_80[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 4] =
           *(float *)((int)&local_294 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
      if ((CVector3f *)(local_80 + 2) != local_20) {
        local_20->x = local_80[2];
        local_20->y = local_80[3];
        local_20->z = local_70;
      }
      g_StrangerLeverHandle = (this_ptr->base).lever_to_pull;
    }
    pfVar5 = (float *)((int)this_ptr + (uint)bVar9 * -8 + 0x20070);
    local_158[2] = (this_ptr->carry_object_world_center).x;
    local_158[(uint)bVar9 * -2 + 3] = *pfVar5;
    local_158[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 4] = pfVar5[(uint)bVar9 * -2 + 1];
    local_18 = (CQuaternion4f *)&(this_ptr->base).base.model;
    core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
              ((CDeformableModelInstance *)local_18,g_INT_ARRAY_02c83600[4],&local_108);
    fVar13 = local_158[2];
    local_21c = local_108.x;
    local_23c[(uint)bVar9 * -2 + 9] = *(float *)((int)&local_108 + (uint)bVar9 * -8 + 4);
    local_23c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 10] =
         *(float *)((int)&local_108 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    fVar13 = fVar13 - local_21c;
    local_240 = fVar13;
    local_23c[0] = local_158[3] - local_218;
    local_23c[1] = local_148 - local_214;
    local_c0 = fVar13;
    local_d4[(uint)bVar9 * -2 + 6] = local_23c[(uint)bVar9 * -2];
    local_d4[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 7] =
         local_23c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
    local_b4 = fVar13;
    local_b0 = local_23c[0];
    local_ac = local_23c[1];
    local_54.x = fVar13;
    *(float *)((int)&local_54 + (uint)bVar9 * -8 + 4) = local_d4[(uint)bVar9 * -2 + 9];
    *(float *)((int)&local_54 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
         local_d4[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 10];
    core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520(&local_54,&local_90);
    afStack_11c[2] = local_90.x;
    afStack_11c[(uint)bVar9 * -2 + 3] = *(float *)((int)&local_90 + (uint)bVar9 * -8 + 4);
    afStack_11c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 4] =
         *(float *)((int)&local_90 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    local_28 = SQRT(local_b8 * local_b8 + local_c0 * local_c0 + local_bc * local_bc);
    if (local_28 < 2.7f) {
      dVar11 = acos((double)(local_28 / 2.7f));
      local_34 = (float)dVar11;
      core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(local_34,(CQuaternion4f *)(local_348 + 0xc));
      CStack_38c.w = (float)local_348._12_4_;
      pfVar5 = (float *)((int)&CStack_38c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
      *(float *)((int)&CStack_38c + (uint)bVar9 * -8 + 4) = local_338[(uint)bVar9 * -2];
      *pfVar5 = local_338[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
      pfVar5[(uint)bVar9 * -2 + 1] =
           (local_338 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
      local_1c = &(this_ptr->base).base.model;
      core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
                (local_1c,&CStack_38c,(float)local_2028,g_INT_ARRAY_02c83600[4],
                 core_skeleton_cpp_blendWeightCallback_FUN_00567360);
      core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(-local_34,&CStack_32c);
      pCVar1 = local_1c;
      auStack_368._12_4_ = CStack_32c.w;
      puVar6 = (uint *)((int)&CStack_32c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
      local_358[(uint)bVar9 * -2] = *(uint *)((int)&CStack_32c + (uint)bVar9 * -8 + 4);
      local_358[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] = *puVar6;
      (local_358 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
           puVar6[(uint)bVar9 * -2 + 1];
      core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
                (pCVar1,(CQuaternion4f *)(auStack_368 + 0xc),(float)local_2028,
                 g_INT_ARRAY_02c83600[6],core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    }
    core_xform_cpp_quaternionFromAngleX_FUN_005b7af0(afStack_11c[1],&CStack_4dc);
    pCVar1 = &(this_ptr->base).base.model;
    local_4a8._12_4_ = CStack_4dc.w;
    pfVar5 = (float *)((int)&CStack_4dc + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    local_498[(uint)bVar9 * -2] = *(float *)((int)&CStack_4dc + (uint)bVar9 * -8 + 4);
    local_498[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] = *pfVar5;
    (local_498 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
         pfVar5[(uint)bVar9 * -2 + 1];
    local_1c = pCVar1;
    core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
              (pCVar1,(CQuaternion4f *)(local_4a8 + 0xc),(float)local_2028,g_INT_ARRAY_02c83600[4],
               core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(afStack_11c[2],&CStack_42c);
    CStack_4cc.w = CStack_42c.w;
    puVar8 = (uint *)((int)&CStack_4cc + ((uint)bVar9 * -2 + (uint)bVar9 * -2 + 1) * 4 + 4);
    puVar6 = (uint *)((int)&CStack_42c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    *(uint *)((int)&CStack_4cc + (uint)bVar9 * -8 + 4) =
         *(uint *)((int)&CStack_42c + (uint)bVar9 * -8 + 4);
    *puVar8 = *puVar6;
    puVar8[(uint)bVar9 * -2 + 1] = puVar6[(uint)bVar9 * -2 + 1];
    this_ptr_02 = local_1c;
    pCVar12 = &CStack_4cc;
    local_2034 = (float)g_INT_ARRAY_02c83600[4];
    blend_callback = core_skeleton_cpp_blendWeightCallback_FUN_00567360;
  }
  else if (iVar14 == 0x22) {
    local_2038 = (local_1c->base).current_frame_number * (float)0.066666666666666693;
    if (1.0 < local_2038) {
      local_2038 = 1.0;
    }
    fVar10 = (float10)fpatan((float10)(this_ptr->carry_object_bbox).max.x /
                             (float10)2.7f,(float10)1);
    local_3c = (float)fVar10;
    core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(local_3c,&local_468);
    pCVar1 = &(this_ptr->base).base.model;
    local_2f8.w = local_468.w;
    puVar6 = (uint *)((int)&local_2f8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    *(uint *)((int)&local_2f8 + (uint)bVar9 * -8 + 4) =
         *(uint *)(auStack_458 + (uint)bVar9 * -8 + -0xc);
    *puVar6 = *(uint *)(auStack_458 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + -8);
    puVar6[(uint)bVar9 * -2 + 1] =
         *(uint *)
          ((int)(auStack_458 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + -8) +
          ((uint)bVar9 * -2 + 1) * 4);
    this_ptr_02 = (CDeformableModelInstance *)0x5898dd;
    local_18 = (CQuaternion4f *)pCVar1;
    core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
              (pCVar1,&local_2f8,local_2038,g_INT_ARRAY_02c83600[4],
               core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(-local_3c,(CQuaternion4f *)local_518);
    local_2028 = &local_2f8;
    local_2f8.w = (float)local_518._0_4_;
    puVar6 = (uint *)((int)&local_2f8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    *(uint *)((int)&local_2f8 + (uint)bVar9 * -8 + 4) =
         *(uint *)(local_518 + (uint)bVar9 * -8 + 4);
    *puVar6 = *(uint *)(local_518 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    puVar6[(uint)bVar9 * -2 + 1] =
         *(uint *)
          ((int)(local_518 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) + ((uint)bVar9 * -2 + 1) * 4);
    pCVar12 = local_18;
    local_2034 = local_2038;
    blend_callback = (CDeformableModel_MotionBlendWeightFunc *)g_INT_ARRAY_02c83600[3];
  }
  else if (iVar14 == 0x23) {
    core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
              (&(this_ptr->base).base.model,g_INT_ARRAY_02c83600[4],&local_60);
    local_228 = local_60.x;
    local_23c[(uint)bVar9 * -2 + 6] = *(float *)((int)&local_60 + (uint)bVar9 * -8 + 4);
    local_23c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 7] =
         *(float *)((int)&local_60 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    local_24 = ((this_ptr->carry_object_world_center).y + (this_ptr->carry_object_bbox).max.y) -
               (this_ptr->carry_object_bbox).min.y;
    pCVar2 = (this_ptr->base).object_to_pick_up;
    if (pCVar2 != (CDemonActor *)0x0) {
      g_FLOAT_02c83698 = core_stranger_cpp_getCarriedObjectVerticalOffset_FUN_00585170(pCVar2);
      local_18 = (CQuaternion4f *)g_FLOAT_02c83698;
    }
    local_24 = local_24 - g_FLOAT_02c83698;
    fVar10 = atan2
                       ((float10)local_224 - (float10)local_24,(float10)2.7f);
    core_xform_cpp_quaternionFromAngleX_FUN_005b7af0((float)fVar10,&CStack_39c);
    pCVar1 = &(this_ptr->base).base.model;
    CStack_48c.w = CStack_39c.w;
    puVar8 = (uint *)((int)&CStack_48c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    puVar6 = (uint *)((int)&CStack_39c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    *(uint *)((int)&CStack_48c + (uint)bVar9 * -8 + 4) =
         *(uint *)((int)&CStack_39c + (uint)bVar9 * -8 + 4);
    *puVar8 = *puVar6;
    puVar8[(uint)bVar9 * -2 + 1] = puVar6[(uint)bVar9 * -2 + 1];
    local_1c = pCVar1;
    core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
              (pCVar1,&CStack_48c,(float)local_2050,g_INT_ARRAY_02c83600[4],
               core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
              (local_1c,&CStack_48c,(float)local_2050,g_INT_ARRAY_02c83600[3],
               core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    fVar10 = (float10)fpatan((float10)(this_ptr->carry_object_bbox).max.x /
                             (float10)2.7f,(float10)1);
    local_38 = (float)fVar10;
    core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(local_38,&CStack_4bc);
    pCVar1 = local_1c;
    CStack_41c.w = CStack_4bc.w;
    puVar8 = (uint *)((int)&CStack_41c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    puVar6 = (uint *)((int)&CStack_4bc + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    *(uint *)((int)&CStack_41c + (uint)bVar9 * -8 + 4) =
         *(uint *)((int)&CStack_4bc + (uint)bVar9 * -8 + 4);
    *puVar8 = *puVar6;
    puVar8[(uint)bVar9 * -2 + 1] = puVar6[(uint)bVar9 * -2 + 1];
    core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
              (pCVar1,&CStack_41c,(float)local_2050,g_INT_ARRAY_02c83600[4],
               core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(-local_38,&CStack_3dc);
    CStack_41c.w = CStack_3dc.w;
    puVar8 = (uint *)((int)&CStack_41c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    puVar6 = (uint *)((int)&CStack_3dc + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    *(uint *)((int)&CStack_41c + (uint)bVar9 * -8 + 4) =
         *(uint *)((int)&CStack_3dc + (uint)bVar9 * -8 + 4);
    *puVar8 = *puVar6;
    puVar8[(uint)bVar9 * -2 + 1] = puVar6[(uint)bVar9 * -2 + 1];
    this_ptr_02 = local_1c;
    pCVar12 = &CStack_41c;
    local_2028 = local_2050;
    local_2034 = (float)g_INT_ARRAY_02c83600[3];
    blend_callback = core_skeleton_cpp_blendWeightCallback_FUN_00567360;
  }
  else if (iVar14 == 0x24) {
    local_2010 = 1.0 - ((local_1c->base).current_frame_number + (float)-15) *
                       (float)0.066666666666666693;
    if (local_2010 < 0.0) {
      local_2010 = 0.0;
    }
    if (1.0 < local_2010) {
      local_2010 = 1.0;
    }
    fVar10 = (float10)fpatan((float10)(this_ptr->carry_object_bbox).max.x /
                             (float10)2.7f,(float10)1);
    local_38 = (float)fVar10;
    core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(local_38,&local_378);
    pCVar1 = &(this_ptr->base).base.model;
    local_408._0_4_ = local_378.w;
    *(uint *)(local_408 + (uint)bVar9 * -8 + 4) =
         *(uint *)(auStack_368 + (uint)bVar9 * -8 + -0xc);
    *(uint *)(local_408 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) =
         *(uint *)(auStack_368 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + -8);
    *(uint *)
     ((int)(local_408 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) + ((uint)bVar9 * -2 + 1) * 4) =
         *(uint *)
          ((int)(auStack_368 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + -8) +
          ((uint)bVar9 * -2 + 1) * 4);
    this_ptr_02 = (CDeformableModelInstance *)0x589c53;
    local_18 = (CQuaternion4f *)pCVar1;
    core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
              (pCVar1,(CQuaternion4f *)local_408,local_2010,g_INT_ARRAY_02c83600[4],
               core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(-local_38,&local_2d8);
    local_408._0_4_ = local_2d8.w;
    puVar6 = (uint *)((int)&local_2d8 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    *(uint *)(local_408 + (uint)bVar9 * -8 + 4) =
         *(uint *)((int)&local_2d8 + (uint)bVar9 * -8 + 4);
    *(uint *)(local_408 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) = *puVar6;
    *(uint *)
     ((int)(local_408 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8) + ((uint)bVar9 * -2 + 1) * 4) =
         puVar6[(uint)bVar9 * -2 + 1];
    local_2028 = (CQuaternion4f *)local_408;
    pCVar12 = local_18;
    local_2034 = local_2010;
    blend_callback = (CDeformableModel_MotionBlendWeightFunc *)g_INT_ARRAY_02c83600[3];
  }
  else {
    if (iVar14 != 0x25) goto LAB_00588d7e;
    local_18 = (CQuaternion4f *)&(this_ptr->base).base.model;
    core_skeleton_cpp_CDeformableModelInstance_getBoneModelPosition_FUN_00569040
              ((CDeformableModelInstance *)local_18,g_INT_ARRAY_02c83600[4],&local_204);
    local_138 = local_204.x;
    local_134[(uint)bVar9 * -2] = *(float *)((int)&local_204 + (uint)bVar9 * -8 + 4);
    local_134[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
         *(float *)((int)&local_204 + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    fVar10 = atan2
                       ((float10)local_134[0] - (float10)(this_ptr->carry_object_world_center).y,
                        (float10)2.7f);
    core_xform_cpp_quaternionFromAngleX_FUN_005b7af0((float)fVar10,&CStack_3ec);
    local_408._12_4_ = CStack_3ec.w;
    pfVar5 = (float *)((int)&CStack_3ec + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    local_3f8[(uint)bVar9 * -2] = *(float *)((int)&CStack_3ec + (uint)bVar9 * -8 + 4);
    pCVar1 = local_1c;
    local_3f8[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] = *pfVar5;
    (local_3f8 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
         pfVar5[(uint)bVar9 * -2 + 1];
    core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
              (local_1c,(CQuaternion4f *)(local_408 + 0xc),(float)local_2040,g_INT_ARRAY_02c83600[4]
               ,core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
              (pCVar1,(CQuaternion4f *)(local_408 + 0xc),(float)local_2040,g_INT_ARRAY_02c83600[3],
               core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    fVar10 = (float10)fpatan((float10)(this_ptr->carry_object_bbox).max.x /
                             (float10)2.7f,(float10)1);
    fStack_44 = (float)fVar10;
    core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(fStack_44,(CQuaternion4f *)(local_518 + 0xc));
    pCVar1 = local_1c;
    local_4f8._12_4_ = local_518._12_4_;
    local_4e8[(uint)bVar9 * -2] = local_508[(uint)bVar9 * -2];
    local_4e8[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
         local_508[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
    (local_4e8 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
         (local_508 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
    core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
              (pCVar1,(CQuaternion4f *)(local_4f8 + 0xc),(float)local_2040,g_INT_ARRAY_02c83600[4],
               core_skeleton_cpp_blendWeightCallback_FUN_00567360);
    core_xform_cpp_quaternionFromAngleY_FUN_005b7b30(-fStack_44,&CStack_43c);
    local_4f8._12_4_ = CStack_43c.w;
    pfVar5 = (float *)((int)&CStack_43c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    local_4e8[(uint)bVar9 * -2] = *(float *)((int)&CStack_43c + (uint)bVar9 * -8 + 4);
    local_4e8[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] = *pfVar5;
    (local_4e8 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
         pfVar5[(uint)bVar9 * -2 + 1];
    this_ptr_02 = local_1c;
    pCVar12 = (CQuaternion4f *)(local_4f8 + 0xc);
    local_2028 = local_2040;
    local_2034 = (float)g_INT_ARRAY_02c83600[3];
    blend_callback = core_skeleton_cpp_blendWeightCallback_FUN_00567360;
  }
  core_skeleton_cpp_CDeformableModelInstance_applyRotationToHierarchy_FUN_005695e0
            (this_ptr_02,pCVar12,(float)local_2028,(int)local_2034,blend_callback);
LAB_00588d7e:
  if (g_CGamePtr->goggles_active != 0) {
    local_9c = 0;
    local_98 = 0;
    local_a8._8_4_ = 0.0;
    if ((this_ptr->guns_drawn != 0) && (this_ptr->weapon != (CWeapon *)0x0)) {
      local_a8._8_4_ = (this_ptr->right_arm_aim).target_pitch;
    }
    blend_callback_00 = core_skeleton_cpp_blendWeightCallback_FUN_00567360;
    fVar13 = 1.0;
    iVar14 = g_INT_ARRAY_02c83600[0];
    core_xform_cpp_eulerToQuaternion_FUN_005b7ed0
              ((CVector3f *)(local_a8 + 8),(CQuaternion4f *)(local_3b8 + 0xc));
    auStack_458._12_4_ = local_3b8._12_4_;
    local_448[(uint)bVar9 * -2] = local_3a8[(uint)bVar9 * -2];
    local_448[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
         local_3a8[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1];
    (local_448 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1] =
         (local_3a8 + (uint)bVar9 * -2 + (uint)bVar9 * -2 + 1)[(uint)bVar9 * -2 + 1];
    core_skeleton_cpp_CDeformableModelInstance_blendBoneRotations_FUN_00568d60
              (&(this_ptr->base).base.model,(CQuaternion4f *)(auStack_458 + 0xc),fVar13,iVar14,
               blend_callback_00);
  }
  if (this_ptr->interact_blend <= 0.0) {
    return;
  }
  iVar14 = 1;
  motion_name = "draw_holsters2aimPistols";
  pCVar1 = &(this_ptr->base).base.model;
  this_ptr_01 = core_skeleton_cpp_CDeformableModelInstance_getSkeletonPtr_FUN_00569f30(pCVar1);
  iVar14 = core_motion_cpp_CMotionList_findMotionIndex_FUN_005240c0
                     (&this_ptr_01->motion_list,motion_name,iVar14);
  local_30 = core_motion_cpp_CMotionController_markerPositionToFrame_FUN_00525110
                       (&pCVar1->base,iVar14,1.0);
  local_1c = (CDeformableModelInstance *)local_30;
  core_skeleton_cpp_CDeformableModelInstance_blendMotion_FUN_00568100
            (pCVar1,iVar14,local_30,this_ptr->interact_blend,g_INT_ARRAY_02c83600[0x10],
             core_skeleton_cpp_blendWeightCallback_FUN_00567360);
  return;
}
