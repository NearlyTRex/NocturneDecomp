// Name: core_set.cpp_CDemonSet_setCameraView_FUN_0054f0d0
// Address: 0054f0d0
// Address Range: [[0054f0d0, 0054fb94]]
// Convention: __cdecl
// Signature: void __cdecl core_set_cpp_CDemonSet_setCameraView_FUN_0054f0d0(CDemonSet *this_ptr,int index)

#include "nocturne.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl core_set_cpp_CDemonSet_setCameraView_FUN_0054f0d0(CDemonSet *this_ptr,int index)

{
  uint *puVar1;
  CDemonLight *this_ptr_00;
  int iVar2;
  CVector3f *pCVar3;
  int iVar4;
  CDemonSet *pCVar5;
  uint corner_index;
  int iVar6;
  CMatrix3x3f *pCVar7;
  float *pfVar8;
  CBoundingBox3D *pCVar9;
  CVector3f *pCVar10;
  int iVar11;
  int *piVar12;
  CBoundingBox3D *pCVar13;
  char *this_ptr_01;
  CRect *rect;
  int *piVar14;
  int *piVar15;
  byte bVar16;
  float afStackY_10b0 [939];
  int aiStack_1f8 [24];
  char local_198 [80];
  float local_148 [10];
  CMatrix3x3f local_120;
  CBoundingBox3D local_f8;
  CBoundingBox3D local_e0;
  CVector3f CStack_c8;
  CVector3f CStack_bc;
  CVector3f local_b0;
  CVector3f local_a4;
  float local_98;
  float afStack_94 [4];
  float fStack_84;
  float local_80;
  float fStack_7c;
  float fStack_78;
  CVector3f CStack_74;
  float local_68;
  float local_64 [2];
  CVector3f local_5c;
  CVector3f local_50;
  CVector3f local_44;
  float local_38;
  float fStack_34;
  float fStack_30;
  int local_2c;
  int *local_28;
  C3DSLight *local_24;
  CDemonSet *local_20;
  int local_1c;
  CDemonActor *local_18;
  int *piStack_14;
  
  bVar16 = 0;
  if ((index < 0) || (this_ptr->camera_count <= index)) {
    g_CurrentFilename = "..\\core\\set.cpp";
    g_CurrentLineNumber = 1142;
    core_main_c_displayErrorAndQuit_FUN_005030e0("CDemonSet::setCameraView - invalid index: %d",index);
  }
  iVar4 = 0;
  if (0 < g_INT_01fe55bc) {
    iVar6 = 0;
    do {
      puVar1 = (uint *)((int)g_DynamicLights + iVar6);
      iVar6 = iVar6 + 4;
      iVar4 = iVar4 + 1;
      core_dlight_cpp_CDemonLight_restoreDirtyRegions_FUN_00462d20((CDemonLight *)*puVar1);
    } while (iVar4 < g_INT_01fe55bc);
  }
  iVar4 = 0;
  if (0 < g_SpotLightCount) {
    iVar6 = 0;
    do {
      puVar1 = (uint *)((int)g_CDemonLight_PTR_ARRAY_01fe4e3c + iVar6);
      iVar6 = iVar6 + 4;
      iVar4 = iVar4 + 1;
      core_dlight_cpp_CDemonLight_restoreDirtyRegions_FUN_00462d20((CDemonLight *)*puVar1);
    } while (iVar4 < g_SpotLightCount);
  }
  iVar4 = 0;
  if (0 < g_SpotLightCount) {
    iVar6 = 0;
    do {
      puVar1 = (uint *)((int)g_CDemonLight_PTR_ARRAY_01fe4e3c + iVar6);
      iVar6 = iVar6 + 4;
      iVar4 = iVar4 + 1;
      core_dlight_cpp_CDemonLight_freeMasterZBuffer_FUN_004627f0((CDemonLight *)*puVar1);
    } while (iVar4 < g_SpotLightCount);
  }
  core_dlight_cpp_resetRestoreMemoryAllocator_FUN_00462760();
  this_ptr->previous_best_camera_timer = 0.5;
  this_ptr->lighting_quality_mode = 1;
  iVar4 = 0;
  this_ptr->directional_light_ratio_enabled = 1;
  g_SpotLightCount = 0;
  this_ptr->previous_best_camera_index = this_ptr->selected_camera_index;
  g_INT_01fe5c88 = 0;
  this_ptr->selected_camera_index = index;
  g_INT_01fe55d0 = 0;
  g_QueuedCoronaGlobeCount = 0;
  pCVar5 = this_ptr;
  if (0 < this_ptr->actor_count) {
    do {
      iVar4 = iVar4 + 1;
      core_set_cpp_CDemonSet_snapshotActorTransformState_FUN_0054f060(this_ptr,pCVar5->actors[0]);
      pCVar5 = (CDemonSet *)pCVar5->cameras;
    } while (iVar4 < this_ptr->actor_count);
  }
  if (this_ptr->cameras[index].is_panning == 0) {
    this_ptr_01 = this_ptr->cameras[index].name;
    core_setutil_cpp_C3DSCamera_apply_FUN_0055c5f0
              ((C3DSCamera *)this_ptr_01,&g_CDemonCameraInstance);
    pCVar3 = &(this_ptr->active_fog).scroll;
    if (this_ptr->cameras[index].use_global_fog == 0) {
      (this_ptr->active_fog).color_index.r = (((SFog *)(this_ptr_01 + 0x154))->color_index).r;
      (this_ptr->active_fog).color_index.g = *(int *)(this_ptr_01 + 0x158);
      (this_ptr->active_fog).color_index.b = *(int *)(this_ptr_01 + 0x15c);
      if (pCVar3 != (CVector3f *)(this_ptr_01 + 0x160)) {
        pCVar3->x = ((CVector3f *)(this_ptr_01 + 0x160))->x;
        (this_ptr->active_fog).scroll.y = *(float *)(this_ptr_01 + 0x164);
        (this_ptr->active_fog).scroll.z = *(float *)(this_ptr_01 + 0x168);
      }
      (this_ptr->active_fog).height_threshold = *(float *)(this_ptr_01 + 0x16c);
      (this_ptr->active_fog).density_multiplier = *(float *)(this_ptr_01 + 0x170);
      (this_ptr->active_fog).temperature = *(float *)(this_ptr_01 + 0x174);
    }
    else {
      (this_ptr->active_fog).color_index.r = (this_ptr->scene_fog).color_index.r;
      (this_ptr->active_fog).color_index.g = (this_ptr->scene_fog).color_index.g;
      pCVar10 = &(this_ptr->scene_fog).scroll;
      (this_ptr->active_fog).color_index.b = (this_ptr->scene_fog).color_index.b;
      if (pCVar3 != pCVar10) {
        pCVar3->x = pCVar10->x;
        (this_ptr->active_fog).scroll.y = (this_ptr->scene_fog).scroll.y;
        (this_ptr->active_fog).scroll.z = (this_ptr->scene_fog).scroll.z;
      }
      (this_ptr->active_fog).height_threshold = (this_ptr->scene_fog).height_threshold;
      (this_ptr->active_fog).density_multiplier = (this_ptr->scene_fog).density_multiplier;
      (this_ptr->active_fog).temperature = (this_ptr->scene_fog).temperature;
    }
    core_dcamera_cpp_CDemonCamera_initCameraFog_FUN_004542a0
              (&g_CDemonCameraInstance,&this_ptr->active_fog);
    g_CDemonRaytraceInstance.rendering_mode = 0;
    core_dcamera_cpp_CDemonCamera_beginScene_FUN_0044ceb0(&g_CDemonCameraInstance,0);
    core_dcamera_cpp_CDemonCamera_beginBackgroundScene_FUN_0044d700(&g_CDemonCameraInstance);
    core_set_cpp_CDemonSet_buildDisplayList_FUN_005545a0(this_ptr,0x10);
    core_set_cpp_CDemonSet_renderSceneGeometry_FUN_0054e3c0(this_ptr,9999.9,1);
    core_dcamera_cpp_CDemonCamera_saveZBufferScanlines_FUN_00455100(&g_CDemonCameraInstance);
    g_InMirrorRenderPass = 1;
    core_set_cpp_CDemonSet_renderBackgroundActors_FUN_0054eef0(this_ptr,1);
    g_InMirrorRenderPass = 0;
    core_dcamera_cpp_CDemonCamera_precomputeNormals_FUN_0044ef30(&g_CDemonCameraInstance);
    core_dcamera_cpp_CDemonCamera_restoreZBufferScanlines_FUN_00455150(&g_CDemonCameraInstance);
    _sprintf(local_198,"%s.raw",this_ptr->cameras[index].name);
    core_dcamera_cpp_CDemonCamera_loadImage_FUN_0044fff0(&g_CDemonCameraInstance,local_198);
    core_set_cpp_CDemonSet_renderBackgroundActors_FUN_0054eef0(this_ptr,1);
    core_dcamera_cpp_CDemonCamera_endBackgroundScene_FUN_0044d8c0(&g_CDemonCameraInstance,0);
    if (g_INT_01c50948 != 0) {
      core_set_cpp_CDemonSet_renderSceneGeometry_FUN_0054e3c0(this_ptr,9999.9,0);
      if (g_CWaterPtr->wave_animation_enabled == 0) {
        core_water_cpp_CWater_render_FUN_005a9f10(g_CWaterPtr,0);
      }
      core_set_cpp_CDemonSet_renderBackgroundActors_FUN_0054eef0(this_ptr,1);
    }
    core_dcamera_cpp_CDemonCamera_endScene_FUN_0044d610(&g_CDemonCameraInstance,0);
  }
  if (this_ptr->disable_spotlight_shadows == 0) {
    iVar4 = 0;
    if (0 < this_ptr->light_count) {
      local_2c = index << 4;
      local_24 = this_ptr->lights;
      pCVar5 = this_ptr;
      iVar6 = 0;
      do {
        if ((pCVar5->lights[0].light_type == 1) && (pCVar5->lights[0].visible_flags[index] != '\0'))
        {
          (&g_INT_01fe5c8c)[g_INT_01fe5c88] = (int)(local_24 + iVar4);
          g_INT_01fe5c88 = g_INT_01fe5c88 + 1;
          if (199 < g_INT_01fe5c88) {
            g_CurrentFilename = "..\\core\\set.cpp";
            g_CurrentLineNumber = 1280;
            core_main_c_displayErrorAndQuit_FUN_005030e0("CDemonSet::setCameraView - Too many omni lights");
          }
        }
        iVar2 = g_SpotLightCount;
        iVar11 = iVar6;
        if ((pCVar5->lights[0].light_type == 0) &&
           (iVar11 = iVar6 + 1, pCVar5->lights[0].visible_flags[index] != '\0')) {
          g_CDemonLight_PTR_ARRAY_01fe4e3c[g_SpotLightCount] =
               g_CDemonLight_PTR_ARRAY_01fe4cb8[iVar6];
          piVar15 = (int *)((int)&pCVar5->lights[0].camera_light_bounds[0].x_min + local_2c);
          piVar14 = (int *)(iVar2 * 0x10 + 0x1fe4fc0 + (uint)bVar16 * -8);
          piVar12 = piVar15 + (uint)bVar16 * -2 + 1;
          g_SpotLightBounds[iVar2].x_min = *piVar15;
          piVar15 = piVar14 + (uint)bVar16 * -2 + 1;
          *piVar14 = *piVar12;
          *piVar15 = piVar12[(uint)bVar16 * -2 + 1];
          piVar15[(uint)bVar16 * -2 + 1] = (piVar12 + (uint)bVar16 * -2 + 1)[(uint)bVar16 * -2 + 1];
          g_SpotLightCount = g_SpotLightCount + 1;
        }
        iVar4 = iVar4 + 1;
        pCVar5 = (CDemonSet *)&pCVar5->cameras[0xe].vdir_zone;
        iVar6 = iVar11;
      } while (iVar4 < this_ptr->light_count);
    }
    core_set_cpp_CDemonSet_process_FUN_005542c0(this_ptr);
    iVar4 = 0;
    if (0 < g_SpotLightCount) {
      rect = g_SpotLightBounds;
      local_28 = &this_ptr->cameras[index + -1].enabled;
      iVar6 = 0;
      do {
        this_ptr_00 = *(CDemonLight **)((int)g_CDemonLight_PTR_ARRAY_01fe4e3c + iVar6);
        core_dlight_cpp_CDemonLight_allocMasterZBuffer_FUN_00462770(this_ptr_00);
        core_dlight_cpp_CDemonLight_beginScene_FUN_00462820(this_ptr_00,1);
        core_dlight_cpp_CDemonLight_beginBackgroundScene_FUN_00462be0(this_ptr_00);
        core_set_cpp_CDemonSet_renderBackgroundActors_FUN_0054eef0(this_ptr,1);
        core_dlight_cpp_CDemonLight_endBackgroundScene_FUN_00462cd0(this_ptr_00);
        core_dlight_cpp_CDemonLight_endScene_FUN_00462ad0(this_ptr_00,0);
        core_dlight_cpp_CDemonLight_restoreDirtyRegions_FUN_00462d20(this_ptr_00);
        if (local_28[0x51] == 0) {
          core_dcamera_cpp_CDemonCamera_precomputeLight_FUN_0044e8e0
                    (&g_CDemonCameraInstance,this_ptr_00,rect);
        }
        iVar6 = iVar6 + 4;
        iVar4 = iVar4 + 1;
        rect = rect + 1;
      } while (iVar4 < g_SpotLightCount);
    }
    core_dcamera_cpp_CDemonCamera_computeDirectionalLightMap_FUN_0044ee30
              (&g_CDemonCameraInstance,&this_ptr->directional_light_dir,
               this_ptr->directional_light_intensity);
  }
  this_ptr->lighting_quality_mode = 0;
  iVar4 = this_ptr->cameras[index].is_panning;
  if (iVar4 == 0) {
    core_dcamera_cpp_CDemonCamera_beginScene_FUN_0044ceb0(&g_CDemonCameraInstance,1);
    core_dcamera_cpp_CDemonCamera_beginBackgroundScene_FUN_0044d700(&g_CDemonCameraInstance);
    g_PerspectiveReciprocal = iVar4;
    if (this_ptr->has_sky != 0) {
      core_dskybox_cpp_renderSkyDome_FUN_00486900
                (g_SkyDomeTexturePtr,this_ptr->sky_texture_name,this_ptr->sky_brightness);
    }
    core_set_cpp_CDemonSet_renderBackgroundActors_FUN_0054eef0(this_ptr,1);
    core_gore_cpp_CGore_renderDecals_FUN_004e5cd0(g_CGorePtr,1,1);
    core_fire_cpp_CFireEffect_renderDecals_FUN_004b54a0(g_CFireEffectPtr,1,1);
    if (g_CWaterPtr->wave_animation_enabled == 0) {
      core_water_cpp_CWater_render_FUN_005a9f10(g_CWaterPtr,0);
    }
    core_dcamera_cpp_CDemonCamera_endBackgroundScene_FUN_0044d8c0(&g_CDemonCameraInstance,0);
    core_dcamera_cpp_CDemonCamera_endScene_FUN_0044d610(&g_CDemonCameraInstance,0);
  }
  this_ptr->directional_light_ratio_enabled = 0;
  core_set_cpp_CDemonSet_renderStaticLights_FUN_00550260(this_ptr);
  if (this_ptr->cameras[index].use_global_fog == 0) {
    iVar4 = this_ptr->cameras[index].reverb_preset;
  }
  else {
    iVar4 = this_ptr->default_master_reverb;
  }
  core_sound_cpp_CSound_setReverbPreset_FUN_0057db00(g_CSound_PTR_006236b8,iVar4);
  local_98 = g_CDemonCameraInstance.base.position.f.x;
  afStack_94[(uint)bVar16 * -2] = *(float *)((int)&g_CDemonCameraInstance + (uint)bVar16 * -8 + 8);
  afStack_94[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 1] =
       *(float *)((uint)bVar16 * -8 + 0x1fe37f8 + (uint)bVar16 * -8);
  local_44.x = local_98;
  *(float *)((int)&local_50 + ((uint)bVar16 * -2 + 3) * 4 + 4) = afStack_94[(uint)bVar16 * -2];
  *(float *)((int)&local_50 + ((uint)bVar16 * -2 + (uint)bVar16 * -2 + 4) * 4 + 4) =
       afStack_94[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 1];
  if (&local_5c != &local_44) {
    local_5c.x = local_44.x;
    local_5c.y = local_44.y;
    local_5c.z = local_44.z;
  }
  pCVar7 = &g_CDemonCameraInstance.base.rotation_matrix;
  pfVar8 = local_148;
  for (iVar4 = 10; iVar4 != 0; iVar4 = iVar4 + -1) {
    *pfVar8 = pCVar7->m[0].x;
    pCVar7 = (CMatrix3x3f *)((int)pCVar7 + ((uint)bVar16 * -2 + 1) * 4);
    pfVar8 = pfVar8 + (uint)bVar16 * -2 + 1;
  }
  pfVar8 = local_148;
  pCVar7 = &local_120;
  for (iVar4 = 10; iVar4 != 0; iVar4 = iVar4 + -1) {
    pCVar7->m[0].x = *pfVar8;
    pfVar8 = pfVar8 + (uint)bVar16 * -2 + 1;
    pCVar7 = (CMatrix3x3f *)((int)pCVar7 + ((uint)bVar16 * -2 + 1) * 4);
  }
  core_dirmat_cpp_CMatrix3x3f_getEulerAngles_FUN_0045f840(&local_120,&local_a4);
  local_50.x = local_a4.x;
  *(uint *)((int)&local_50 + (uint)bVar16 * -8 + 4) =
       *(uint *)((int)&local_a4 + (uint)bVar16 * -8 + 4);
  *(uint *)((int)&local_50 + ((uint)bVar16 * -2 + (uint)bVar16 * -2 + 1) * 4 + 4) =
       *(uint *)((int)&local_a4 + (uint)bVar16 * -8 + (uint)bVar16 * -8 + 8);
  if (&local_b0 != &local_50) {
    local_b0.x = local_50.x;
    local_b0.y = local_50.y;
    local_b0.z = local_50.z;
  }
  core_weather_cpp_CWeather_setOriginAndRotation_FUN_005af040(g_CWeatherPtr,&local_5c,&local_b0);
  iVar4 = 0;
  pCVar5 = this_ptr;
  if (0 < this_ptr->actor_count) {
    do {
      iVar4 = iVar4 + 1;
      core_set_cpp_CDemonSet_snapshotActorTransformState_FUN_0054f060(this_ptr,pCVar5->actors[0]);
      pCVar5 = (CDemonSet *)pCVar5->cameras;
    } while (iVar4 < this_ptr->actor_count);
  }
  local_1c = 0;
  if (0 < this_ptr->actor_count) {
    local_20 = this_ptr;
    do {
      local_18 = local_20->actors[0];
      if ((local_18->is_transparent != 0) || (local_18->is_renderable != 0)) {
        (*((local_18->vtable)._ub)->getBoundingBox)(local_18,&local_f8);
        corner_index = 0;
        piStack_14 = aiStack_1f8;
        pCVar9 = &local_f8;
        pCVar13 = &local_e0;
        for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
          (pCVar13->min).x = (pCVar9->min).x;
          pCVar9 = (CBoundingBox3D *)((int)pCVar9 + ((uint)bVar16 * -2 + 1) * 4);
          pCVar13 = (CBoundingBox3D *)((int)pCVar13 + ((uint)bVar16 * -2 + 1) * 4);
        }
        do {
          core_box_cpp_CBoundingBox3D_getCorner_FUN_00420570(&local_e0,corner_index,&CStack_74);
          CStack_c8.x = CStack_74.x;
          *(uint *)((int)&CStack_c8 + (uint)bVar16 * -8 + 4) =
               *(uint *)((int)&CStack_74 + (uint)bVar16 * -8 + 4);
          *(uint *)((int)&CStack_c8 + (uint)bVar16 * -8 + (uint)bVar16 * -8 + 8) =
               *(uint *)((int)&CStack_74 + (uint)bVar16 * -8 + (uint)bVar16 * -8 + 8);
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40(local_18,&CStack_c8,&CStack_bc);
          afStack_94[2] = CStack_bc.x;
          afStack_94[(uint)bVar16 * -2 + 3] = *(float *)((int)&CStack_bc + (uint)bVar16 * -8 + 4);
          afStack_94[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 4] =
               *(float *)((int)&CStack_bc + (uint)bVar16 * -8 + (uint)bVar16 * -8 + 8);
          *piStack_14 = (int)ROUND(afStack_94[2] * 256.0f);
          piStack_14[1] = (int)ROUND(afStack_94[3] * 256.0f);
          piStack_14[2] = (int)ROUND(fStack_84 * 256.0f);
          corner_index = corner_index + 1;
          piStack_14 = piStack_14 + 3;
        } while ((int)corner_index < 8);
      }
      local_1c = local_1c + 1;
      local_20 = (CDemonSet *)local_20->cameras;
    } while (local_1c < this_ptr->actor_count);
  }
  local_68 = (this_ptr->directional_light_dir).x * this_ptr->directional_light_intensity;
  g_INT_0202636c = 1;
  local_64[0] = (this_ptr->directional_light_dir).y * this_ptr->directional_light_intensity;
  local_64[1] = (this_ptr->directional_light_dir).z * this_ptr->directional_light_intensity;
  local_38 = local_68;
  *(float *)((int)&local_50 + ((uint)bVar16 * -2 + 6) * 4 + 4) = local_64[(uint)bVar16 * -2];
  *(float *)((int)&local_50 + ((uint)bVar16 * -2 + (uint)bVar16 * -2 + 7) * 4 + 4) =
       local_64[(uint)bVar16 * -2 + (uint)bVar16 * -2 + 1];
  if (afStack_94 + 5 != &local_38) {
    local_80 = local_38;
    fStack_7c = fStack_34;
    fStack_78 = fStack_30;
  }
  _DAT_0202634c = (int)ROUND(local_80 * 65536.0f);
  _DAT_02026350 = (int)ROUND(fStack_7c * 65536.0f);
  _DAT_02026354 = (int)ROUND(fStack_78 * 65536.0f);
  return;
}
