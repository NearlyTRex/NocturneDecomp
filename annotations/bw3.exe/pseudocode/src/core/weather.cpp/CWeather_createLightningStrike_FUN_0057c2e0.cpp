// Name: core_weather.cpp_CWeather_createLightningStrike_FUN_0057c2e0
// Address: 0057c2e0
// Address Range: [[0057c2e0, 0057c83f]]
// Convention: __cdecl
// Signature: void __cdecl core_weather_cpp_CWeather_createLightningStrike_FUN_0057c2e0(CWeather *this_ptr,float flash_timer,int play_sound)

#include "nocturne.h"

void __cdecl core_weather_cpp_CWeather_createLightningStrike_FUN_0057c2e0(CWeather *this_ptr,float flash_timer,int play_sound)

{
  CHero *pCVar1;
  CEventList *this_ptr_00;
  CCharacter *pCVar2;
  EDeathState skip_shadow_test;
  CWeather *pCVar3;
  int iVar4;
  CBoundingBox3D *pCVar5;
  CLocation *start_position;
  CBoundingBox3D *pCVar6;
  byte bVar7;
  float afStackY_10a8 [975];
  float min_value;
  float fVar8;
  CMatrix3x3f local_118;
  CBoundingBox3D CStack_ec;
  CBoundingBox3D CStack_d4;
  float local_bc [2];
  CVector3f local_b4;
  float local_a8;
  float local_a4 [2];
  CVector3f local_9c;
  float fStack_8c;
  float fStack_88;
  CVector3f local_84;
  float fStack_74;
  float fStack_70;
  CVector3f local_6c;
  CVector3f local_60;
  float local_54;
  float local_50 [4];
  float local_40;
  int local_3c;
  CCharacter *local_38;
  CCharacter *local_34;
  CCharacter *local_30;
  int local_2c;
  int local_28;
  CCharacter *local_24;
  CCharacter *local_20;
  CCharacter *local_1c;
  float local_18;
  float fStack_14;
  
  bVar7 = 0;
  if (this_ptr->weather_type == 5) {
    local_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.5,0.75);
    fVar8 = this_ptr->max_flash_interval;
    min_value = 0.5;
  }
  else {
    local_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(10.0,20.0);
    fVar8 = this_ptr->max_flash_interval;
    min_value = 2.0;
  }
  this_ptr->lightning_countdown = local_18;
  local_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(min_value,fVar8);
  this_ptr->sub_flash_interval = local_18;
  this_ptr->lightning_active = 1;
  local_3c = 0;
  this_ptr->flash_timer = flash_timer;
  if (this_ptr->weather_type == 5) {
    local_2c = 0;
    for (local_28 = 0; local_28 < g_CDemonSetPtr->actor_count; local_28 = local_28 + 1) {
      pCVar2 = (CCharacter *)
               core_actor_cpp_castToClassHash_FUN_0040c840
                         (*(CDemonActor **)((int)g_CDemonSetPtr->actors + local_2c),
                          g_CEnemyClassInfo.name_hash);
      local_24 = pCVar2;
      local_20 = pCVar2;
      if ((pCVar2 != (CCharacter *)0x0) &&
         (skip_shadow_test = (*(((pCVar2->base).vtable._uc)->_uc).getDeathState)(pCVar2),
         skip_shadow_test == DEATH_STATE_ALIVE)) {
        (*((pCVar2->base).vtable._ub)->getBoundingBox)((CDemonActor *)pCVar2,&CStack_ec);
        pCVar5 = &CStack_ec;
        pCVar6 = &CStack_d4;
        for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
          (pCVar6->min).x = (pCVar5->min).x;
          pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
          pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar7 * -2 + 1) * 4);
        }
        iVar4 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_d4,skip_shadow_test);
        if (iVar4 != 0) {
          pCVar1 = g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14];
          if (pCVar1 != (CHero *)0x0) {
            fStack_8c = (pCVar1->base).base.location.position.x -
                        (local_20->base).location.position.x;
            fStack_88 = (pCVar1->base).base.location.position.y -
                        (local_20->base).location.position.y;
            local_84.x = (pCVar1->base).base.location.position.z -
                         (local_20->base).location.position.z;
            fStack_74 = fStack_8c;
            (&fStack_70)[(uint)bVar7 * -2] = (&fStack_88)[(uint)bVar7 * -2];
            *(uint *)((int)&local_6c + (uint)bVar7 * -8 + (uint)bVar7 * -8) =
                 *(uint *)((int)&local_84 + ((uint)bVar7 * -2 + (uint)bVar7 * -2) * 4);
            if (50.0f <
                SQRT(local_6c.x * local_6c.x + fStack_74 * fStack_74 + fStack_70 * fStack_70))
            goto LAB_0057c3b7;
          }
          iVar4 = 0;
          pCVar3 = this_ptr;
          if ((int)this_ptr[1].sub_flash_interval < 1) {
code_r0x0057c51b:
            core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)&stack0xfffffeb0);
            pCVar2 = local_1c;
            (*(((local_1c->base).vtable._uc)->_uc).processDamage)
                      (local_1c,(SDamageInfo *)&stack0xfffffeb0);
            start_position = &(pCVar2->base).location;
            core_fire_cpp_CFireEffect_createLightningBolt_FUN_004a3bd0
                      (g_CFireEffect_PTR_005fc5a0,&start_position->position,30.0,1,0.0);
            core_sound_cpp_CSound_playActorSound_FUN_005609d0
                      (g_CSound_PTR_006045f8,(CDemonActor *)this_ptr,"light?.wav",
                       &start_position->position);
            (&this_ptr[1].particle_speed)[(int)this_ptr[1].sub_flash_interval] = fStack_14;
            this_ptr[1].sub_flash_interval = (float)((int)this_ptr[1].sub_flash_interval + 1);
            goto LAB_0057c5a8;
          }
          while (local_1c != (CCharacter *)pCVar3[1].particle_speed) {
            iVar4 = iVar4 + 1;
            pCVar3 = (CWeather *)&pCVar3->particle_speed;
            if ((int)this_ptr[1].sub_flash_interval <= iVar4) goto code_r0x0057c51b;
          }
        }
      }
