// Name: core_setdir.cpp_CDemonSet_evaluateVirtualDirector_FUN_0053f940
// Address: 0053f940
// Address Range: [[0053f940, 00540b95]]
// Convention: __cdecl
// Signature: int __cdecl core_setdir_cpp_CDemonSet_evaluateVirtualDirector_FUN_0053f940(CDemonSet *this_ptr,CDemonActor *actor,int force_evaluation_mode)

#include "nocturne.h"

int __cdecl core_setdir_cpp_CDemonSet_evaluateVirtualDirector_FUN_0053f940(CDemonSet *this_ptr,CDemonActor *actor,int force_evaluation_mode)

{
  CDemonActor *this_ptr_00;
  float fVar1;
  float fVar2;
  CDemonRenderer *this_ptr_01;
  SMRGLTextureBasic *pSVar3;
  SMRGLTextureBasic *pSVar4;
  uint uVar5;
  int iVar6;
  float fVar7;
  SMRGLPrimitivePoly *pSVar8;
  int iVar9;
  int iVar10;
  char *pcVar11;
  byte *puVar12;
  C3DSCamera *this_ptr_02;
  uint *puVar13;
  CBoundingBox3D *pCVar14;
  SProjectedVertex *point;
  uint *puVar15;
  SMRGLPrimitivePoly *pSVar16;
  CBoundingBox3D *pCVar17;
  float *pfVar18;
  CVector3i *input;
  uint *puVar19;
  char *pcVar20;
  byte bVar21;
  double dVar22;
  float afStackY_118c [884];
  CVector3f *pCVar23;
  float fStack_3a8;
  float fStack_3a4;
  CVector3i CStack_2e0;
  int aiStack_2d4 [22];
  int iStack_27c;
  int iStack_278;
  SMRGLHeaderPrimitive SStack_274;
  uint uStack_25c;
  uint uStack_258;
  uint uStack_254;
  uint uStack_250;
  CBoundingBox3D CStack_248;
  float fStack_230;
  uint uStack_22c;
  uint uStack_228;
  uint uStack_224;
  uint uStack_220;
  uint uStack_21c;
  CBoundingBox3D CStack_218;
  CBoundingBox3D local_200;
  CBoundingBox3D CStack_1d4;
  CBoundingBox3D CStack_1bc;
  CVector3f CStack_1a4;
  CVector3f CStack_198;
  float fStack_18c;
  float afStack_188 [2];
  CVector3f CStack_180;
  float fStack_170;
  float afStack_16c [4];
  float fStack_15c;
  float fStack_158;
  float fStack_154;
  CVector3f CStack_150;
  float fStack_140;
  float fStack_13c;
  CVector3f CStack_138;
  CVector3i CStack_12c;
  float fStack_120;
  float afStack_11c [4];
  float fStack_10c;
  float fStack_104;
  float fStack_100;
  float fStack_fc;
  byte auStack_f8 [12];
  float afStack_ec [4];
  float fStack_dc;
  float fStack_d8;
  int iStack_d0;
  int local_cc;
  uint uStack_c8;
  int iStack_c4;
  CLocation *local_c0;
  float *pfStack_bc;
  float fStack_b8;
  C3DSCamera *pCStack_ac;
  CDemonActor *pCStack_a8;
  SMRGLPrimitivePoly *pSStack_a4;
  int iStack_a0;
  C3DSCamera *pCStack_9c;
  float fStack_98;
  uint uStack_94;
  uint uStack_90;
  int iStack_8c;
  int iStack_88;
  float fStack_84;
  float fStack_80;
  int iStack_70;
  float local_6c;
  CDemonActor *pCStack_68;
  uint uStack_64;
  uint uStack_60;
  uint uStack_5c;
  CVector3f *pCStack_58;
  float fStack_54;
  CBoundingBox3D *pCStack_44;
  char *pcStack_40;
  CVector3f *pCStack_3c;
  int *piStack_34;
  int iStack_30;
  int iStack_2c;
  CBoundingBox3D *pCStack_28;
  int iStack_24;
  int iStack_20;
  float fStack_18;
  int iStack_14;
  
  bVar21 = 0;
  local_cc = 0;
  if (actor == (CDemonActor *)0x0) {
    if (this_ptr->selected_camera_index < 0) {
      core_set_cpp_CDemonSet_setCameraView_FUN_00534890(this_ptr,0);
    }
    return 1;
  }
  if (this_ptr->selected_camera_index < 0) {
    this_ptr->pending_camera_index = -1;
    this_ptr->camera_switch_cooldown = 0.0;
    force_evaluation_mode = 1;
  }
  else if (1 < force_evaluation_mode) goto LAB_0053f9af;
  if (0.0 < this_ptr->camera_switch_cooldown) {
    fVar7 = this_ptr->camera_switch_cooldown - g_CGamePtr->delta_time_float;
    this_ptr->camera_switch_cooldown = fVar7;
    if (0.0 < fVar7) {
      if ((-1 < this_ptr->pending_camera_index) &&
         (this_ptr->pending_camera_index != this_ptr->selected_camera_index)) {
        core_set_cpp_CDemonSet_setCameraView_FUN_00534890(this_ptr,this_ptr->pending_camera_index);
        return 1;
      }
      return 0;
    }
    force_evaluation_mode = 1;
  }
LAB_0053f9af:
  this_ptr_01 = g_CDemonRenderer_PTR_005f2afc;
  this_ptr->camera_switch_cooldown = 0.0;
  local_c0 = (CLocation *)g_INT_01c6cee8;
  g_INT_01c6cee8 = 0;
  local_6c = (float)engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046d540(this_ptr_01);
  engine_drender_cpp_CDemonRenderer_setShadowPass_FUN_0046d520(g_CDemonRenderer_PTR_005f2afc,0);
  engine_drender_cpp_CDemonRenderer_pushViewport_FUN_0046d2f0
            (g_CDemonRenderer_PTR_005f2afc,0,0,0x40,0x30);
  (*((actor->vtable)._ub)->getBoundingBox)(actor,&local_200);
  fStack_18 = 0.0;
  piStack_34 = &CStack_2e0.y;
  pCVar14 = &local_200;
  pCVar17 = &CStack_218;
  for (iVar9 = 6; iVar9 != 0; iVar9 = iVar9 + -1) {
    (pCVar17->min).x = (pCVar14->min).x;
    pCVar14 = (CBoundingBox3D *)((int)pCVar14 + ((uint)bVar21 * -2 + 1) * 4);
    pCVar17 = (CBoundingBox3D *)((int)pCVar17 + ((uint)bVar21 * -2 + 1) * 4);
  }
  do {
    core_box_cpp_CBoundingBox3D_getCorner_FUN_0041d8b0
              (&CStack_218,(uint)fStack_18,(CVector3f *)auStack_f8);
    afStack_ec[3] = (float)auStack_f8._0_4_;
    afStack_ec[(uint)bVar21 * -2 + 4] = *(float *)(auStack_f8 + (uint)bVar21 * -8 + 4);
    afStack_ec[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 5] =
         afStack_ec[(uint)bVar21 * -2 + (uint)bVar21 * -2 + -1];
    *piStack_34 = (int)ROUND(afStack_ec[3] * 256.0f);
    piStack_34[1] = (int)ROUND(fStack_dc * 256.0f);
    piStack_34[2] = (int)ROUND(fStack_d8 * 256.0f);
    fStack_18 = (float)((int)fStack_18 + 1);
    piStack_34 = piStack_34 + 3;
  } while ((int)fStack_18 < 8);
  fStack_140 = CStack_218.min.x + CStack_218.max.x;
  fStack_13c = CStack_218.min.y + CStack_218.max.y;
  CStack_138.x = CStack_218.min.z + CStack_218.max.z;
  afStack_16c[2] = CStack_218.min.x + CStack_218.max.x;
  afStack_16c[(uint)bVar21 * -2 + 3] = afStack_16c[(uint)bVar21 * -2 + 0xc];
  afStack_16c[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 4] =
       *(float *)((int)&CStack_138 + (uint)bVar21 * -8 + (uint)bVar21 * -8);
  fStack_170 = afStack_16c[2] * 0.5f;
  afStack_16c[0] = afStack_16c[3] * 0.5f;
  afStack_16c[1] = fStack_15c * 0.5f;
  fStack_104 = afStack_16c[2] * 0.5f;
  afStack_11c[(uint)bVar21 * -2 + 7] = afStack_16c[(uint)bVar21 * -2];
  afStack_11c[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 8] =
       afStack_16c[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 1];
  iStack_27c = (int)ROUND(fStack_104 * 256.0f);
  iStack_278 = (int)ROUND(fStack_100 * 256.0f);
  SStack_274.base.type = (int)ROUND(fStack_fc * 256.0f);
  pSVar3 = (SMRGLTextureBasic *)&DAT_00603eec;
  do {
    iVar9 = pSVar3[1].base.type;
    pSVar4 = pSVar3 + 3;
    *(int *)(pSVar3->texture_name + 0xc) =
         aiStack_2d4[iVar9 * 3 + -1] * *(int *)(pSVar3->texture_name + 4) +
         *(int *)pSVar3->texture_name * aiStack_2d4[iVar9 * 3 + -2] +
         *(int *)(pSVar3->texture_name + 8) * aiStack_2d4[iVar9 * 3];
    pSVar3 = pSVar4;
  } while (pSVar4 != &g_SMRGLTextureBasic_0060409c);
  if (force_evaluation_mode == 0) {
    iStack_14 = this_ptr->camera_count * 10;
    dVar22 = round
                       ((double)((float)iStack_14 * g_CGamePtr->delta_time_float));
    local_cc = (int)ROUND(dVar22);
    if (local_cc < 3) {
      local_cc = 3;
    }
    if (this_ptr->camera_count < local_cc) {
      local_cc = this_ptr->camera_count;
    }
    fVar7 = this_ptr->previous_best_camera_timer - g_CGamePtr->delta_time_float;
    this_ptr->previous_best_camera_timer = fVar7;
    if (fVar7 <= 0.0) {
      this_ptr->previous_best_camera_index = -1;
      this_ptr->previous_best_camera_timer = 0.0;
    }
  }
  else {
    uStack_c8 = this_ptr->camera_count;
    this_ptr->previous_best_camera_index = -1;
    g_INT_02125514 = 0;
    this_ptr->previous_best_camera_timer = 0.0;
  }
  (*((actor->vtable)._ub)->getBoundingBox)(actor,&CStack_1d4);
  pCVar14 = &CStack_1d4;
  pCVar17 = &CStack_1bc;
  for (iVar9 = 6; iVar9 != 0; iVar9 = iVar9 + -1) {
    (pCVar17->min).x = (pCVar14->min).x;
    pCVar14 = (CBoundingBox3D *)((int)pCVar14 + ((uint)bVar21 * -2 + 1) * 4);
    pCVar17 = (CBoundingBox3D *)((int)pCVar17 + ((uint)bVar21 * -2 + 1) * 4);
  }
  fStack_18 = core_box_cpp_CBoundingBox3D_getMaximumBound_FUN_0041e960(&CStack_1bc);
  pCVar23 = &CStack_1a4;
  local_6c = fStack_18 * (float)1.5 + 1.0;
  puVar13 = (uint *)((int)actor + (uint)bVar21 * -8 + 0x24);
  CStack_1a4.x = (actor->location).position.x;
  *(uint *)((int)&CStack_1a4 + (uint)bVar21 * -8 + 4) = *puVar13;
  *(uint *)((int)&CStack_1a4 + (uint)bVar21 * -8 + (uint)bVar21 * -8 + 8) =
       puVar13[(uint)bVar21 * -2 + 1];
  CStack_1a4.y = CStack_1a4.y + 3.0f;
  uVar5 = core_setdir_cpp_CDemonSet_findVdirBoxAtPosition_FUN_00541a20(this_ptr,pCVar23);
  fStack_15c = CStack_1bc.min.x + CStack_1bc.max.x;
  fStack_158 = CStack_1bc.min.y + CStack_1bc.max.y;
  fStack_154 = CStack_1bc.min.z + CStack_1bc.max.z;
  fStack_120 = CStack_1bc.min.x + CStack_1bc.max.x;
  afStack_11c[(uint)bVar21 * -2] = afStack_16c[(uint)bVar21 * -2 + 5];
  afStack_11c[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 1] =
       afStack_16c[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 6];
  uStack_c8 = uVar5;
  pCVar23 = (CVector3f *)(auStack_f8 + 8);
  afStack_11c[2] = fStack_120 * 0.5f;
  afStack_11c[3] = afStack_11c[0] * 0.5f;
  fStack_10c = afStack_11c[1] * 0.5f;
  auStack_f8._8_4_ = fStack_120 * 0.5f;
  afStack_ec[(uint)bVar21 * -2] = afStack_11c[(uint)bVar21 * -2 + 3];
  afStack_ec[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 1] =
       afStack_11c[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 4];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(actor,pCVar23,&CStack_198);
  CStack_150.x = CStack_198.x;
  afStack_16c[(uint)bVar21 * -2 + 8] = *(float *)((int)&CStack_198 + (uint)bVar21 * -8 + 4);
  afStack_16c[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 9] =
       *(float *)((int)&CStack_198 + (uint)bVar21 * -8 + (uint)bVar21 * -8 + 8);
  if (&CStack_1a4 != (CVector3f *)(afStack_16c + 7)) {
    CStack_1a4.x = CStack_150.x;
    CStack_1a4.y = CStack_150.y;
    CStack_1a4.z = CStack_150.z;
  }
  if (uStack_c8 != g_INT_02125518) {
    local_cc = this_ptr->camera_count;
    force_evaluation_mode = 1;
    this_ptr->previous_best_camera_index = -1;
    g_INT_02125514 = 0;
    this_ptr->previous_best_camera_timer = 0.0;
  }
  g_INT_02125518 = uStack_c8;
  g_INT_0270f3d4 = (int)(uStack_c8 == 0xffffffff);
  iVar9 = 0;
  do {
    iVar6 = iVar9 + 4;
    *(uint *)(&stack0xfffffc60 + iVar9) = *(uint *)((int)g_ZBufferScanlineArray + iVar9)
    ;
    iVar9 = iVar6;
  } while (iVar6 != 0xc0);
  g_FLOAT_ARRAY_02701528[0xfa] = 0.0;
  iStack_24 = 0;
  piStack_34 = (int *)0x0;
  pfStack_bc = (float *)(100.0f * 100.0f);
  local_c0 = &actor->location;
  while (iStack_24 < g_CDemonSetPtr->actor_count) {
    this_ptr_00 = *(CDemonActor **)((int)g_CDemonSetPtr->actors + (int)piStack_34);
    iVar9 = (*((this_ptr_00->vtable)._ub)->getBlockVirtualDirectorFlag)(this_ptr_00);
    if (((iVar9 != 0) && (this_ptr_00 != actor)) &&
       (fVar7 = (this_ptr_00->location).position.x - *pfStack_bc,
       fVar2 = (this_ptr_00->location).position.y - pfStack_bc[1],
       fVar1 = (this_ptr_00->location).position.z - pfStack_bc[2],
       fVar1 * fVar1 + fVar2 * fVar2 + fVar7 * fVar7 <= fStack_b8)) {
      g_INT_ARRAY_02701914[(int)g_FLOAT_ARRAY_02701528[0xfa]] = (int)this_ptr_00;
      (*((this_ptr_00->vtable)._ub)->getBoundingBox)(this_ptr_00,&CStack_248);
      iVar6 = (int)g_FLOAT_ARRAY_02701528[0xfa] * 0x18;
      pCVar14 = &CStack_248;
      pfVar18 = &fStack_230;
      for (iVar9 = 6; iVar9 != 0; iVar9 = iVar9 + -1) {
        *pfVar18 = (pCVar14->min).x;
        pCVar14 = (CBoundingBox3D *)((int)pCVar14 + ((uint)bVar21 * -2 + 1) * 4);
        pfVar18 = pfVar18 + (uint)bVar21 * -2 + 1;
      }
      if ((float *)(iVar6 + 0x2703854) != &fStack_230) {
        *(float *)(iVar6 + 0x2703854) = fStack_230;
        *(uint *)(iVar6 + 0x2703858) = uStack_22c;
        *(uint *)(iVar6 + 0x270385c) = uStack_228;
      }
      if ((uint *)(iVar6 + 0x2703860) != &uStack_224) {
        *(uint *)(iVar6 + 0x2703860) = uStack_224;
        *(uint *)(iVar6 + 0x2703864) = uStack_220;
        *(uint *)(iVar6 + 0x2703868) = uStack_21c;
      }
      g_FLOAT_ARRAY_02701528[0xfa] = (float)((int)g_FLOAT_ARRAY_02701528[0xfa] + 1);
    }
    iStack_20 = iStack_20 + 1;
    iStack_30 = iStack_30 + 4;
  }
  pCStack_3c = &(actor->location).position;
  fStack_54 = 100.0f * 100.0f;
  fStack_80 = 200.0f * 200.0f;
  pCStack_ac = this_ptr->cameras;
  while ((0 < local_cc && (g_INT_02125514 < this_ptr->camera_count))) {
    uVar5 = this_ptr->cameras[g_INT_02125514].vdir_zone;
    if (uStack_c8 == uVar5) {
      pCStack_a8 = actor;
      this_ptr_02 = pCStack_ac + g_INT_02125514;
      pSStack_a4 = (SMRGLPrimitivePoly *)&DAT_00603eec;
      iStack_a0 = g_INT_02125514;
      pCStack_9c = this_ptr_02;
      if ((this_ptr_02->enabled == 0) ||
         (fVar7 = (this_ptr_02->position).x - pCStack_3c->x,
         fVar2 = (this_ptr_02->position).y - pCStack_3c->y,
         fVar1 = (this_ptr_02->position).z - pCStack_3c->z,
         fStack_80 < fVar1 * fVar1 + fVar2 * fVar2 + fVar7 * fVar7)) {
        fStack_98 = (float)(uStack_c8 ^ uVar5);
        fVar7 = fStack_98;
      }
      else {
        fVar7 = (float)core_setutil_cpp_C3DSCamera_testSphereInFrustum_FUN_005420b0
                                 (this_ptr_02,pCStack_3c,local_6c);
        if (fVar7 == 0.0) {
          fStack_98 = fVar7;
          fVar7 = fStack_98;
        }
        else {
          engine_drender_cpp_CDemonRenderer_setCameraOriginFromScaledPoint_FUN_0046cb90
                    (g_CDemonRenderer_PTR_005f2afc,&this_ptr_02->position);
          engine_drender_cpp_CDemonRenderer_setProjectionScale_FUN_0046d090
                    (g_CDemonRenderer_PTR_005f2afc,this_ptr_02->projection_scale);
          engine_drender_cpp_CDemonRenderer_setupSceneRendering_FUN_0046cc10
                    (g_CDemonRenderer_PTR_005f2afc,&this_ptr_02->orientation);
          uStack_94 = 0x800000ff;
          uStack_90 = 0;
          engine_drender_cpp_CDemonRenderer_processCameraRelativeVertex_FUN_0046ce90
                    (g_CDemonRenderer_PTR_005f2afc,pCStack_3c);
          CStack_138.x = (actor->orient).vec.x;
          CStack_138.z = (actor->orient).vec.z;
          CStack_138.y = (this_ptr_02->orientation).y;
          input = &CStack_2e0;
          engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_0046cf30
                    (g_CDemonRenderer_PTR_005f2afc,&CStack_138,(CVector3f *)0x0);
          iVar9 = 0;
          do {
            engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                      ((SProjectedVertex *)
                       ((int)&(g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->projected_vertex).
                              transformed_x + iVar9),input);
            iVar6 = iVar9 + 0x30;
            input = input + 1;
            uVar5 = *(uint *)((int)&(g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->
                                    projected_vertex).screen_x + iVar9);
            uStack_94 = uStack_94 & uVar5;
            uStack_90 = uStack_90 | uVar5;
            iVar9 = iVar6;
          } while (iVar6 != 0x180);
          if (((uStack_94 & 0x80000000) == 0) || ((char)uStack_94 == '\0')) {
            iVar9 = 0;
            pSVar16 = pSStack_a4 + 3;
            iStack_8c = 0;
            pSVar8 = pSStack_a4;
            do {
              *(SMRGLPrimitivePoly **)((int)&local_200.max.z + iVar9) = pSVar8;
              iVar9 = iVar9 + 4;
              iStack_8c = iStack_8c + 1;
              pSVar8 = (SMRGLPrimitivePoly *)(pSVar8->vertices + 4);
            } while (pSVar8 != (SMRGLPrimitivePoly *)(pSVar16->vertices + 4));
            iVar9 = 0;
            core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(pCStack_a8);
            do {
              point = (SProjectedVertex *)
                      ((int)&(g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->projected_vertex).
                             transformed_x + iVar9);
              iVar6 = point->transformed_z;
              if (0 < iVar6) {
                iVar10 = iVar6 + 0x80;
                point->transformed_x =
                     (int)(((longlong)point->transformed_x * (longlong)iVar10) / (longlong)iVar6);
                point->transformed_y =
                     (int)(((longlong)point->transformed_y * (longlong)iVar10) /
                          (longlong)point->transformed_z);
                point->transformed_z = iVar10;
                engine_matrix_c_projectTransformedPoint_FUN_004e5590(point);
              }
              iVar9 = iVar9 + 0x30;
            } while (iVar9 != 0x180);
            iVar9 = 0;
            fStack_3a4 = 1.0;
            do {
              if ((*(byte *)((int)&(g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->
                                   projected_vertex).screen_x + iVar9 + 3) & 0x80) != 0) {
                dVar22 = 0.0625;
                if (0 < *(int *)((int)&(g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->
                                       projected_vertex).transformed_z + iVar9)) {
                  dVar22 = 0.5;
                }
                fStack_3a4 = fStack_3a4 * (float)dVar22;
              }
              iVar9 = iVar9 + 0x30;
            } while (iVar9 != 0x180);
            iStack_20 = 0;
            iStack_88 = 0;
            if (0 < (int)g_FLOAT_ARRAY_02701528[0xfa]) {
              iStack_2c = 0;
              pcStack_40 = g_CHAR_ARRAY_0212551c + iStack_a0 * 0x3000;
              pCStack_28 = (CBoundingBox3D *)0x2703854;
              pCStack_58 = &pCStack_9c->position;
              do {
                pCStack_68 = *(CDemonActor **)((int)g_INT_ARRAY_02701914 + iStack_2c);
                fVar7 = (pCStack_68->location).position.x - pCStack_58->x;
                fVar2 = (pCStack_68->location).position.y - pCStack_58->y;
                fVar1 = (pCStack_68->location).position.z - pCStack_58->z;
                if (fVar1 * fVar1 + fVar2 * fVar2 + fVar7 * fVar7 <= fStack_54) {
                  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0(pCStack_68);
                  uStack_64 = 0x800000ff;
                  uStack_60 = 0;
                  uStack_5c = 0;
                  iStack_30 = 0x180;
                  pCStack_44 = pCStack_28;
                  do {
                    core_box_cpp_CBoundingBox3D_getCorner_FUN_0041d8b0
                              (pCStack_44,uStack_5c,&CStack_180);
                    fStack_18c = CStack_180.x;
                    afStack_188[(uint)bVar21 * -2] =
                         *(float *)((int)&CStack_180 + (uint)bVar21 * -8 + 4);
                    iVar9 = iStack_30;
                    afStack_188[(uint)bVar21 * -2 + (uint)bVar21 * -2 + 1] =
                         *(float *)((int)&CStack_180 + (uint)bVar21 * -8 + (uint)bVar21 * -8 + 8);
                    CStack_12c.x = (int)ROUND(fStack_18c * 256.0f);
                    CStack_12c.y = (int)ROUND(afStack_188[0] * 256.0f);
                    CStack_12c.z = (int)ROUND(afStack_188[1] * 256.0f);
                    engine_special_cpp_transformAndProjectPoint_FUN_005632a3
                              ((SProjectedVertex *)
                               ((int)&(g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->
                                      projected_vertex).transformed_x + iStack_30),&CStack_12c);
                    iStack_30 = iVar9 + 0x30;
                    uVar5 = *(uint *)((int)&(g_CDemonRenderer_PTR_005f2afc->vertex_buffer_ptr->
                                            projected_vertex).screen_x + iVar9);
                    uStack_64 = uStack_64 & uVar5;
                    uStack_60 = uStack_60 | uVar5;
                    uStack_5c = uStack_5c + 1;
                  } while ((int)uStack_5c < 8);
                  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(pCStack_68);
                  if (((uStack_64 & 0x80000000) == 0) || ((char)uStack_64 == '\0')) {
                    if (iStack_88 == 0) {
                      pcVar11 = pcStack_40;
                      pcVar20 = &DAT_02122514;
                      for (iVar9 = 0xc00; iVar9 != 0; iVar9 = iVar9 + -1) {
                        *(uint *)pcVar20 = *(uint *)pcVar11;
                        pcVar11 = pcVar11 + ((uint)bVar21 * -2 + 1) * 4;
                        pcVar20 = pcVar20 + ((uint)bVar21 * -2 + 1) * 4;
                      }
                      for (iVar9 = 0; iVar9 != 0; iVar9 = iVar9 + -1) {
                        *pcVar20 = *pcVar11;
                        pcVar11 = pcVar11 + (uint)bVar21 * -2 + 1;
                        pcVar20 = pcVar20 + (uint)bVar21 * -2 + 1;
                      }
                      puVar12 = &DAT_02122514;
                      iStack_88 = 1;
                      iVar9 = 0;
                      do {
                        *(byte **)((int)g_ZBufferScanlineArray + iVar9) = puVar12;
                        iVar9 = iVar9 + 4;
                        puVar12 = puVar12 + 0x100;
                      } while (iVar9 != 0xc0);
                      engine_drender_cpp_CDemonRenderer_setRenderingState_FUN_0046d460
                                (g_CDemonRenderer_PTR_005f2afc,1);
                    }
                    SStack_274.base.count = 4;
                    engine_drender_cpp_CDemonRenderer_enableFaceCapture_FUN_0046d500
                              (g_CDemonRenderer_PTR_005f2afc,(uint)((uStack_60 & 0x80000000) != 0));
                    uStack_25c = 8;
                    uStack_258 = 0xc;
                    uStack_254 = 0xe;
                    uStack_250 = 10;
                    engine_drender_cpp_CDemonRenderer_renderSolidColorDepthDirect_FUN_0046b240
                              (g_CDemonRenderer_PTR_005f2afc,&SStack_274);
                    uStack_25c = 9;
                    uStack_258 = 0xb;
                    uStack_254 = 0xf;
                    uStack_250 = 0xd;
                    engine_drender_cpp_CDemonRenderer_renderSolidColorDepthDirect_FUN_0046b240
                              (g_CDemonRenderer_PTR_005f2afc,&SStack_274);
                    uStack_258 = 9;
                    uStack_254 = 0xd;
                    uStack_25c = 8;
                    uStack_250 = 0xc;
                    engine_drender_cpp_CDemonRenderer_renderSolidColorDepthDirect_FUN_0046b240
                              (g_CDemonRenderer_PTR_005f2afc,&SStack_274);
                    uStack_254 = 0xf;
                    uStack_25c = 10;
                    uStack_258 = 0xe;
                    uStack_250 = 0xb;
                    engine_drender_cpp_CDemonRenderer_renderSolidColorDepthDirect_FUN_0046b240
                              (g_CDemonRenderer_PTR_005f2afc,&SStack_274);
                    uStack_25c = 8;
                    uStack_250 = 9;
                    uStack_258 = 10;
                    uStack_254 = 0xb;
                    engine_drender_cpp_CDemonRenderer_renderSolidColorDepthDirect_FUN_0046b240
                              (g_CDemonRenderer_PTR_005f2afc,&SStack_274);
                    uStack_25c = 0xc;
                    uStack_258 = 0xd;
                    uStack_254 = 0xf;
                    uStack_250 = 0xe;
                    engine_drender_cpp_CDemonRenderer_renderSolidColorDepthDirect_FUN_0046b240
                              (g_CDemonRenderer_PTR_005f2afc,&SStack_274);
                  }
                }
                iStack_2c = iStack_2c + 4;
                pCStack_28 = pCStack_28 + 1;
                iStack_20 = iStack_20 + 1;
              } while (iStack_20 < (int)g_FLOAT_ARRAY_02701528[0xfa]);
            }
            engine_drender_cpp_CDemonRenderer_setRenderingState_FUN_0046d460
                      (g_CDemonRenderer_PTR_005f2afc,0);
            if (iStack_88 == 0) {
              pcVar11 = g_CHAR_ARRAY_0212551c + iStack_a0 * 0x3000;
              iVar9 = 0;
              do {
                *(char **)((int)g_ZBufferScanlineArray + iVar9) = pcVar11;
                iVar9 = iVar9 + 4;
                pcVar11 = pcVar11 + 0x100;
              } while (iVar9 != 0xc0);
            }
            engine_drender_cpp_CDemonRenderer_setRenderingState_FUN_0046d460
                      (g_CDemonRenderer_PTR_005f2afc,1);
            engine_drender_cpp_CDemonRenderer_enableFaceCapture_FUN_0046d500
                      (g_CDemonRenderer_PTR_005f2afc,(uint)((uStack_90 & 0x80000000) != 0));
            fStack_84 = 0.0;
            if (0 < iStack_8c) {
              iVar9 = iStack_8c * 4;
              iVar6 = 0;
              do {
                iVar10 = engine_drender_cpp_CDemonRenderer_countVisiblePixelsPoly_FUN_0046b470
                                   (g_CDemonRenderer_PTR_005f2afc,
                                    *(SMRGLPrimitivePoly **)((int)&local_200.max.z + iVar6));
                iVar6 = iVar6 + 4;
                fStack_84 = (float)((int)fStack_84 + iVar10);
              } while (iVar6 < iVar9);
            }
            if (g_CGamePtr->debug_toggle_flag != 0) {
              puVar13 = (uint *)(iStack_a0 * 0x3000 + 0x241351c);
              iVar9 = 0;
              do {
                iVar10 = iVar9 + 4;
                puVar15 = *(uint **)((int)g_ZBufferScanlineArray + iVar9);
                puVar19 = puVar13;
                for (iVar6 = 0x40; iVar6 != 0; iVar6 = iVar6 + -1) {
                  *puVar19 = *puVar15;
                  puVar15 = puVar15 + (uint)bVar21 * -2 + 1;
                  puVar19 = puVar19 + (uint)bVar21 * -2 + 1;
                }
                for (iVar6 = 0; iVar6 != 0; iVar6 = iVar6 + -1) {
                  *(byte *)puVar19 = *(byte *)puVar15;
                  puVar15 = (uint *)((int)puVar15 + (uint)bVar21 * -2 + 1);
                  puVar19 = (uint *)((int)puVar19 + (uint)bVar21 * -2 + 1);
                }
                *(uint **)((int)g_ZBufferScanlineArray + iVar9) = puVar13;
                puVar13 = puVar13 + 0x40;
                iVar9 = iVar10;
              } while (iVar10 != 0xc0);
              iVar9 = 0;
              pSVar16 = pSStack_a4;
              if (0 < iStack_8c) {
                do {
                  engine_drender_cpp_CDemonRenderer_renderSolidColorPoly_FUN_0046b2c0
                            (g_CDemonRenderer_PTR_005f2afc,pSVar16);
                  iVar9 = iVar9 + 1;
                  pSVar16 = (SMRGLPrimitivePoly *)(pSVar16->vertices + 4);
                } while (iVar9 < iStack_8c);
              }
            }
            engine_drender_cpp_CDemonRenderer_enableFaceCapture_FUN_0046d500
                      (g_CDemonRenderer_PTR_005f2afc,1);
            engine_drender_cpp_CDemonRenderer_setRenderingState_FUN_0046d460
                      (g_CDemonRenderer_PTR_005f2afc,0);
            fStack_18 = fStack_84;
            fStack_98 = (float)(int)fStack_84 * fStack_3a4;
            fVar7 = fStack_98;
          }
          else {
            core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(pCStack_a8);
            fStack_98 = 0.0;
            fVar7 = fStack_98;
          }
        }
      }
    }
    else {
      fVar7 = -99999.9;
    }
    if ((force_evaluation_mode == 0) && (0.0 < fVar7)) {
      if (g_INT_02125514 == this_ptr->selected_camera_index) {
        fVar7 = fVar7 * (float)3;
      }
      if (g_INT_02125514 == this_ptr->previous_best_camera_index) {
        fVar7 = fVar7 * (float)0.20000000000000001;
      }
    }
    g_FLOAT_ARRAY_02701528[g_INT_02125514] = fVar7;
    local_cc = local_cc + -1;
    g_INT_02125514 = g_INT_02125514 + 1;
  }
  iVar9 = 0;
  do {
    iVar6 = iVar9 + 4;
    *(uint *)((int)g_ZBufferScanlineArray + iVar9) = *(uint *)(&stack0xfffffc60 + iVar9)
    ;
    iVar9 = iVar6;
  } while (iVar6 != 0xc0);
  engine_drender_cpp_popViewport_FUN_0046d320();
  engine_drender_cpp_CDemonRenderer_setShadowPass_FUN_0046d520
            (g_CDemonRenderer_PTR_005f2afc,iStack_70);
  g_INT_01c6cee8 = iStack_c4;
  if (this_ptr->camera_count <= g_INT_02125514) {
    iVar9 = -1;
    iVar6 = 0;
    fStack_3a8 = -1.0;
    if (0 < this_ptr->camera_count) {
      iVar10 = 0;
      do {
        if (fStack_3a8 < *(float *)((int)g_FLOAT_ARRAY_02701528 + iVar10)) {
          fStack_3a8 = *(float *)((int)g_FLOAT_ARRAY_02701528 + iVar10);
          iVar9 = iVar6;
        }
        iVar6 = iVar6 + 1;
        iVar10 = iVar10 + 4;
      } while (iVar6 < this_ptr->camera_count);
    }
    if (-1 < iVar9) {
      if ((this_ptr->selected_camera_index < 0) ||
         (1 < force_evaluation_mode || iVar9 != this_ptr->selected_camera_index && 0.0 < fStack_3a8)
         ) {
        this_ptr->last_switch_area_invalid = g_INT_0270f3d4;
        core_set_cpp_CDemonSet_setCameraView_FUN_00534890(this_ptr,iVar9);
        iStack_d0 = 1;
      }
    }
    g_INT_02125514 = 0;
  }
  return iStack_d0;
}
