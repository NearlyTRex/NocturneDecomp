// Name: core_box.cpp_CBox_processPhysics_FUN_0041e350
// Address: 0041e350
// Address Range: [[0041e350, 0041fe86]]
// Convention: __cdecl
// Signature: void __cdecl core_box_cpp_CBox_processPhysics_FUN_0041e350(CBox *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_box_cpp_CBox_processPhysics_FUN_0041e350(CBox *this_ptr,float delta_time)

{
  float *pfVar1;
  SScrape *pSVar2;
  float fVar8;
  float fVar9;
  float fVar10;
  int iVar11;
  float fVar12;
  CVector3f *pCVar8;
  CVector3f *pCVar9;
  CVector3f *pCVar14;
  CVector3f *pCVar16;
  int iVar10;
  SScrape *pSVar11;
  SScrape *pSVar12;
  CBox *pCVar13;
  float *pfVar14;
  CBox *pCVar17;
  CMatrix3x3f *pCVar15;
  int iVar18;
  int iVar16;
  byte bVar17;
  CMatrix3x3f local_420;
  float local_3f8;
  float local_3f4;
  float local_3f0;
  float local_3ec;
  float local_3e8;
  float local_3e4;
  float local_3e0;
  float local_3dc;
  float local_3d8;
  float local_3d0 [8];
  float local_3b0;
  float local_3ac;
  float local_3a8;
  float local_3a4;
  float local_3a0;
  float local_39c;
  float local_398;
  float local_394;
  float local_390;
  float local_38c;
  float local_388;
  float local_384;
  float local_380;
  float local_37c;
  float local_378;
  float local_374;
  float local_370;
  float local_36c;
  float local_368;
  float local_364;
  float local_360;
  float local_35c;
  float local_358;
  float local_354;
  float local_350;
  float local_34c;
  float local_348;
  float fStack_344;
  float fStack_340;
  float fStack_33c;
  float fStack_338;
  float fStack_334;
  float fStack_330;
  float fStack_32c;
  float fStack_328;
  float fStack_324;
  float fStack_320;
  float fStack_31c;
  float fStack_318;
  float fStack_308;
  float fStack_304;
  float fStack_300;
  float fStack_2f0;
  float fStack_2ec;
  float fStack_2e8;
  float fStack_2e4;
  float fStack_2e0;
  float fStack_2dc;
  float fStack_2d8;
  float fStack_2d4;
  float fStack_2d0;
  float fStack_2b4;
  float fStack_2b0;
  float fStack_2ac;
  float fStack_2a8;
  float fStack_2a4;
  float fStack_2a0;
  float fStack_29c;
  float fStack_298;
  float fStack_294;
  float fStack_290;
  float fStack_28c;
  float fStack_288;
  float fStack_278;
  float fStack_274;
  float fStack_270;
  float fStack_26c;
  float fStack_268;
  float fStack_264;
  float fStack_260;
  float fStack_25c;
  float fStack_258;
  float fStack_254;
  float fStack_250;
  float fStack_24c;
  float fStack_248;
  float fStack_244;
  float fStack_240;
  float fStack_23c;
  float fStack_238;
  float fStack_234;
  float fStack_224;
  float fStack_220;
  float fStack_21c;
  float fStack_200;
  float fStack_1fc;
  float fStack_1f8;
  float fStack_1e8;
  float fStack_1e4;
  float fStack_1e0;
  float fStack_1dc;
  float fStack_1d8;
  float fStack_1d4;
  float fStack_1d0;
  float fStack_1cc;
  float fStack_1c8;
  float fStack_1ac;
  float fStack_1a8;
  float fStack_1a4;
  float fStack_1a0;
  float fStack_19c;
  float fStack_198;
  float fStack_194;
  float fStack_190;
  float fStack_18c;
  float fStack_17c;
  float fStack_178;
  float fStack_174;
  float fStack_158;
  float fStack_154;
  float fStack_150;
  float fStack_14c;
  float fStack_148;
  float fStack_144;
  float fStack_140;
  float fStack_13c;
  float fStack_138;
  float fStack_134;
  float fStack_130;
  float fStack_12c;
  float fStack_128;
  float fStack_124;
  float fStack_120;
  float fStack_11c;
  float fStack_118;
  float fStack_114;
  float fStack_110;
  float fStack_10c;
  float fStack_108;
  float fStack_104;
  float fStack_100;
  float fStack_fc;
  float local_ec;
  float local_e8;
  float local_e4;
  float local_e0;
  float local_dc;
  float local_d8;
  float local_d4;
  float local_d0;
  float local_cc;
  float local_c8;
  float local_c4;
  float local_c0;
  float local_bc;
  float local_b8;
  float local_b4;
  float local_b0;
  float local_ac;
  float local_a8;
  float local_a4;
  float local_a0;
  float local_9c;
  float local_98;
  float local_94;
  float local_90;
  CVector3f local_8c;
  float local_80;
  float local_7c;
  float local_78;
  CVector3f *local_6c;
  float local_68;
  float local_64;
  float local_60;
  float local_5c;
  float local_58;
  SScrape *local_50;
  float local_4c;
  float local_48;
  CMatrix3x3f *local_44;
  SScrape *local_40;
  int local_3c;
  SScrape *local_38;
  int local_34;
  float local_30;
  float local_2c;
  SScrape *local_28;
  float local_24;
  float local_20;
  int local_1c;
  float local_18;
  float fVar1;
  float fVar3;
  float fVar2;
  float fVar5;
  float fVar4;
  float fVar7;
  float fVar6;
  
  bVar17 = 0;
  if (this_ptr->is_valid != 0) {
    if ((CBox *)&stack0xfffffef0 != this_ptr) {
      fStack_110 = (this_ptr->position).x;
      fStack_10c = (this_ptr->position).y;
      fStack_108 = (this_ptr->position).z;
    }
    if ((CBox *)&stack0xfffffcbc != this_ptr) {
      fStack_344 = (this_ptr->position).x;
      fStack_340 = (this_ptr->position).y;
      fStack_33c = (this_ptr->position).z;
    }
    fStack_10c = fStack_10c + 1.0;
    fStack_340 = fStack_340 + -100.0f;
    fVar12 = core_dtrace_cpp_CDemonRaytrace_rayVoxelIntersection_FUN_00495b70
                       (&g_CDemonRaytraceInstance,(CVector3f *)&stack0xfffffef0,
                        (CVector3f *)&stack0xfffffcbc,(CVector3f *)&stack0xfffffe0c,(int *)0x0);
    if ((fVar12 <= 0.0) || (1.0 <= fVar12)) {
      this_ptr->ground_height = -9999.0;
    }
    else {
      this_ptr->ground_height = (fStack_340 - fStack_10c) * fVar12 + fStack_10c;
    }
    pCVar14 = &this_ptr->scrape_points[0].transformed_position;
    pCVar16 = &this_ptr->scrape_points[0].previous_position;
    do {
      if (pCVar16 != pCVar14) {
        pCVar16->x = pCVar14->x;
        pCVar16->y = pCVar14->y;
        pCVar16->z = pCVar14->z;
      }
      pCVar14 = (CVector3f *)((int)(pCVar14 + 4) + 4);
      pCVar16 = (CVector3f *)((int)(pCVar16 + 4) + 4);
    } while (pCVar14 != (CVector3f *)&this_ptr[1].position.y);
    fStack_318 = 0.0;
    fStack_320 = 0.0;
    fStack_31c = -this_ptr->mass * (float)32;
    pCVar8 = core_dirmat_cpp_CMatrix3x3f_transformVectorTranspose_FUN_00472030
                       (&this_ptr->rotation_matrix,(CVector3f *)&stack0xfffffd04,
                        (CVector3f *)&stack0xfffffce0);
    pCVar14 = &this_ptr->linear_momentum;
    pCVar14->x = pCVar8->x + pCVar14->x;
    (this_ptr->linear_momentum).y = pCVar8->y + (this_ptr->linear_momentum).y;
    pfVar1 = &this_ptr->mass;
    (this_ptr->linear_momentum).z = pCVar8->z + (this_ptr->linear_momentum).z;
    fStack_2e4 = pCVar14->x / *pfVar1;
    fStack_2e0 = (this_ptr->linear_momentum).y / *pfVar1;
    fStack_2dc = (this_ptr->linear_momentum).z / *pfVar1;
    if (&this_ptr->linear_velocity_temp != (CVector3f *)&stack0xfffffd1c) {
      (this_ptr->linear_velocity_temp).x = fStack_2e4;
      (this_ptr->linear_velocity_temp).y = fStack_2e0;
      (this_ptr->linear_velocity_temp).z = fStack_2dc;
    }
    fVar1 = (this_ptr->angular_momentum).y;
    fVar2 = (this_ptr->moment_of_inertia).y;
    fVar3 = (this_ptr->angular_momentum).z;
    fVar4 = (this_ptr->moment_of_inertia).z;
    (this_ptr->angular_velocity_temp).x =
         (this_ptr->angular_momentum).x / (this_ptr->moment_of_inertia).x;
    (this_ptr->angular_velocity_temp).y = fVar1 / fVar2;
    (this_ptr->angular_velocity_temp).z = fVar3 / fVar4;
    (this_ptr->linear_momentum).z = 0.0;
    (this_ptr->linear_momentum).y = (this_ptr->linear_momentum).z;
    (this_ptr->linear_momentum).x = (this_ptr->linear_momentum).y;
    (this_ptr->angular_momentum).z = 0.0;
    (this_ptr->angular_momentum).y = (this_ptr->angular_momentum).z;
    (this_ptr->angular_momentum).x = (this_ptr->angular_momentum).y;
    pCVar9 = core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_00471fd0
                       (&this_ptr->rotation_matrix,(CVector3f *)&stack0xfffffd40,
                        &this_ptr->linear_velocity_temp);
    fStack_29c = pCVar9->x * delta_time;
    fStack_298 = pCVar9->y * delta_time;
    fStack_294 = delta_time * pCVar9->z;
    pCVar14 = &this_ptr->linear_velocity;
    pCVar14->x = pCVar14->x + fStack_29c;
    (this_ptr->linear_velocity).y = (this_ptr->linear_velocity).y + fStack_298;
    (this_ptr->linear_velocity).z = (this_ptr->linear_velocity).z + fStack_294;
    pCVar14 = core_dirmat_cpp_CMatrix3x3f_transformVectorTranspose_FUN_00472030
                        (&this_ptr->rotation_matrix,(CVector3f *)&stack0xfffffd7c,pCVar14);
    if (&this_ptr->linear_velocity_local != pCVar14) {
      (this_ptr->linear_velocity_local).x = pCVar14->x;
      (this_ptr->linear_velocity_local).y = pCVar14->y;
      (this_ptr->linear_velocity_local).z = pCVar14->z;
    }
    fStack_32c = (this_ptr->angular_velocity_temp).x * delta_time;
    fStack_328 = (this_ptr->angular_velocity_temp).y * delta_time;
    fStack_324 = delta_time * (this_ptr->angular_velocity_temp).z;
    pCVar14 = &this_ptr->angular_velocity;
    pCVar14->x = pCVar14->x + fStack_32c;
    fVar12 = (this_ptr->angular_velocity).y + fStack_328;
    (this_ptr->angular_velocity).y = fVar12;
    fVar8 = (this_ptr->angular_velocity).z + fStack_324;
    (this_ptr->angular_velocity).z = fVar8;
    fVar12 = SQRT(fVar8 * (this_ptr->angular_velocity).z +
                  pCVar14->x * pCVar14->x + fVar12 * (this_ptr->angular_velocity).y);
    if ((float)25.132741228 < fVar12) {
      fVar12 = (float)25.132741228 / fVar12;
      pCVar14->x = pCVar14->x * fVar12;
      (this_ptr->angular_velocity).y = (this_ptr->angular_velocity).y * fVar12;
      (this_ptr->angular_velocity).z = (this_ptr->angular_velocity).z * fVar12;
    }
    fStack_248 = (this_ptr->linear_velocity).x * delta_time;
    fStack_244 = (this_ptr->linear_velocity).y * delta_time;
    fStack_240 = (this_ptr->linear_velocity).z * delta_time;
    (this_ptr->position).x = (this_ptr->position).x + fStack_248;
    (this_ptr->position).y = (this_ptr->position).y + fStack_244;
    (this_ptr->position).z = (this_ptr->position).z + fStack_240;
    fStack_17c = (this_ptr->angular_velocity).x * delta_time;
    fStack_178 = (this_ptr->angular_velocity).y * delta_time;
    fStack_174 = (this_ptr->angular_velocity).z * delta_time;
    core_dirmat_cpp_CMatrix3x3f_buildRotationMatrix_FUN_00471d30
              (&local_420,(CVector3f *)&stack0xfffffe84);
    local_3f8 = (this_ptr->rotation_matrix).m[0].z * local_420.m[2].x +
                (this_ptr->rotation_matrix).m[0].x * local_420.m[0].x +
                (this_ptr->rotation_matrix).m[0].y * local_420.m[1].x;
    local_3f4 = (this_ptr->rotation_matrix).m[0].z * local_420.m[2].y +
                (this_ptr->rotation_matrix).m[0].y * local_420.m[1].y +
                (this_ptr->rotation_matrix).m[0].x * local_420.m[0].y;
    local_3f0 = (this_ptr->rotation_matrix).m[0].z * local_420.m[2].z +
                (this_ptr->rotation_matrix).m[0].y * local_420.m[1].z +
                (this_ptr->rotation_matrix).m[0].x * local_420.m[0].z;
    local_3ec = (this_ptr->rotation_matrix).m[1].z * local_420.m[2].x +
                (this_ptr->rotation_matrix).m[1].x * local_420.m[0].x +
                (this_ptr->rotation_matrix).m[1].y * local_420.m[1].x;
    local_3e8 = (this_ptr->rotation_matrix).m[1].z * local_420.m[2].y +
                (this_ptr->rotation_matrix).m[1].y * local_420.m[1].y +
                (this_ptr->rotation_matrix).m[1].x * local_420.m[0].y;
    local_3e4 = (this_ptr->rotation_matrix).m[1].z * local_420.m[2].z +
                (this_ptr->rotation_matrix).m[1].y * local_420.m[1].z +
                (this_ptr->rotation_matrix).m[1].x * local_420.m[0].z;
    local_3e0 = (this_ptr->rotation_matrix).m[2].z * local_420.m[2].x +
                (this_ptr->rotation_matrix).m[2].x * local_420.m[0].x +
                (this_ptr->rotation_matrix).m[2].y * local_420.m[1].x;
    local_3dc = (this_ptr->rotation_matrix).m[2].z * local_420.m[2].y +
                (this_ptr->rotation_matrix).m[2].y * local_420.m[1].y +
                (this_ptr->rotation_matrix).m[2].x * local_420.m[0].y;
    local_3d8 = (this_ptr->rotation_matrix).m[2].z * local_420.m[2].z +
                (this_ptr->rotation_matrix).m[2].y * local_420.m[1].z +
                (this_ptr->rotation_matrix).m[2].x * local_420.m[0].z;
    pfVar14 = &local_3f8;
    pCVar15 = &this_ptr->rotation_matrix;
    for (iVar10 = 10; iVar10 != 0; iVar10 = iVar10 + -1) {
      pCVar15 = (CMatrix3x3f *)((int)pCVar15 + (uint)bVar17 * -8 + 4);
      pfVar14 = pfVar14 + (uint)bVar17 * -2 + 1;
      pCVar15->m[0].x = *pfVar14;
      pfVar14 = pfVar14;
      pCVar15 = pCVar15;
    }
    pCVar14 = core_dirmat_cpp_CMatrix3x3f_getEulerAngles_FUN_00472160
                        (&this_ptr->rotation_matrix,(CVector3f *)&stack0xfffffe90);
    if (&this_ptr->orientation != pCVar14) {
      (this_ptr->orientation).x = pCVar14->x;
      (this_ptr->orientation).y = pCVar14->y;
      (this_ptr->orientation).z = pCVar14->z;
    }
    iVar18 = 0;
    if (0 < this_ptr->scrape_point_count) {
      pCVar14 = &this_ptr->scrape_points[0].transformed_position;
      do {
        pCVar16 = core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_00471fd0
                            (&this_ptr->rotation_matrix,(CVector3f *)&stack0xfffffdf4,
                             &this_ptr->scrape_points[iVar18].local_position);
        local_e0 = (this_ptr->position).x + pCVar16->x;
        local_dc = (this_ptr->position).y + pCVar16->y;
        local_d8 = (this_ptr->position).z + pCVar16->z;
        if (pCVar14 != (CVector3f *)&local_e0) {
          pCVar14->x = local_e0;
          pCVar14->y = local_dc;
          pCVar14->z = local_d8;
        }
        iVar18 = iVar18 + 1;
        pCVar14 = (CVector3f *)((int)(pCVar14 + 4) + 4);
      } while (iVar18 < this_ptr->scrape_point_count);
    }
    pSVar2 = this_ptr->scrape_points;
    local_20 = 0.0;
    local_6c = &this_ptr->scrape_points[0].previous_position;
    local_1c = 0;
    pCVar14 = &this_ptr->scrape_points[0].transformed_position;
    pCVar17 = this_ptr;
    local_28 = pSVar2;
    if (0 < this_ptr->scrape_point_count) {
      do {
        if (this_ptr->ground_height <= pCVar17->scrape_points[0].transformed_position.y) {
          fVar12 = pCVar14->x - local_6c->x;
          fVar8 = pCVar14->y - local_6c->y;
          fVar9 = pCVar14->z - local_6c->z;
          if ((float)0.01 <
              SQRT(fVar9 * fVar9 + fVar12 * fVar12 + fVar8 * fVar8)) {
            fVar12 = core_dtrace_cpp_CDemonRaytrace_rayVoxelIntersection_FUN_00495b70
                               (&g_CDemonRaytraceInstance,local_6c,pCVar14,
                                &local_28->raytrace_normal,(int *)0x0);
            pCVar17->scrape_points[0].raytrace_intersection = fVar12;
            fVar12 = pCVar17->scrape_points[0].raytrace_intersection;
            if ((0.0 < fVar12) && (fVar12 < 1.0)) {
              local_3d0[local_1c] = local_20;
              local_1c = local_1c + 1;
            }
          }
        }
        else {
          if (pCVar14 != local_6c) {
            local_6c->x = pCVar14->x;
            local_6c->y = pCVar14->y;
            local_6c->z = pCVar14->z;
          }
          fVar12 = pCVar17->scrape_points[0].transformed_position.y;
          pCVar17->scrape_points[0].previous_position.y =
               this_ptr->ground_height + (float)0.5;
          fVar8 = pCVar17->scrape_points[0].previous_position.y;
          fVar9 = this_ptr->ground_height;
          fVar10 = pCVar17->scrape_points[0].previous_position.y;
          pCVar17->scrape_points[0].raytrace_normal.x = 0.0;
          pCVar17->scrape_points[0].raytrace_normal.y = 1.0;
          pCVar17->scrape_points[0].raytrace_normal.z = 0.0;
          pCVar17->scrape_points[0].raytrace_intersection = (fVar9 - fVar10) / (fVar12 - fVar8);
          local_3d0[local_1c] = local_20;
          local_1c = local_1c + 1;
        }
        pCVar14 = (CVector3f *)&pCVar14[4].y;
        local_6c = (CVector3f *)&local_6c[4].y;
        local_20 = (float)((int)local_20 + 1);
        pCVar17 = (CBox *)&(pCVar17->rotation_matrix).m[2].y;
        local_28 = local_28 + 1;
      } while ((int)local_20 < this_ptr->scrape_point_count);
    }
    fVar12 = local_3d0[0];
    if (local_1c == 1) {
      fStack_1dc = pSVar2[(int)local_3d0[0]].transformed_position.x -
                   pSVar2[(int)local_3d0[0]].previous_position.x;
      fStack_1d8 = pSVar2[(int)local_3d0[0]].transformed_position.y -
                   pSVar2[(int)local_3d0[0]].previous_position.y;
      fStack_1d4 = pSVar2[(int)local_3d0[0]].transformed_position.z -
                   pSVar2[(int)local_3d0[0]].previous_position.z;
      fStack_198 = (1.0 - this_ptr->scrape_points[(int)local_3d0[0]].raytrace_intersection) *
                   (float)1.01;
      fStack_1a0 = fStack_1dc * fStack_198;
      fStack_19c = fStack_1d8 * fStack_198;
      fStack_198 = fStack_1d4 * fStack_198;
      (this_ptr->position).x = (this_ptr->position).x - fStack_1a0;
      (this_ptr->position).y = (this_ptr->position).y - fStack_19c;
      (this_ptr->position).z = (this_ptr->position).z - fStack_198;
      core_dirmat_cpp_CMatrix3x3f_transformVectorTranspose_FUN_00472030
                (&this_ptr->rotation_matrix,(CVector3f *)&stack0xfffffe6c,
                 &pSVar2[(int)local_3d0[0]].raytrace_normal);
      pCVar14 = &this_ptr->linear_velocity_local;
      local_374 = pCVar14->x;
      local_370 = (this_ptr->linear_velocity_local).y;
      local_36c = (this_ptr->linear_velocity_local).z;
      fStack_fc = (fStack_18c * (this_ptr->linear_velocity_local).z +
                  fStack_194 * pCVar14->x + fStack_190 * (this_ptr->linear_velocity_local).y) *
                  2.0f;
      fStack_104 = fStack_194 * fStack_fc;
      fStack_100 = fStack_190 * fStack_fc;
      fStack_fc = fStack_18c * fStack_fc;
      fStack_1e8 = fStack_104 - pCVar14->x;
      fStack_1e4 = fStack_100 - (this_ptr->linear_velocity_local).y;
      fStack_1e0 = fStack_fc - (this_ptr->linear_velocity_local).z;
      if (&stack0xfffffec0 != &stack0xfffffe18) {
        fStack_140 = fStack_1e8;
        fStack_13c = fStack_1e4;
        fStack_138 = fStack_1e0;
      }
      fStack_140 = fStack_140 * -1.0f * 0.5f;
      fStack_13c = fStack_13c * -1.0f * 0.5f;
      fStack_138 = fStack_138 * -1.0f * 0.5f;
      pfVar1 = &this_ptr->mass;
      local_bc = fStack_140 - (this_ptr->linear_velocity_local).x;
      local_b8 = fStack_13c - (this_ptr->linear_velocity_local).y;
      local_b4 = fStack_138 - (this_ptr->linear_velocity_local).z;
      fStack_14c = local_bc * *pfVar1;
      fStack_148 = local_b8 * *pfVar1;
      fStack_144 = local_b4 * *pfVar1;
      fStack_300 = 1.0 / delta_time;
      fStack_308 = fStack_14c * fStack_300;
      fStack_304 = fStack_148 * fStack_300;
      fStack_300 = fStack_144 * fStack_300;
      (this_ptr->linear_momentum).x = (this_ptr->linear_momentum).x + fStack_308;
      (this_ptr->linear_momentum).y = (this_ptr->linear_momentum).y + fStack_304;
      (this_ptr->linear_momentum).z = (this_ptr->linear_momentum).z + fStack_300;
      (this_ptr->angular_velocity).z = 0.0;
      (this_ptr->angular_velocity).y = (this_ptr->angular_velocity).z;
      (this_ptr->angular_velocity).x = (this_ptr->angular_velocity).y;
      pSVar11 = this_ptr->scrape_points + (int)fVar12;
      fStack_11c = (pSVar11->local_position).y * fStack_300 -
                   (pSVar11->local_position).z * fStack_304;
      fStack_118 = (pSVar11->local_position).z * fStack_308 -
                   (pSVar11->local_position).x * fStack_300;
      local_b0 = fStack_11c * 0.1f;
      fStack_114 = (pSVar11->local_position).x * fStack_304 -
                   (pSVar11->local_position).y * fStack_308;
      local_ac = fStack_118 * 0.1f;
      local_a8 = fStack_114 * 0.1f;
      (this_ptr->angular_momentum).x = (this_ptr->angular_momentum).x + local_b0;
      (this_ptr->angular_momentum).y = (this_ptr->angular_momentum).y + local_ac;
      (this_ptr->angular_momentum).z = (this_ptr->angular_momentum).z + local_a8;
      fVar12 = (pSVar11->local_position).x;
      fVar8 = (pSVar11->local_position).y;
      fVar9 = (pSVar11->local_position).z;
      local_8c.x = 0.0;
      local_8c.z = 0.0;
      local_8c.y = this_ptr->mass * (float)32;
      pCVar14 = core_dirmat_cpp_CMatrix3x3f_transformVectorTranspose_FUN_00472030
                          (&this_ptr->rotation_matrix,(CVector3f *)&stack0xfffffe78,&local_8c);
      if (&local_8c != pCVar14) {
        local_8c.x = pCVar14->x;
        local_8c.y = pCVar14->y;
        local_8c.z = pCVar14->z;
      }
      local_350 = fVar8 * local_8c.z - fVar9 * local_8c.y;
      local_34c = fVar9 * local_8c.x - fVar12 * local_8c.z;
      local_348 = fVar12 * local_8c.y - fVar8 * local_8c.x;
      (this_ptr->angular_momentum).x = (this_ptr->angular_momentum).x + local_350;
      (this_ptr->angular_momentum).y = (this_ptr->angular_momentum).y + local_34c;
      (this_ptr->angular_momentum).z = (this_ptr->angular_momentum).z + local_348;
    }
    if (local_1c == 2) {
      fStack_23c = this_ptr->scrape_points[(int)local_3d0[0]].transformed_position.x -
                   this_ptr->scrape_points[(int)local_3d0[0]].previous_position.x;
      fStack_238 = this_ptr->scrape_points[(int)local_3d0[0]].transformed_position.y -
                   this_ptr->scrape_points[(int)local_3d0[0]].previous_position.y;
      fStack_234 = this_ptr->scrape_points[(int)local_3d0[0]].transformed_position.z -
                   this_ptr->scrape_points[(int)local_3d0[0]].previous_position.z;
      fStack_1a4 = (1.0 - this_ptr->scrape_points[(int)local_3d0[0]].raytrace_intersection) *
                   (float)-1.01;
      fStack_1ac = fStack_23c * fStack_1a4;
      fStack_1a8 = fStack_238 * fStack_1a4;
      fStack_1a4 = fStack_234 * fStack_1a4;
      fStack_26c = this_ptr->scrape_points[(int)local_3d0[1]].transformed_position.x -
                   this_ptr->scrape_points[(int)local_3d0[1]].previous_position.x;
      fStack_268 = this_ptr->scrape_points[(int)local_3d0[1]].transformed_position.y -
                   this_ptr->scrape_points[(int)local_3d0[1]].previous_position.y;
      fStack_264 = this_ptr->scrape_points[(int)local_3d0[1]].transformed_position.z -
                   this_ptr->scrape_points[(int)local_3d0[1]].previous_position.z;
      fVar12 = (1.0 - this_ptr->scrape_points[(int)local_3d0[1]].raytrace_intersection) *
               (float)-1.01;
      local_a0 = fStack_268 * fVar12;
      local_a4 = fStack_26c * fVar12;
      local_9c = fStack_264 * fVar12;
      if (SQRT(fStack_1a4 * fStack_1a4 + fStack_1ac * fStack_1ac + fStack_1a8 * fStack_1a8) <=
          SQRT(local_9c * local_9c + local_a4 * local_a4 + local_a0 * local_a0)) {
        (this_ptr->position).x = (this_ptr->position).x + local_a4;
        pCVar14 = (CVector3f *)&stack0xffffff08;
        (this_ptr->position).y = (this_ptr->position).y + local_a0;
        fVar12 = (this_ptr->position).z + local_9c;
        fVar8 = local_3d0[1];
      }
      else {
        (this_ptr->position).x = (this_ptr->position).x + fStack_1ac;
        pCVar14 = (CVector3f *)&stack0xfffffe3c;
        (this_ptr->position).y = (this_ptr->position).y + fStack_1a8;
        fVar12 = (this_ptr->position).z + fStack_1a4;
        fVar8 = local_3d0[0];
      }
      (this_ptr->position).z = fVar12;
      pCVar14 = core_dirmat_cpp_CMatrix3x3f_transformVectorTranspose_FUN_00472030
                          (&this_ptr->rotation_matrix,pCVar14,
                           &this_ptr->scrape_points[(int)fVar8].raytrace_normal);
      if ((CVector3f *)&stack0xfffffcc8 != pCVar14) {
        fStack_338 = pCVar14->x;
        fStack_334 = pCVar14->y;
        fStack_330 = pCVar14->z;
      }
      pCVar14 = &this_ptr->linear_velocity_local;
      local_368 = pCVar14->x;
      local_364 = (this_ptr->linear_velocity_local).y;
      local_360 = (this_ptr->linear_velocity_local).z;
      fStack_2d0 = (fStack_330 * (this_ptr->linear_velocity_local).z +
                   fStack_338 * pCVar14->x + fStack_334 * (this_ptr->linear_velocity_local).y) *
                   2.0f;
      fStack_2d8 = fStack_338 * fStack_2d0;
      fStack_2d4 = fStack_334 * fStack_2d0;
      fStack_2d0 = fStack_330 * fStack_2d0;
      local_d4 = fStack_2d8 - pCVar14->x;
      local_d0 = fStack_2d4 - (this_ptr->linear_velocity_local).y;
      local_cc = fStack_2d0 - (this_ptr->linear_velocity_local).z;
      if (&stack0xfffffe30 != &local_d4) {
        fStack_1d0 = local_d4;
        fStack_1cc = local_d0;
        fStack_1c8 = local_cc;
      }
      fStack_1d0 = fStack_1d0 * -1.0f * 0.25f;
      fStack_1cc = fStack_1cc * -1.0f * 0.25f;
      fStack_1c8 = fStack_1c8 * -1.0f * 0.25f;
      pfVar1 = &this_ptr->mass;
      fStack_260 = fStack_1d0 - (this_ptr->linear_velocity_local).x;
      fStack_25c = fStack_1cc - (this_ptr->linear_velocity_local).y;
      fStack_258 = fStack_1c8 - (this_ptr->linear_velocity_local).z;
      local_c8 = fStack_260 * *pfVar1;
      local_c4 = fStack_25c * *pfVar1;
      local_c0 = fStack_258 * *pfVar1;
      fStack_12c = 1.0 / delta_time;
      fStack_134 = local_c8 * fStack_12c;
      fStack_130 = local_c4 * fStack_12c;
      fStack_12c = local_c0 * fStack_12c;
      (this_ptr->linear_momentum).x = (this_ptr->linear_momentum).x + fStack_134;
      (this_ptr->linear_momentum).y = (this_ptr->linear_momentum).y + fStack_130;
      (this_ptr->linear_momentum).z = (this_ptr->linear_momentum).z + fStack_12c;
      (this_ptr->angular_velocity).z = 0.0;
      (this_ptr->angular_velocity).y = (this_ptr->angular_velocity).z;
      (this_ptr->angular_velocity).x = (this_ptr->angular_velocity).y;
      pSVar2 = this_ptr->scrape_points + (int)local_3d0[0];
      fStack_200 = (pSVar2->local_position).y * fStack_12c - (pSVar2->local_position).z * fStack_130
      ;
      fStack_1fc = (pSVar2->local_position).z * fStack_134 - (pSVar2->local_position).x * fStack_12c
      ;
      fVar12 = fStack_1fc * 0.1f;
      fStack_1f8 = (pSVar2->local_position).x * fStack_130 - (pSVar2->local_position).y * fStack_134
      ;
      fVar8 = fStack_1f8 * 0.1f;
      pCVar14 = &this_ptr->angular_momentum;
      pCVar14->x = pCVar14->x + fStack_200 * 0.1f;
      (this_ptr->angular_momentum).y = (this_ptr->angular_momentum).y + fVar12;
      pSVar12 = this_ptr->scrape_points + (int)local_3d0[1];
      (this_ptr->angular_momentum).z = (this_ptr->angular_momentum).z + fVar8;
      local_35c = (pSVar12->local_position).y * fStack_12c -
                  (pSVar12->local_position).z * fStack_130;
      local_358 = (pSVar12->local_position).z * fStack_134 -
                  (pSVar12->local_position).x * fStack_12c;
      local_354 = (pSVar12->local_position).x * fStack_130 -
                  (pSVar12->local_position).y * fStack_134;
      fVar12 = local_358 * 0.1f;
      fVar8 = local_354 * 0.1f;
      pCVar14->x = pCVar14->x + local_35c * 0.1f;
      (this_ptr->angular_momentum).y = (this_ptr->angular_momentum).y + fVar12;
      (this_ptr->angular_momentum).z = (this_ptr->angular_momentum).z + fVar8;
      fStack_290 = (pSVar2->local_position).x;
      fStack_28c = (pSVar2->local_position).y;
      fStack_288 = (pSVar2->local_position).z;
      local_ec = (pSVar12->local_position).x;
      local_e8 = (pSVar12->local_position).y;
      local_e4 = (pSVar12->local_position).z;
      fStack_2f0 = 0.0;
      fStack_2e8 = 0.0;
      fStack_2ec = this_ptr->mass * (float)32;
      pCVar14 = core_dirmat_cpp_CMatrix3x3f_transformVectorTranspose_FUN_00472030
                          (&this_ptr->rotation_matrix,(CVector3f *)&stack0xfffffd34,
                           (CVector3f *)&stack0xfffffd10);
      fStack_24c = 0.5f;
      if ((CVector3f *)&stack0xfffffd10 != pCVar14) {
        fStack_2f0 = pCVar14->x;
        fStack_2ec = pCVar14->y;
        fStack_2e8 = pCVar14->z;
      }
      local_98 = fStack_2f0 * 0.5f;
      local_94 = fStack_2ec * 0.5f;
      local_90 = fStack_2e8 * 0.5f;
      pCVar14 = &this_ptr->angular_momentum;
      fStack_128 = fStack_28c * local_90 - fStack_288 * local_94;
      fStack_124 = fStack_288 * local_98 - fStack_290 * local_90;
      fStack_120 = fStack_290 * local_94 - fStack_28c * local_98;
      pCVar14->x = pCVar14->x + fStack_128;
      (this_ptr->angular_momentum).y = (this_ptr->angular_momentum).y + fStack_124;
      (this_ptr->angular_momentum).z = (this_ptr->angular_momentum).z + fStack_120;
      fStack_254 = fStack_2f0 * fStack_24c;
      fStack_250 = fStack_2ec * fStack_24c;
      fStack_24c = fStack_2e8 * fStack_24c;
      fStack_224 = local_e8 * fStack_24c - local_e4 * fStack_250;
      fStack_220 = local_e4 * fStack_254 - local_ec * fStack_24c;
      fStack_21c = local_ec * fStack_250 - local_e8 * fStack_254;
      pCVar14->x = pCVar14->x + fStack_224;
      (this_ptr->angular_momentum).y = (this_ptr->angular_momentum).y + fStack_220;
      (this_ptr->angular_momentum).z = (this_ptr->angular_momentum).z + fStack_21c;
    }
    if (2 < local_1c) {
      iVar18 = 0;
      local_3c = 0;
      local_30 = 0.0;
      if (0 < local_1c * 4) {
        do {
          iVar11 = *(int *)((int)local_3d0 + iVar18);
          fStack_150 = (1.0 - this_ptr->scrape_points[iVar11].raytrace_intersection) *
                       (float)-1.01;
          fStack_154 = (this_ptr->scrape_points[iVar11].transformed_position.y -
                       this_ptr->scrape_points[iVar11].previous_position.y) * fStack_150;
          fStack_158 = (this_ptr->scrape_points[iVar11].transformed_position.x -
                       this_ptr->scrape_points[iVar11].previous_position.x) * fStack_150;
          fStack_150 = (this_ptr->scrape_points[iVar11].transformed_position.z -
                       this_ptr->scrape_points[iVar11].previous_position.z) * fStack_150;
          fVar12 = SQRT(fStack_150 * fStack_150 + fStack_158 * fStack_158 + fStack_154 * fStack_154)
          ;
          if ((local_30 < fVar12) &&
             (local_3c = iVar11, local_30 = fVar12, &local_380 != &stack0xfffffea8)) {
            local_380 = fStack_158;
            local_37c = fStack_154;
            local_378 = fStack_150;
          }
          iVar18 = iVar18 + 4;
        } while (iVar18 < local_1c * 4);
      }
      (this_ptr->position).x = (this_ptr->position).x + local_380;
      (this_ptr->position).y = (this_ptr->position).y + local_37c;
      pCVar14 = &this_ptr->linear_velocity_local;
      (this_ptr->position).z = (this_ptr->position).z + local_378;
      fStack_2b4 = pCVar14->x;
      fStack_2b0 = (this_ptr->linear_velocity_local).y;
      fStack_2ac = (this_ptr->linear_velocity_local).z;
      core_dirmat_cpp_CMatrix3x3f_transformVectorTranspose_FUN_00472030
                (&this_ptr->rotation_matrix,(CVector3f *)&stack0xfffffd88,
                 &this_ptr->scrape_points[local_3c].raytrace_normal);
      fVar12 = (fStack_270 * (this_ptr->linear_velocity_local).z +
               fStack_278 * pCVar14->x + fStack_274 * (this_ptr->linear_velocity_local).y) *
               2.0f;
      if (&stack0xfffffd58 != (float *)&stack0xfffffde8) {
        fStack_2a8 = fStack_278 * fVar12 - pCVar14->x;
        fStack_2a4 = fStack_274 * fVar12 - (this_ptr->linear_velocity_local).y;
        fStack_2a0 = fStack_270 * fVar12 - (this_ptr->linear_velocity_local).z;
      }
      fVar7 = fStack_2a4 * -1.0f * 0.2f;
      fVar6 = fStack_2a0 * -1.0f * 0.2f;
      pfVar1 = &this_ptr->mass;
      fVar12 = (this_ptr->linear_velocity_local).y;
      fVar8 = (this_ptr->linear_velocity_local).z;
      fVar9 = *pfVar1;
      fVar10 = *pfVar1;
      fVar5 = 1.0 / delta_time;
      (this_ptr->linear_momentum).x =
           (this_ptr->linear_momentum).x +
           (fStack_2a8 * -1.0f * 0.2f -
           (this_ptr->linear_velocity_local).x) * *pfVar1 * fVar5;
      (this_ptr->linear_momentum).y =
           (this_ptr->linear_momentum).y + (fVar7 - fVar12) * fVar9 * fVar5;
      (this_ptr->linear_momentum).z =
           (this_ptr->linear_momentum).z + (fVar6 - fVar8) * fVar10 * fVar5;
      (this_ptr->angular_velocity).z = 0.0;
      (this_ptr->angular_velocity).y = (this_ptr->angular_velocity).z;
      (this_ptr->angular_velocity).x = (this_ptr->angular_velocity).y;
    }
    if ((0 < local_1c) &&
       (fVar12 = (this_ptr->linear_velocity_local).y, fVar8 = (this_ptr->linear_velocity_local).x,
       fVar9 = (this_ptr->linear_velocity_local).z,
       SQRT(fVar9 * fVar9 + fVar8 * fVar8 + fVar12 * fVar12) < 1.0)) {
      iVar18 = 0;
      iVar16 = 0;
      pCVar13 = this_ptr;
      if (0 < this_ptr->scrape_point_count) {
        do {
          if (ABS(pCVar13->scrape_points[0].transformed_position.y - this_ptr->ground_height) <
              (float)0.10000000000000001) {
            iVar16 = iVar16 + 1;
          }
          iVar18 = iVar18 + 1;
          pCVar13 = (CBox *)&(pCVar13->rotation_matrix).m[2].y;
        } while (iVar18 < this_ptr->scrape_point_count);
      }
      if (this_ptr->scrape_point_count / 2 <= iVar16) {
        this_ptr->is_valid = 0;
        return;
      }
    }
  }
  return;
}