LAB_0057c3b7:
      local_2c = local_2c + 4;
    }
  }
  if (local_3c == 0) {
    core_dtrace_cpp_CDemonRaytrace_getBBoxMin_FUN_00477d90(&g_CDemonRaytraceInstance,&local_6c);
    local_54 = local_6c.x;
    local_50[(uint)bVar7 * -2] = *(float *)((int)&local_6c + (uint)bVar7 * -8 + 4);
    local_50[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
         *(float *)((int)&local_6c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
    core_dtrace_cpp_CDemonRaytrace_getBBoxMax_FUN_00477db0(&g_CDemonRaytraceInstance,&local_60);
    CStack_d4.max.z = local_60.x;
    local_bc[(uint)bVar7 * -2] = *(float *)((int)&local_60 + (uint)bVar7 * -8 + 4);
    local_bc[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
         *(float *)((int)&local_60 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
    local_1c = (CCharacter *)((CStack_d4.max.z - local_54) * (float)0.5);
    local_30 = (CCharacter *)0x0;
    if (0.0 < (float)local_1c) {
      local_30 = local_1c;
    }
    local_34 = (CCharacter *)(local_bc[0] - local_50[0]);
    if ((float)local_30 < (float)local_34) {
      local_30 = local_34;
    }
    local_38 = (CCharacter *)((local_bc[1] - local_50[1]) * (float)0.5);
    if ((float)local_30 < (float)local_38) {
      local_30 = local_38;
    }
    core_dirmat_cpp_CMatrix3x3f_buildRotationMatrix_FUN_0045b550(&local_118,&this_ptr->rotation);
    local_84.z = (float)local_30;
    local_84.x = 0.0;
    local_84.y = 0.0;
    core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_0045b800(&local_118,&local_84,&local_9c);
    local_a8 = local_9c.x;
    local_a4[(uint)bVar7 * -2] = *(float *)((int)&local_9c + (uint)bVar7 * -8 + 4);
    local_a4[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
         *(float *)((int)&local_9c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
    local_50[2] = local_a8 + (this_ptr->direction).x;
    local_50[3] = local_a4[0] + (this_ptr->direction).y;
    local_40 = local_a4[1] + (this_ptr->direction).z;
    local_b4.x = local_50[2];
    local_bc[(uint)bVar7 * -2 + 3] = local_50[(uint)bVar7 * -2 + 3];
    *(float *)((int)&local_b4 + ((uint)bVar7 * -2 + (uint)bVar7 * -2) * 4 + 8) =
         local_50[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4];
    if (&local_84 != (CVector3f *)(local_bc + 2)) {
      local_84.x = local_b4.x;
      local_84.y = local_b4.y;
      local_84.z = local_b4.z;
    }
    if (play_sound != 0) {
      core_fire_cpp_CFireEffect_createLightningBolt_FUN_004a3bd0
                (g_CFireEffect_PTR_005fc5a0,&local_84,(float)local_30,0,0.0);
      core_sound_cpp_CSound_playActorSound_FUN_005609d0
                (g_CSound_PTR_006045f8,(CDemonActor *)this_ptr,"light?.wav",&local_84);
    }
  }
LAB_0057c5a8:
  local_18 = (float)core_weather_cpp_getCurrentCameraAmbientValue_FUN_0057c2c0();
  this_ptr_00 = g_CEventListPtr;
  this_ptr->base_ambient = local_18;
  fVar8 = this_ptr->base_ambient;
  iVar4 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                    (this_ptr_00,"noLightningFlash");
  if (iVar4 == 0) {
    fVar8 = fVar8 + 0.65f;
    if (1.0 < fVar8) {
      fVar8 = 1.0;
    }
    core_dcamera_cpp_CDemonCamera_setEffectIntensity_FUN_0044f680(&g_CDemonCameraInstance,fVar8);
  }
  return;
}
