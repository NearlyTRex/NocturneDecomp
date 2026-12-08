// Name: core_setdir.cpp_CDemonSet_evaluateVirtualDirector_FUN_00538d10
// Address: 00538d10
// Address Range: [[00538d10, 0053981d]]
// Convention: __cdecl
// Signature: int __cdecl core_setdir_cpp_CDemonSet_evaluateVirtualDirector_FUN_00538d10(CDemonSet *this_ptr,CDemonActor *actor,int force_evaluation_mode)

#include "nocturne.h"

int __cdecl core_setdir_cpp_CDemonSet_evaluateVirtualDirector_FUN_00538d10(CDemonSet *this_ptr,CDemonActor *actor,int force_evaluation_mode)

{
  CDemonActor *this_ptr_00;
  float fVar1;
  float fVar2;
  CDemonRenderer *this_ptr_01;
  SMRGLPrimitiveQuad *pSVar3;
  SMRGLPrimitiveQuad *pSVar4;
  int iVar5;
  float fVar6;
  int iVar7;
  C3DSCamera *this_ptr_02;
  CZThumb *this_ptr_03;
  CBoundingBox3D *pCVar8;
  uint *puVar9;
  int iVar10;
  float *pfVar11;
  CBoundingBox3D *pCVar12;
  byte bVar13;
  double dVar14;
  float afStackY_1108 [948];
  CVector3f *pCVar15;
  float fStack_220;
  CVector3i CStack_21c;
  int aiStack_210 [22];
  int iStack_1b8;
  int iStack_1b4;
  CBoundingBox3D CStack_1b0;
  CBoundingBox3D local_194;
  CBoundingBox3D CStack_17c;
  CBoundingBox3D local_164;
  byte auStack_14c [24];
  float fStack_134;
  float fStack_130;
  float fStack_12c;
  float fStack_128;
  float fStack_124;
  CVector3f CStack_120;
  float fStack_114;
  float afStack_110 [4];
  float fStack_100;
  float fStack_fc;
  byte auStack_f8 [12];
  float afStack_ec [2];
  CVector3f CStack_e4;
  float fStack_d8;
  float afStack_d4 [2];
  CVector3f CStack_cc;
  float fStack_bc;
  float afStack_b8 [4];
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  float fStack_94;
  float fStack_90;
  float fStack_8c;
  float fStack_88;
  float fStack_7c;
  int iStack_70;
  int iStack_6c;
  int iStack_60;
  int local_5c;
  int local_58;
  uint local_54;
  float fStack_50;
  float fStack_4c;
  C3DSCamera *pCStack_48;
  float fStack_44;
  int iStack_40;
  CLocation *pCStack_38;
  float *pfStack_34;
  int iStack_30;
  CVector3f *pCStack_2c;
  CVector3i *pCStack_24;
  float fStack_20;
  float fStack_1c;
  int iStack_18;
  
  bVar13 = 0;
  local_54 = 0;
  if (actor == (CDemonActor *)0x0) {
    if (this_ptr->selected_camera_index < 0) {
      core_set_cpp_CDemonSet_setCameraView_FUN_0052ddf0(this_ptr,0);
    }
    return 1;
  }
  if (this_ptr->selected_camera_index < 0) {
    force_evaluation_mode = 1;
  }
  else if (1 < force_evaluation_mode) goto LAB_00538d7f;
  if (0.0 < this_ptr->camera_switch_cooldown) {
    fVar6 = this_ptr->camera_switch_cooldown - g_CGamePtr->delta_time_float;
    this_ptr->camera_switch_cooldown = fVar6;
    if (0.0 < fVar6) {
      if ((-1 < this_ptr->pending_camera_index) &&
         (this_ptr->pending_camera_index != this_ptr->selected_camera_index)) {
        core_set_cpp_CDemonSet_setCameraView_FUN_0052ddf0(this_ptr,this_ptr->pending_camera_index);
        return 1;
      }
      return 0;
    }
    force_evaluation_mode = 1;
  }
LAB_00538d7f:
  this_ptr_01 = g_CDemonRenderer_PTR_0060b280;
  this_ptr->camera_switch_cooldown = 0.0;
  local_5c = g_INT_01c37788;
  g_INT_01c37788 = 0;
  local_58 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046b960(this_ptr_01);
  engine_drender_cpp_CDemonRenderer_setShadowPass_FUN_0046b940(g_CDemonRenderer_PTR_0060b280,0);
  (*((actor->vtable)._ub)->getBoundingBox)(actor,&local_194);
  pCVar8 = &local_194;
  pCVar12 = &local_164;
  for (iVar7 = 6; iVar7 != 0; iVar7 = iVar7 + -1) {
    (pCVar12->min).x = (pCVar8->min).x;
    pCVar8 = (CBoundingBox3D *)((int)pCVar8 + ((uint)bVar13 * -2 + 1) * 4);
    pCVar12 = (CBoundingBox3D *)((int)pCVar12 + ((uint)bVar13 * -2 + 1) * 4);
  }
  pCStack_38 = (CLocation *)&CStack_21c.y;
  pCStack_24 = (CVector3i *)0x0;
  do {
    core_box_cpp_CBoundingBox3D_getCorner_FUN_0041a600
              (&local_164,(uint)pCStack_24,(CVector3f *)auStack_f8);
    fStack_98 = (float)auStack_f8._0_4_;
    afStack_b8[(uint)bVar13 * -2 + 9] = *(float *)(auStack_f8 + (uint)bVar13 * -8 + 4);
    afStack_b8[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 10] =
         afStack_ec[(uint)bVar13 * -2 + (uint)bVar13 * -2 + -1];
    *(int *)pCStack_38 = (int)ROUND(fStack_98 * 256.0f);
    *(int *)((int)pCStack_38 + 4) = (int)ROUND(fStack_94 * 256.0f);
    *(int *)((int)pCStack_38 + 8) = (int)ROUND(fStack_90 * 256.0f);
    pCStack_24 = (CVector3i *)((int)&pCStack_24->x + 1);
    pCStack_38 = (CLocation *)((int)pCStack_38 + 0xc);
  } while ((int)pCStack_24 < 8);
  afStack_b8[2] = local_164.min.x + local_164.max.x;
  afStack_b8[3] = local_164.min.y + local_164.max.y;
  fStack_a8 = local_164.min.z + local_164.max.z;
  afStack_110[3] = local_164.min.x + local_164.max.x;
  afStack_110[(uint)bVar13 * -2 + 4] = afStack_b8[(uint)bVar13 * -2 + 3];
  afStack_110[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 5] =
       afStack_b8[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 4];
  fStack_bc = afStack_110[3] * 0.5f;
  afStack_b8[0] = fStack_100 * 0.5f;
  afStack_b8[1] = fStack_fc * 0.5f;
  fStack_a4 = afStack_110[3] * 0.5f;
  afStack_b8[(uint)bVar13 * -2 + 6] = afStack_b8[(uint)bVar13 * -2];
  afStack_b8[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 7] =
       afStack_b8[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 1];
  iStack_1b8 = (int)ROUND(fStack_a4 * 256.0f);
  iStack_1b4 = (int)ROUND(fStack_a0 * 256.0f);
  CStack_1b0.min.x = (float)(int)ROUND(fStack_9c * 256.0f);
  pSVar3 = g_BoundingBoxQuadTemplates;
  do {
    iVar7 = pSVar3->vertices[0].vertex_index;
    pSVar4 = pSVar3 + 1;
    (pSVar3->base).surface_normal.D.i =
         (pSVar3->base).surface_normal.B.i * aiStack_210[iVar7 * 3 + -1] +
         (pSVar3->base).surface_normal.A.i * aiStack_210[iVar7 * 3 + -2] +
         (pSVar3->base).surface_normal.C.i * aiStack_210[iVar7 * 3];
    pSVar3 = pSVar4;
  } while (pSVar4 != (SMRGLPrimitiveQuad *)&DAT_0061bb2c);
  if (force_evaluation_mode == 0) {
    iStack_18 = this_ptr->camera_count * 10;
    dVar14 = round
                       ((double)((float)iStack_18 * g_CGamePtr->delta_time_float));
    iStack_70 = (int)ROUND(dVar14);
    if (iStack_70 < 3) {
      iStack_70 = 3;
    }
    if (this_ptr->camera_count < iStack_70) {
      iStack_70 = this_ptr->camera_count;
    }
    fVar6 = this_ptr->previous_best_camera_timer - g_CGamePtr->delta_time_float;
    this_ptr->previous_best_camera_timer = fVar6;
    if (fVar6 <= 0.0) {
      this_ptr->previous_best_camera_index = -1;
      this_ptr->previous_best_camera_timer = 0.0;
    }
  }
  else {
    iStack_6c = this_ptr->camera_count;
    this_ptr->previous_best_camera_index = -1;
    g_INT_02093938 = 0;
    this_ptr->previous_best_camera_timer = 0.0;
  }
  (*((actor->vtable)._ub)->getBoundingBox)(actor,&CStack_1b0);
  pCVar8 = &CStack_1b0;
  pfVar11 = (float *)(auStack_14c + 0x14);
  for (iVar7 = 6; iVar7 != 0; iVar7 = iVar7 + -1) {
    *pfVar11 = (pCVar8->min).x;
    pCVar8 = (CBoundingBox3D *)((int)pCVar8 + ((uint)bVar13 * -2 + 1) * 4);
    pfVar11 = pfVar11 + (uint)bVar13 * -2 + 1;
  }
  fStack_1c = core_box_cpp_CBoundingBox3D_getMaximumBound_FUN_0041b6b0
                        ((CBoundingBox3D *)(auStack_14c + 0x14));
  fVar6 = fStack_1c * (float)1.5;
  pCVar15 = &CStack_e4;
  puVar9 = (uint *)((int)actor + (uint)bVar13 * -8 + 0x24);
  CStack_e4.x = (actor->location).position.x;
  *(uint *)((int)&CStack_e4 + (uint)bVar13 * -8 + 4) = *puVar9;
  *(uint *)((int)&CStack_e4 + (uint)bVar13 * -8 + (uint)bVar13 * -8 + 8) =
       puVar9[(uint)bVar13 * -2 + 1];
  CStack_e4.y = CStack_e4.y + 3.0f;
  fStack_4c = fVar6 + 1.0;
  iVar7 = core_setdir_cpp_CDemonSet_findVdirBoxAtPosition_FUN_0053a760(this_ptr,pCVar15);
  fStack_90 = (float)auStack_14c._20_4_ + fStack_12c;
  fStack_8c = fStack_134 + fStack_128;
  fStack_88 = fStack_130 + fStack_124;
  fStack_114 = (float)auStack_14c._20_4_ + fStack_12c;
  afStack_110[(uint)bVar13 * -2] = afStack_b8[(uint)bVar13 * -2 + 0xb];
  afStack_110[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 1] =
       afStack_b8[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 0xc];
  iStack_40 = iVar7;
  pCVar15 = (CVector3f *)(auStack_f8 + 8);
  fStack_d8 = fStack_114 * 0.5f;
  afStack_d4[0] = afStack_110[0] * 0.5f;
  afStack_d4[1] = afStack_110[1] * 0.5f;
  auStack_f8._8_4_ = fStack_114 * 0.5f;
  afStack_ec[(uint)bVar13 * -2] = afStack_d4[(uint)bVar13 * -2];
  afStack_ec[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 1] =
       afStack_d4[(uint)bVar13 * -2 + (uint)bVar13 * -2 + 1];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70(actor,pCVar15,&CStack_cc);
  CStack_120.x = CStack_cc.x;
  *(uint *)((int)&CStack_120 + (uint)bVar13 * -8 + 4) =
       *(uint *)((int)&CStack_cc + (uint)bVar13 * -8 + 4);
  *(uint *)((int)&CStack_120 + (uint)bVar13 * -8 + (uint)bVar13 * -8 + 8) =
       *(uint *)((int)&CStack_cc + (uint)bVar13 * -8 + (uint)bVar13 * -8 + 8);
  if (&CStack_e4 != &CStack_120) {
    CStack_e4.x = CStack_120.x;
    CStack_e4.y = CStack_120.y;
    CStack_e4.z = CStack_120.z;
  }
  if (iStack_40 != g_INT_0209393c) {
    iStack_70 = this_ptr->camera_count;
    force_evaluation_mode = 1;
    this_ptr->previous_best_camera_index = -1;
    g_INT_02093938 = 0;
    this_ptr->previous_best_camera_timer = 0.0;
  }
  iVar7 = g_INT_006141bc;
  g_INT_0209393c = iStack_40;
  g_VDIsActorAreaInvalid = (int)(iStack_40 == -1);
  if (g_ZBufferScanlineArrayBackup[0] != (uint *)0x0) {
    g_CurrentFilename = "..\\core\\setdir.cpp";
    g_CurrentLineNumber = 103;
    core_main_c_displayErrorAndQuit_FUN_004e4500("saveZBufferTable - already saved!");
  }
  if (0 < iVar7) {
    iVar10 = 0;
    do {
      iVar5 = iVar10 + 4;
      *(uint *)((int)g_ZBufferScanlineArrayBackup + iVar10) =
           *(uint *)((int)g_ZBufferScanlineArray + iVar10);
      iVar10 = iVar5;
    } while (iVar5 < iVar7 * 4);
  }
  fStack_50 = 100.0f * 100.0f;
  g_VDNearbyActorCount = 0;
  pCStack_38 = &actor->location;
  pfStack_34 = (float *)0x0;
  for (iStack_30 = 0; iStack_30 < g_CDemonSetPtr->actor_count; iStack_30 = iStack_30 + 4) {
    this_ptr_00 = *(CDemonActor **)((int)pfStack_34 + (int)(g_CDemonSetPtr->cameras + 0xcb0) + 0xa4)
    ;
    iVar7 = (*((this_ptr_00->vtable)._ub)->getBlockVirtualDirectorFlag)(this_ptr_00);
    if (((iVar7 != 0) && (this_ptr_00 != actor)) &&
       (fVar6 = (this_ptr_00->location).position.x - *pfStack_34,
       fVar2 = (this_ptr_00->location).position.y - pfStack_34[1],
       fVar1 = (this_ptr_00->location).position.z - pfStack_34[2],
       fVar1 * fVar1 + fVar2 * fVar2 + fVar6 * fVar6 <= fStack_4c)) {
      g_VDNearbyActorPointers[g_VDNearbyActorCount] = this_ptr_00;
      (*((this_ptr_00->vtable)._ub)->getBoundingBox)(this_ptr_00,(CBoundingBox3D *)auStack_14c);
      iVar7 = g_VDNearbyActorCount;
      pfVar11 = (float *)auStack_14c;
      pCVar8 = &CStack_17c;
      for (iVar10 = 6; iVar10 != 0; iVar10 = iVar10 + -1) {
        (pCVar8->min).x = *pfVar11;
        pfVar11 = pfVar11 + (uint)bVar13 * -2 + 1;
        pCVar8 = (CBoundingBox3D *)((int)pCVar8 + ((uint)bVar13 * -2 + 1) * 4);
      }
      if (g_VDNearbyActorBoundingBoxes + g_VDNearbyActorCount != &CStack_17c) {
        g_VDNearbyActorBoundingBoxes[g_VDNearbyActorCount].min.x = CStack_17c.min.x;
        g_VDNearbyActorBoundingBoxes[iVar7].min.y = CStack_17c.min.y;
        g_VDNearbyActorBoundingBoxes[iVar7].min.z = CStack_17c.min.z;
      }
      if (&g_VDNearbyActorBoundingBoxes[iVar7].max != &CStack_17c.max) {
        g_VDNearbyActorBoundingBoxes[iVar7].max.x = CStack_17c.max.x;
        g_VDNearbyActorBoundingBoxes[iVar7].max.y = CStack_17c.max.y;
        g_VDNearbyActorBoundingBoxes[iVar7].max.z = CStack_17c.max.z;
      }
      g_VDNearbyActorCount = g_VDNearbyActorCount + 1;
    }
    pCStack_2c = (CVector3f *)((int)pCStack_2c + 1);
  }
  pCStack_2c = &(actor->location).position;
  fStack_44 = 200.0f * 200.0f;
  pCStack_48 = this_ptr->cameras;
  while ((iVar10 = g_INT_02093938, iVar7 = g_INT_006141bc, 0 < iStack_70 &&
         (g_INT_02093938 < this_ptr->camera_count))) {
    if (iStack_40 == this_ptr->cameras[g_INT_02093938].vdir_zone) {
      this_ptr_02 = pCStack_48 + g_INT_02093938;
      pCStack_24 = &CStack_21c;
      if (this_ptr_02->enabled == 0) {
        fVar6 = 0.0;
        fVar1 = fVar6;
      }
      else {
        fVar6 = (this_ptr_02->position).x - pCStack_2c->x;
        fVar2 = (this_ptr_02->position).y - pCStack_2c->y;
        fVar1 = (this_ptr_02->position).z - pCStack_2c->z;
        if (fVar1 * fVar1 + fVar2 * fVar2 + fVar6 * fVar6 <= fStack_44) {
          iVar7 = core_setutil_cpp_C3DSCamera_testSphereInFrustum_FUN_0053ae20
                            (this_ptr_02,pCStack_2c,fStack_4c);
          fVar6 = 0.0;
          fVar1 = fVar6;
          if (iVar7 != 0) {
            this_ptr_03 = g_CZThumbPool + iVar10 * 6;
            if (this_ptr_02->is_panning == 0) {
              fVar6 = core_setdir_cpp_CZThumb_calculateActorVisibility_FUN_005386e0
                                (this_ptr_03,actor,&CStack_21c,&g_BoundingBoxQuadTemplates[0].base,1
                                );
              fVar1 = fVar6;
              fStack_20 = fVar6;
              fStack_1c = fVar6;
            }
            else {
              fStack_20 = 0.0;
              do {
                fStack_1c = core_setdir_cpp_CZThumb_calculateActorVisibility_FUN_005386e0
                                      (this_ptr_03,actor,pCStack_24,
                                       &g_BoundingBoxQuadTemplates[0].base,0);
                fVar6 = fStack_1c + fStack_20;
                this_ptr_03 = this_ptr_03 + 1;
                fVar1 = fVar6;
                fStack_20 = fVar6;
              } while (this_ptr_03 != g_CZThumbPool + iVar10 * 6 + 6);
            }
          }
        }
        else {
          fStack_7c = 0.0;
          fVar6 = fStack_7c;
          fVar1 = fStack_7c;
        }
      }
    }
    else {
      fVar6 = -99999.9;
      fVar1 = fStack_7c;
    }
    fStack_7c = fVar1;
    if ((force_evaluation_mode == 0) && (0.0 < fVar6)) {
      if (g_INT_02093938 == this_ptr->selected_camera_index) {
        fVar6 = fVar6 * (float)3;
      }
      if (g_INT_02093938 == this_ptr->previous_best_camera_index) {
        fVar6 = fVar6 * (float)0.20000000000000001;
      }
    }
    iStack_70 = iStack_70 + -1;
    g_FLOAT_ARRAY_0209394c[g_INT_02093938] = fVar6;
    g_INT_02093938 = g_INT_02093938 + 1;
  }
  if (g_ZBufferScanlineArrayBackup[0] == (uint *)0x0) {
    g_CurrentFilename = "..\\core\\setdir.cpp";
    g_CurrentLineNumber = 112;
    core_main_c_displayErrorAndQuit_FUN_004e4500("saveZBufferTable - not saved!");
  }
  if (0 < iVar7) {
    iVar10 = 0;
    do {
      iVar5 = iVar10 + 4;
      *(uint *)((int)g_ZBufferScanlineArray + iVar10) =
           *(uint *)((int)g_ZBufferScanlineArrayBackup + iVar10);
      iVar10 = iVar5;
    } while (iVar5 < iVar7 * 4);
  }
  g_ZBufferScanlineArrayBackup[0] = (uint *)0x0;
  engine_drender_cpp_CDemonRenderer_setShadowPass_FUN_0046b940
            (g_CDemonRenderer_PTR_0060b280,local_5c);
  g_INT_01c37788 = iStack_60;
  if (this_ptr->camera_count <= g_INT_02093938) {
    iVar7 = -1;
    fStack_220 = -1.0;
    iVar10 = 0;
    if (0 < this_ptr->camera_count) {
      iVar5 = 0;
      do {
        if (fStack_220 < *(float *)((int)g_FLOAT_ARRAY_0209394c + iVar5)) {
          fStack_220 = *(float *)((int)g_FLOAT_ARRAY_0209394c + iVar5);
          iVar7 = iVar10;
        }
        iVar10 = iVar10 + 1;
        iVar5 = iVar5 + 4;
      } while (iVar10 < this_ptr->camera_count);
    }
    if (-1 < iVar7) {
      if ((this_ptr->selected_camera_index < 0) ||
         (1 < force_evaluation_mode || iVar7 != this_ptr->selected_camera_index && 0.0 < fStack_220)
         ) {
        this_ptr->last_switch_area_invalid = g_VDIsActorAreaInvalid;
        core_set_cpp_CDemonSet_setCameraView_FUN_0052ddf0(this_ptr,iVar7);
        local_58 = 1;
      }
    }
    g_INT_02093938 = 0;
  }
  return local_58;
}
