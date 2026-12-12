// Name: core_setcolid.cpp_CDemonSet_processCollisionTypes_FUN_0053bc80
// Address: 0053bc80
// Address Range: [[0053bc80, 0053cac0]]
// Convention: __cdecl
// Signature: float __cdecl core_setcolid_cpp_CDemonSet_processCollisionTypes_FUN_0053bc80(CDemonSet *this_ptr,CVector3f *position,float radius)

#include "nocturne.h"

float __cdecl core_setcolid_cpp_CDemonSet_processCollisionTypes_FUN_0053bc80(CDemonSet *this_ptr,CVector3f *position,float radius)

{
  CDemonActor *pCVar1;
  int iVar2;
  CDemonActor *pCVar3;
  ECollisionType bounding_box_type;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  CKeyFramedModel *this_ptr_00;
  float fVar15;
  float *unaff_EBX;
  float *pfVar16;
  CDemonActor *unaff_EBP;
  uint corner_index;
  CBoundingBox3D *pCVar17;
  CBoundingBox3D *pCVar18;
  byte bVar19;
  float in_stack_00000014;
  int in_stack_0000001c;
  float afStackY_1148 [863];
  float afStack_3b0 [3];
  CVector3f CStack_3a4;
  CVector3f CStack_398;
  CVector3f CStack_38c;
  CVector3f CStack_380;
  CVector3f CStack_374;
  CVector3f CStack_368;
  CVector3f CStack_35c;
  CDemonTriangle CStack_350;
  CDemonTriangle CStack_318;
  CDemonTriangle CStack_2e0;
  CDemonTriangle CStack_2a8;
  CDemonTriangle CStack_270;
  byte auStack_238 [56];
  SCollisionInfo SStack_200;
  CBoundingBox3D CStack_1d8;
  CBoundingBox3D CStack_1c0;
  CBoundingBox3D local_1a8;
  CBoundingBox3D CStack_190;
  CBoundingBox3D CStack_178;
  float fStack_160;
  float afStack_15c [2];
  CVector3f CStack_154;
  CVector3f CStack_148;
  CVector3f CStack_13c;
  float fStack_130;
  float fStack_12c;
  float fStack_128;
  CVector3f CStack_124;
  CVector3f CStack_118;
  CVector3f CStack_10c;
  CVector3f CStack_100;
  float fStack_f4;
  byte local_f0 [12];
  float fStack_e4;
  float fStack_e0;
  CVector3f CStack_dc;
  float afStack_d0 [3];
  CVector3f CStack_c4;
  float fStack_b8;
  float afStack_b4 [2];
  CVector3f CStack_ac;
  CVector3f CStack_a0;
  float fStack_94;
  float fStack_90;
  float fStack_8c;
  CVector3f CStack_88;
  CVector3f aCStack_7c [2];
  float fStack_64;
  float afStack_60 [4];
  float fStack_50;
  CVector3f CStack_4c;
  float fStack_40;
  float afStack_3c [3];
  float *local_30;
  float afStack_2c [3];
  CDemonSet *local_20;
  CVector3f *local_1c;
  CDemonActor *local_18;
  float *local_14;
  
  bVar19 = 0;
  if (0.0 < radius) {
    local_14 = (float *)core_dtrace_cpp_CDemonRaytrace_cylinderGroundCheck_FUN_00474b90
                                  (&g_CDemonRaytraceInstance,position,radius,&this_ptr->ground_type,
                                   &this_ptr->collision_normal);
  }
  else {
    local_14 = (float *)core_dtrace_cpp_CDemonRaytrace_getGroundHeight_FUN_00474940
                                  (&g_CDemonRaytraceInstance,position,&this_ptr->ground_type,
                                   &this_ptr->collision_normal);
  }
  if (this_ptr->ground_type == 0) {
    this_ptr->ground_type = this_ptr->default_ground_type;
  }
  if ((CVector3f *)local_f0 != position) {
    local_f0._0_4_ = position->x;
    local_f0._4_4_ = position->y;
    local_f0._8_4_ = position->z;
  }
  local_f0._4_4_ = (float)local_f0._4_4_ + 2.0f;
  this_ptr->collision_actor = (CDemonActor *)0x0;
  this_ptr->collision_part_index = -1;
  this_ptr->collision_bone_index = -1;
  local_30 = local_14;
  if (-1 < this_ptr->ignore_list_count) {
    if (&local_1a8.min.y != (float *)local_f0) {
      local_1a8.min.y = (float)local_f0._0_4_;
      local_1a8.max.x = (float)local_f0._8_4_;
      local_1a8.min.z = (float)local_f0._4_4_;
    }
    local_1a8.min.y = local_1a8.min.y + radius;
    local_1a8.max.x = local_1a8.max.x + radius;
    CStack_1c0.max.y = CStack_1c0.max.y - radius;
    local_1a8.min.x = local_1a8.min.x - radius;
    if (&CStack_1c0.max.y != &local_1a8.min.y) {
      CStack_1c0.max.z = local_1a8.min.z;
      CStack_1c0.max.y = local_1a8.min.y;
      local_1a8.min.x = local_1a8.max.x;
    }
    CStack_1c0.max.z = CStack_1c0.max.z + -10.0f;
    core_setcolid_cpp_SCollisionInfo_ctor_FUN_0053ed80((SCollisionInfo *)(auStack_238 + 0x30));
    auStack_238._48_4_ = 0.0;
    afStack_2c[2] = 0.0;
    if (0 < this_ptr->collidable_actor_count) {
      local_1c = &this_ptr->collision_normal;
      local_20 = this_ptr;
      do {
        local_18 = local_20->collidable_actors[0];
        iVar2 = core_setcolid_cpp_CDemonSet_isActorIgnored_FUN_0053d770(this_ptr,local_18);
        pCVar1 = local_18;
        if (iVar2 == 0) {
          pCVar3 = (CSpike *)core_actor_cpp_castToClassHash_FUN_0040c840(local_18,g_CSpikeClassInfo.name_hash)
          ;
          if (pCVar3 == (CDemonActor *)0x0) {
            SStack_200.cylinder_top_y = (float)pCVar3;
            SStack_200.cylinder_radius = (float)pCVar3;
            bounding_box_type =
                 (*((pCVar1->vtable)._ub)->getCollisionType)
                           (pCVar1,(SCollisionInfo *)(auStack_238 + 0x30));
            if (bounding_box_type != COLLISION_TYPE_NONE) {
              core_actor_cpp_CDemonActor_getWorldBoundingBox_FUN_00408f00
                        (pCVar1,&SStack_200,bounding_box_type,&CStack_1c0);
              pCVar17 = &CStack_1c0;
              pCVar18 = &CStack_190;
              for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
                (pCVar18->min).x = (pCVar17->min).x;
                pCVar17 = (CBoundingBox3D *)((int)pCVar17 + ((uint)bVar19 * -2 + 1) * 4);
                pCVar18 = (CBoundingBox3D *)((int)pCVar18 + ((uint)bVar19 * -2 + 1) * 4);
              }
              iVar2 = core_box_cpp_CBoundingBox3D_doesBoxIntersect_FUN_0041e910
                                (&local_1a8,&CStack_190);
              if (iVar2 != 0) {
                if ((*(int *)((int)radius + 0x15f6f4) == 0) &&
                   (SStack_200.keyframed_model != (CKeyFramedModelInstance *)0x0)) {
                  this_ptr_00 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_004625a0
                                          (SStack_200.keyframed_model);
                  if (this_ptr_00->collision_triangle_list == (CDemonTriangle *)0x0) {
                    g_CurrentFilename = "..\\core\\setcolid.cpp";
                    g_CurrentLineNumber = 203;
                    core_main_c_displayErrorAndQuit_FUN_004e4330
                              ("info.keyFramedModelInstancePtr != NULL, but %s doesn't have exact collision");
                  }
                  fVar15 = afStack_2c[1];
                  fStack_b8 = (float)local_f0._8_4_ - (unaff_EBP->location).position.x;
                  afStack_b4[0] = fStack_e4 - (unaff_EBP->location).position.y;
                  afStack_b4[1] = fStack_e0 - (unaff_EBP->location).position.z;
                  CStack_10c.x = fStack_b8;
                  *(float *)((int)&CStack_10c + (uint)bVar19 * -8 + 4) =
                       afStack_b4[(uint)bVar19 * -2];
                  *(float *)((int)&CStack_10c + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
                       afStack_b4[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
                  local_20 = (CDemonSet *)(fVar15 - (unaff_EBP->location).position.y);
                  iVar2 = core_dmodel_cpp_CKeyFramedModel_getFloorHeight_FUN_00461ef0
                                    (this_ptr_00,0,&CStack_10c,in_stack_00000014,(float *)&local_20,
                                     &(unaff_EBP->orient).vec);
                  if (iVar2 != 0) {
                    *(CDemonActor **)((int)radius + 0x14d144) = unaff_EBP;
                    afStack_2c[1] = (float)local_20 + (unaff_EBP->location).position.y;
                    afStack_d0[0] = 0.0;
                    afStack_d0[2] = 0.0;
                    afStack_d0[1] = 1.0;
                    if (afStack_d0 != local_14) {
                      *local_14 = 0.0;
                      local_14[1] = 1.0;
                      local_14[2] = 0.0;
                    }
                  }
                }
                else if (bounding_box_type < COLLISION_TYPE_CYLINDER) {
                  if (bounding_box_type == COLLISION_TYPE_MESH) {
                    __arrinit(afStack_3b0,8,&g_CVectorTypeInfo);
                    pfVar16 = afStack_3b0;
                    (*((unaff_EBP->vtable)._ub)->getBoundingBox)(unaff_EBP,&CStack_1d8);
                    corner_index = 0;
                    pCVar17 = &CStack_1d8;
                    pCVar18 = &CStack_178;
                    for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
                      (pCVar18->min).x = (pCVar17->min).x;
                      pCVar17 = (CBoundingBox3D *)((int)pCVar17 + ((uint)bVar19 * -2 + 1) * 4);
                      pCVar18 = (CBoundingBox3D *)((int)pCVar18 + ((uint)bVar19 * -2 + 1) * 4);
                    }
                    do {
                      core_box_cpp_CBoundingBox3D_getCorner_FUN_0041d8b0
                                (&CStack_178,corner_index,&CStack_4c);
                      aCStack_7c[0].x = CStack_4c.x;
                      *(uint *)((int)aCStack_7c + (uint)bVar19 * -8 + 4) =
                           *(uint *)((int)&CStack_4c + (uint)bVar19 * -8 + 4);
                      *(uint *)((int)aCStack_7c + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
                           *(uint *)
                            ((int)&CStack_4c + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8);
                      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                                (unaff_EBP,aCStack_7c,&CStack_dc);
                      fStack_f4 = CStack_dc.x;
                      *(float *)(local_f0 + (uint)bVar19 * -8) = afStack_d0[(uint)bVar19 * -2 + -2];
                      *(float *)(local_f0 + ((uint)bVar19 * -2 + (uint)bVar19 * -2) * 4 + 4) =
                           afStack_d0[(uint)bVar19 * -2 + (uint)bVar19 * -2 + -1];
                      if (pfVar16 != &fStack_f4) {
                        *pfVar16 = fStack_f4;
                        pfVar16[1] = (float)local_f0._0_4_;
                        pfVar16[2] = (float)local_f0._4_4_;
                      }
                      corner_index = corner_index + 1;
                      pfVar16 = pfVar16 + 3;
                    } while ((int)corner_index < 8);
                    core_dtri_cpp_CDemonTriangle_buildCollision_FUN_00478a50
                              (&CStack_350,(CVector3f *)&stack0xfffffc48,&CStack_380,&CStack_368);
                    iVar2 = core_dtri_cpp_rayTriangleFloorTest_FUN_004795c0
                                      (&CStack_350,(CVector3f *)(local_f0 + 8),in_stack_00000014,
                                       afStack_2c + 1);
                    core_dtri_cpp_CDemonTriangle_buildCollision_FUN_00478a50
                              (&CStack_350,(CVector3f *)&stack0xfffffc48,&CStack_368,&CStack_398);
                    iVar4 = core_dtri_cpp_rayTriangleFloorTest_FUN_004795c0
                                      (&CStack_350,(CVector3f *)(local_f0 + 8),in_stack_00000014,
                                       afStack_2c + 1);
                    if (iVar2 != 0 || iVar4 != 0) {
                      afStack_15c[0] = -CStack_350.normal.y;
                      afStack_15c[1] = -CStack_350.normal.z;
                      fStack_160 = -CStack_350.normal.x;
                      CStack_124.x = -CStack_350.normal.x;
                      *(float *)((int)&CStack_13c + ((uint)bVar19 * -2 + 6) * 4 + 4) =
                           afStack_15c[(uint)bVar19 * -2];
                      *(float *)((int)&CStack_13c +
                                ((uint)bVar19 * -2 + (uint)bVar19 * -2 + 7) * 4 + 4) =
                           afStack_15c[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
                      if (&CStack_c4 != &CStack_124) {
                        CStack_c4.x = CStack_124.x;
                        CStack_c4.y = CStack_124.y;
                        CStack_c4.z = CStack_124.z;
                      }
                    }
                    core_dtri_cpp_CDemonTriangle_buildCollision_FUN_00478a50
                              (&CStack_270,&CStack_3a4,&CStack_38c,&CStack_35c);
                    iVar5 = core_dtri_cpp_rayTriangleFloorTest_FUN_004795c0
                                      (&CStack_270,(CVector3f *)(local_f0 + 8),in_stack_00000014,
                                       afStack_2c + 1);
                    core_dtri_cpp_CDemonTriangle_buildCollision_FUN_00478a50
                              (&CStack_270,&CStack_3a4,&CStack_35c,&CStack_374);
                    iVar6 = core_dtri_cpp_rayTriangleFloorTest_FUN_004795c0
                                      (&CStack_270,(CVector3f *)(local_f0 + 8),in_stack_00000014,
                                       afStack_2c + 1);
                    if (iVar5 != 0 || iVar6 != 0) {
                      fStack_12c = -CStack_270.normal.y;
                      fStack_128 = -CStack_270.normal.z;
                      fStack_130 = -CStack_270.normal.x;
                      CStack_118.x = -CStack_270.normal.x;
                      *(uint *)((int)&CStack_13c + ((uint)bVar19 * -2 + 9) * 4 + 4) =
                           *(uint *)((int)&CStack_13c + ((uint)bVar19 * -2 + 3) * 4 + 4);
                      *(uint *)
                       ((int)&CStack_13c + ((uint)bVar19 * -2 + (uint)bVar19 * -2 + 10) * 4 + 4) =
                           *(uint *)
                            ((int)&CStack_13c + ((uint)bVar19 * -2 + (uint)bVar19 * -2 + 4) * 4 + 4)
                      ;
                      if (&CStack_c4 != &CStack_118) {
                        CStack_c4.x = CStack_118.x;
                        CStack_c4.y = CStack_118.y;
                        CStack_c4.z = CStack_118.z;
                      }
                    }
                    core_dtri_cpp_CDemonTriangle_buildCollision_FUN_00478a50
                              ((CDemonTriangle *)auStack_238,(CVector3f *)&stack0xfffffc48,
                               &CStack_3a4,&CStack_374);
                    iVar7 = core_dtri_cpp_rayTriangleFloorTest_FUN_004795c0
                                      ((CDemonTriangle *)auStack_238,(CVector3f *)(local_f0 + 8),
                                       in_stack_00000014,afStack_2c + 1);
                    core_dtri_cpp_CDemonTriangle_buildCollision_FUN_00478a50
                              ((CDemonTriangle *)auStack_238,(CVector3f *)&stack0xfffffc48,
                               &CStack_374,&CStack_380);
                    iVar8 = core_dtri_cpp_rayTriangleFloorTest_FUN_004795c0
                                      ((CDemonTriangle *)auStack_238,(CVector3f *)(local_f0 + 8),
                                       in_stack_00000014,afStack_2c + 1);
                    if (iVar7 != 0 || iVar8 != 0) {
                      afStack_60[0] = -(float)auStack_238._40_4_;
                      afStack_60[1] = -(float)auStack_238._44_4_;
                      fStack_64 = -(float)auStack_238._36_4_;
                      CStack_a0.x = -(float)auStack_238._36_4_;
                      *(float *)((int)&CStack_a0 + (uint)bVar19 * -8 + 4) =
                           afStack_60[(uint)bVar19 * -2];
                      *(float *)((int)&CStack_a0 +
                                ((uint)bVar19 * -2 + (uint)bVar19 * -2 + 1) * 4 + 4) =
                           afStack_60[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
                      if (&CStack_c4 != &CStack_a0) {
                        CStack_c4.x = CStack_a0.x;
                        CStack_c4.y = CStack_a0.y;
                        CStack_c4.z = CStack_a0.z;
                      }
                    }
                    core_dtri_cpp_CDemonTriangle_buildCollision_FUN_00478a50
                              (&CStack_2a8,&CStack_398,&CStack_368,&CStack_35c);
                    iVar9 = core_dtri_cpp_rayTriangleFloorTest_FUN_004795c0
                                      (&CStack_2a8,(CVector3f *)(local_f0 + 8),in_stack_00000014,
                                       afStack_2c + 1);
                    core_dtri_cpp_CDemonTriangle_buildCollision_FUN_00478a50
                              (&CStack_2a8,&CStack_398,&CStack_35c,&CStack_38c);
                    iVar10 = core_dtri_cpp_rayTriangleFloorTest_FUN_004795c0
                                       (&CStack_2a8,(CVector3f *)(local_f0 + 8),in_stack_00000014,
                                        afStack_2c + 1);
                    if (iVar9 != 0 || iVar10 != 0) {
                      afStack_3c[0] = -CStack_2a8.normal.y;
                      afStack_3c[1] = -CStack_2a8.normal.z;
                      fStack_40 = -CStack_2a8.normal.x;
                      CStack_100.x = -CStack_2a8.normal.x;
                      *(float *)((int)&CStack_100 + (uint)bVar19 * -8 + 4) =
                           afStack_3c[(uint)bVar19 * -2];
                      *(float *)((int)&CStack_100 +
                                ((uint)bVar19 * -2 + (uint)bVar19 * -2 + 1) * 4 + 4) =
                           afStack_3c[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 1];
                      if (&CStack_c4 != &CStack_100) {
                        CStack_c4.x = CStack_100.x;
                        CStack_c4.y = CStack_100.y;
                        CStack_c4.z = CStack_100.z;
                      }
                    }
                    core_dtri_cpp_CDemonTriangle_buildCollision_FUN_00478a50
                              (&CStack_2e0,(CVector3f *)&stack0xfffffc48,&CStack_398,&CStack_38c);
                    iVar11 = core_dtri_cpp_rayTriangleFloorTest_FUN_004795c0
                                       (&CStack_2e0,(CVector3f *)(local_f0 + 8),in_stack_00000014,
                                        afStack_2c + 1);
                    core_dtri_cpp_CDemonTriangle_buildCollision_FUN_00478a50
                              (&CStack_2e0,(CVector3f *)&stack0xfffffc48,&CStack_38c,&CStack_3a4);
                    iVar12 = core_dtri_cpp_rayTriangleFloorTest_FUN_004795c0
                                       (&CStack_2e0,(CVector3f *)(local_f0 + 8),in_stack_00000014,
                                        afStack_2c + 1);
                    if (iVar11 != 0 || iVar12 != 0) {
                      afStack_60[3] = -CStack_2e0.normal.y;
                      fStack_50 = -CStack_2e0.normal.z;
                      afStack_60[2] = -CStack_2e0.normal.x;
                      CStack_13c.x = -CStack_2e0.normal.x;
                      *(float *)((int)&CStack_13c + (uint)bVar19 * -8 + 4) =
                           afStack_60[(uint)bVar19 * -2 + 3];
                      *(float *)((int)&CStack_13c +
                                ((uint)bVar19 * -2 + (uint)bVar19 * -2 + 1) * 4 + 4) =
                           afStack_60[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4];
                      if (&CStack_c4 != &CStack_13c) {
                        CStack_c4.x = CStack_13c.x;
                        CStack_c4.y = CStack_13c.y;
                        CStack_c4.z = CStack_13c.z;
                      }
                    }
                    core_dtri_cpp_CDemonTriangle_buildCollision_FUN_00478a50
                              (&CStack_318,&CStack_380,&CStack_374,&CStack_35c);
                    iVar13 = core_dtri_cpp_rayTriangleFloorTest_FUN_004795c0
                                       (&CStack_318,(CVector3f *)(local_f0 + 8),in_stack_00000014,
                                        afStack_2c + 1);
                    core_dtri_cpp_CDemonTriangle_buildCollision_FUN_00478a50
                              (&CStack_318,&CStack_380,&CStack_35c,&CStack_368);
                    iVar14 = core_dtri_cpp_rayTriangleFloorTest_FUN_004795c0
                                       (&CStack_318,(CVector3f *)(local_f0 + 8),in_stack_00000014,
                                        afStack_2c + 1);
                    if (iVar13 != 0 || iVar14 != 0) {
                      fStack_90 = -CStack_318.normal.y;
                      fStack_8c = -CStack_318.normal.z;
                      fStack_94 = -CStack_318.normal.x;
                      CStack_154.x = -CStack_318.normal.x;
                      afStack_15c[(uint)bVar19 * -2 + 3] =
                           *(float *)((int)&CStack_a0 + ((uint)bVar19 * -2 + 3) * 4 + 4);
                      afStack_15c[(uint)bVar19 * -2 + (uint)bVar19 * -2 + 4] =
                           *(float *)((int)&CStack_a0 +
                                     ((uint)bVar19 * -2 + (uint)bVar19 * -2 + 4) * 4 + 4);
                      if (&CStack_c4 != (CVector3f *)(afStack_15c + 2)) {
                        CStack_c4.x = CStack_154.x;
                        CStack_c4.y = CStack_154.y;
                        CStack_c4.z = CStack_154.z;
                      }
                    }
                    if ((((((iVar2 != 0 || iVar4 != 0) || (iVar5 != 0 || iVar6 != 0)) ||
                          (iVar7 != 0 || iVar8 != 0)) || (iVar9 != 0 || iVar10 != 0)) ||
                        (iVar11 != 0 || iVar12 != 0)) || (iVar13 != 0 || iVar14 != 0)) {
                      *(CDemonActor **)((int)radius + 0x14d144) = unaff_EBP;
                      core_actor_cpp_CDemonActor_transformVector_FUN_00408b00
                                (unaff_EBP,&CStack_c4,&CStack_ac);
                      pfVar16 = local_14;
                      afStack_3c[2] = CStack_ac.x;
                      (&local_30)[(uint)bVar19 * -2] =
                           *(float **)((int)&CStack_ac + (uint)bVar19 * -8 + 4);
                      afStack_2c[(uint)bVar19 * -2 + (uint)bVar19 * -2] =
                           *(float *)((int)&CStack_ac + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8);
                      if (afStack_3c + 2 != pfVar16) {
                        *pfVar16 = afStack_3c[2];
                        pfVar16[1] = (float)local_30;
                        pfVar16[2] = afStack_2c[0];
                      }
                    }
                  }
                  else {
LAB_0053ca6d:
                    g_CurrentFilename = "..\\core\\setcolid.cpp";
                    g_CurrentLineNumber = 299;
                    core_main_c_displayErrorAndQuit_FUN_004e4330("Invalid collision type!");
                  }
                }
                else if (COLLISION_TYPE_CYLINDER < bounding_box_type) {
                  if (bounding_box_type != COLLISION_TYPE_CUSTOM) goto LAB_0053ca6d;
                  core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                            (unaff_EBP,(CVector3f *)(local_f0 + 8),&CStack_88);
                  CStack_148.x = CStack_88.x;
                  *(uint *)((int)&CStack_148 + (uint)bVar19 * -8 + 4) =
                       *(uint *)((int)aCStack_7c + (uint)bVar19 * -8 + -8);
                  *(uint *)((int)&CStack_148 + (uint)bVar19 * -8 + (uint)bVar19 * -8 + 8) =
                       *(uint *)((int)aCStack_7c + (uint)bVar19 * -8 + (uint)bVar19 * -8 + -4)
                  ;
                  afStack_2c[2] = afStack_2c[1] - (unaff_EBP->location).position.y;
                  iVar2 = (*((unaff_EBP->vtable)._ub)->customGetFloorHeight)
                                    (unaff_EBP,&CStack_148,in_stack_00000014,afStack_2c + 2);
                  if (iVar2 != 0) {
                    *(CDemonActor **)(in_stack_0000001c + 0x14d144) = unaff_EBP;
                    local_18 = (CDemonActor *)((float)local_14 + (unaff_EBP->location).position.y);
                    afStack_60[0] = 0.0;
                    afStack_60[2] = 0.0;
                    afStack_60[1] = 1.0;
                    if (afStack_60 != unaff_EBX) {
                      *unaff_EBX = 0.0;
                      unaff_EBX[1] = 1.0;
                      unaff_EBX[2] = 0.0;
                    }
                  }
                }
              }
            }
          }
        }
        local_20 = (CDemonSet *)local_20->cameras;
        afStack_2c[2] = (float)((int)afStack_2c[2] + 1);
      } while ((int)afStack_2c[2] < this_ptr->collidable_actor_count);
    }
    pCVar1 = this_ptr->collision_actor;
    if (pCVar1 != (CDemonActor *)0x0) {
      fVar15 = (float)(*((pCVar1->vtable)._ub)->getGroundType)(pCVar1);
      position[0x1bc19].z = fVar15;
      return afStack_2c[0];
    }
  }
  return (float)local_30;
}
