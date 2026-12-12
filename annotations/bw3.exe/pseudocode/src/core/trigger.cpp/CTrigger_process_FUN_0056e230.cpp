// Name: core_trigger.cpp_CTrigger_process_FUN_0056e230
// Address: 0056e230
// Address Range: [[0056e230, 0056e8a6]]
// Convention: __cdecl
// Signature: void __cdecl core_trigger_cpp_CTrigger_process_FUN_0056e230(CTrigger *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_trigger_cpp_CTrigger_process_FUN_0056e230(CTrigger *this_ptr,float delta_time)

{
  CLocation *pCVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  CTrigger *actor_ptr;
  CDemonActor *pCVar5;
  int iVar6;
  int iVar7;
  CBoundingBox3D *pCVar8;
  float *pfVar9;
  int iVar10;
  byte bVar11;
  float afStackY_1070 [986];
  CBoundingBox3D CStack_e8;
  float fStack_d0;
  float fStack_cc;
  float fStack_c8;
  float fStack_c4;
  float fStack_c0;
  float fStack_bc;
  CBoundingBox3D CStack_b8;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  CVector3i CStack_94;
  float fStack_88;
  float afStack_84 [4];
  float fStack_74;
  CVector3f CStack_70;
  float fStack_64;
  float afStack_60 [2];
  CVector3f CStack_58;
  float fStack_4c;
  float afStack_48 [5];
  float fStack_34;
  int iStack_24;
  char *pcStack_20;
  char *pcStack_1c;
  CLocation *pCStack_18;
  int iStack_14;
  
  bVar11 = 0;
  this_ptr->triggering_actor = (CDemonActor *)0x0;
  iStack_24 = 0;
  switch(this_ptr->trigger_cause) {
  case TRIGGER_CAUSE_HERO:
    iVar6 = core_hero_cpp_isAnyHeroWithinRadius_FUN_004d2370
                      (&(this_ptr->base).location.position,this_ptr->test_radius);
    if (iVar6 != 0) {
      (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_e8);
      iVar6 = 0;
      if (0 < g_HeroCount) {
        iVar10 = 0;
        do {
          iVar7 = core_trigger_cpp_CTrigger_containsActor_FUN_0056f080
                            (this_ptr,*(CDemonActor **)((int)g_CHero_PTR_ARRAY_01d5ba04 + iVar10));
          if (iVar7 != 0) {
            pCVar5 = *(CDemonActor **)((int)g_CHero_PTR_ARRAY_01d5ba04 + iVar10);
            goto LAB_0056e2d5;
          }
          iVar6 = iVar6 + 1;
          iVar10 = iVar10 + 4;
        } while (iVar6 < g_HeroCount);
      }
    }
    break;
  case TRIGGER_CAUSE_ACTOR:
    if (this_ptr->cached_actor == (CDemonActor *)0x0) {
      pCVar5 = core_mission_cpp_CDemonMission_findActorByName_FUN_004f6e90
                         (g_CDemonMission_PTR_00600530,this_ptr->actor_name);
      this_ptr->cached_actor = pCVar5;
    }
    pCVar5 = this_ptr->cached_actor;
    if ((((pCVar5 != (CDemonActor *)0x0) && (pCVar5->lifecycle_state == ACTOR_CREATED)) &&
        (fVar2 = (this_ptr->base).location.position.x - (pCVar5->location).position.x,
        fVar4 = (this_ptr->base).location.position.y - (pCVar5->location).position.y,
        fVar3 = (this_ptr->base).location.position.z - (pCVar5->location).position.z,
        fVar3 * fVar3 + fVar4 * fVar4 + fVar2 * fVar2 <=
        this_ptr->test_radius * this_ptr->test_radius)) &&
       (iVar6 = core_trigger_cpp_CTrigger_containsActor_FUN_0056f080(this_ptr,pCVar5), iVar6 != 0))
    {
      pCVar5 = this_ptr->cached_actor;
LAB_0056e2d5:
      iStack_24 = 1;
      this_ptr->triggering_actor = pCVar5;
    }
    break;
  case TRIGGER_CAUSE_LIGHT:
    iVar6 = core_hero_cpp_isAnyHeroWithinRadius_FUN_004d2370
                      (&(this_ptr->base).location.position,this_ptr->test_radius);
    if (iVar6 != 0) {
      (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_b8);
      pCVar8 = &CStack_b8;
      pfVar9 = &fStack_d0;
      for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
        *pfVar9 = (pCVar8->min).x;
        pCVar8 = (CBoundingBox3D *)((int)pCVar8 + ((uint)bVar11 * -2 + 1) * 4);
        pfVar9 = pfVar9 + (uint)bVar11 * -2 + 1;
      }
      fStack_64 = fStack_d0 + fStack_c4;
      afStack_60[0] = fStack_cc + fStack_c0;
      afStack_60[1] = fStack_c8 + fStack_bc;
      fStack_88 = fStack_d0 + fStack_c4;
      afStack_84[(uint)bVar11 * -2] = afStack_60[(uint)bVar11 * -2];
      afStack_84[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
           afStack_60[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1];
      afStack_84[2] = fStack_88 * 0.5f;
      afStack_84[3] = afStack_84[0] * 0.5f;
      fStack_74 = afStack_84[1] * 0.5f;
      CStack_70.x = fStack_88 * 0.5f;
      *(float *)((int)&CStack_70 + (uint)bVar11 * -8 + 4) = afStack_84[(uint)bVar11 * -2 + 3];
      *(float *)((int)&CStack_70 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8) =
           afStack_84[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 4];
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                (&this_ptr->base,&CStack_70,&CStack_58);
      fStack_4c = CStack_58.x;
      afStack_48[(uint)bVar11 * -2] = *(float *)((int)&CStack_58 + (uint)bVar11 * -8 + 4);
      afStack_48[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
           *(float *)((int)&CStack_58 + (uint)bVar11 * -8 + (uint)bVar11 * -8 + 8);
      if (&fStack_a0 != &fStack_4c) {
        fStack_a0 = fStack_4c;
        fStack_9c = afStack_48[0];
        fStack_98 = afStack_48[1];
      }
      CStack_94.x = (int)ROUND(fStack_a0 * 256.0f);
      CStack_94.y = (int)ROUND(fStack_9c * 256.0f);
      CStack_94.z = (int)ROUND(fStack_98 * 256.0f);
      iStack_14 = core_set_cpp_CDemonSet_calculateSpatialLighting_FUN_00537e20
                            (g_CDemonSetPtr,&CStack_94,(CVector3i *)0x0);
      if ((this_ptr->light_min * (float)65536 <= (float)iStack_14) &&
         ((float)iStack_14 <= this_ptr->light_max * (float)65536)) {
        iStack_24 = 1;
      }
    }
    break;
  case TRIGGER_CAUSE_ACTION_BUTTON:
  case TRIGGER_CAUSE_BULLET:
  case TRIGGER_CAUSE_LASER:
    iStack_24 = this_ptr->event_flag;
    this_ptr->event_flag = 0;
    break;
  case TRIGGER_CAUSE_EXPLOSION:
    pCVar1 = &(this_ptr->base).location;
    iVar6 = core_hero_cpp_isAnyHeroWithinRadius_FUN_004d2370
                      (&pCVar1->position,this_ptr->test_radius);
    if (iVar6 != 0) {
      fVar2 = (this_ptr->trigger_size).x;
      fVar3 = (this_ptr->trigger_size).y;
      fVar4 = (this_ptr->trigger_size).z;
      fStack_34 = fVar4 * fVar4 + fVar3 * fVar3 + fVar2 * fVar2;
      iStack_24 = core_fire_cpp_CFireEffect_getExplosionEffect_FUN_004a3790
                            (g_CFireEffect_PTR_005fc5a0,&pCVar1->position,
                             (float)(((int)fStack_34 >> 1) + g_FastSqrtMagic),(CVector3f *)0x0,
                             (float *)0x0,(int *)0x0);
    }
    break;
  case TRIGGER_CAUSE_DAMAGE:
    fVar2 = this_ptr->damage_cooldown - delta_time;
    this_ptr->damage_cooldown = fVar2;
    if (fVar2 < 0.0) {
      this_ptr->damage_cooldown = 0.0;
    }
    if (0.0 < this_ptr->hit_points) {
      iStack_24 = 0;
    }
    else {
      iStack_24 = 1;
    }
    break;
  case TRIGGER_CAUSE_MOTION:
    iVar6 = core_hero_cpp_isAnyHeroWithinRadius_FUN_004d2370
                      (&(this_ptr->base).location.position,this_ptr->test_radius);
    if (iVar6 != 0) {
      iVar10 = 0;
      for (iVar6 = 0; iVar6 < g_CDemonSetPtr->actor_count; iVar6 = iVar6 + 1) {
        pCVar5 = *(CDemonActor **)((int)g_CDemonSetPtr->actors + iVar10);
        iVar7 = (*((pCVar5->vtable)._ub)->isInMotion)(pCVar5);
        if ((iVar7 != 0) &&
           (iVar7 = core_trigger_cpp_CTrigger_containsActor_FUN_0056f080(this_ptr,pCVar5),
           iVar7 != 0)) {
          pcStack_20 = (char *)0x1;
          this_ptr->triggering_actor = pCVar5;
          break;
        }
        iVar10 = iVar10 + 4;
      }
    }
    break;
  case TRIGGER_CAUSE_MATCHED_ACTORS:
    pCVar1 = &(this_ptr->base).location;
    iVar6 = core_hero_cpp_isAnyHeroWithinRadius_FUN_004d2370
                      (&pCVar1->position,this_ptr->test_radius);
    if (iVar6 != 0) {
      pcStack_1c = this_ptr->actor_name;
      iVar10 = 0;
      pcStack_20 = this_ptr->actor_type;
      pCStack_18 = pCVar1;
      for (iVar6 = 0; iVar6 < g_CDemonSetPtr->actor_count; iVar6 = iVar6 + 1) {
        actor_ptr = *(CTrigger **)((int)g_CDemonSetPtr->actors + iVar10);
        fVar2 = (actor_ptr->base).location.position.x - (pCStack_18->position).x;
        fVar3 = (actor_ptr->base).location.position.y - (pCStack_18->position).y;
        fVar4 = (actor_ptr->base).location.position.z - (pCStack_18->position).z;
        if ((((fVar4 * fVar4 + fVar3 * fVar3 + fVar2 * fVar2 <=
               this_ptr->test_radius * this_ptr->test_radius) && (actor_ptr != this_ptr)) &&
            (iVar7 = core_actor_cpp_isOfClass_FUN_0040c790(&actor_ptr->base,pcStack_20), iVar7 != 0)
            ) && ((iVar7 = shape_edittool_cpp_wildcardStringMatch_FUN_00486a40
                                     (pcStack_1c,(char *)actor_ptr,0), iVar7 != 0 &&
                  (iVar7 = core_trigger_cpp_CTrigger_containsActor_FUN_0056f080
                                     (this_ptr,&actor_ptr->base), iVar7 != 0)))) {
          iStack_24 = 1;
          this_ptr->triggering_actor = &actor_ptr->base;
          break;
        }
        iVar10 = iVar10 + 4;
      }
    }
  }
  switch(this_ptr->event_type) {
  case TRIGGER_EVENT_MOMENTARY:
  case TRIGGER_EVENT_ONE_SHOT:
    if (iStack_24 == 0) {
      if (this_ptr->event_type == TRIGGER_EVENT_MOMENTARY) {
        this_ptr->trigger_state = 0;
      }
      goto switchD_0056e2e9_default;
    }
    break;
  case TRIGGER_EVENT_RISING_EDGE:
    if ((this_ptr->prev_triggered != 0) || (iStack_24 == 0)) goto LAB_0056e84c;
    break;
  case TRIGGER_EVENT_FALLING_EDGE:
    if ((this_ptr->prev_triggered == 1) && (iStack_24 == 0)) {
      this_ptr->trigger_state = 1;
      goto switchD_0056e2e9_default;
    }
LAB_0056e84c:
    this_ptr->trigger_state = 0;
  default:
    goto switchD_0056e2e9_default;
  }
  this_ptr->trigger_state = 1;
switchD_0056e2e9_default:
  this_ptr->prev_triggered = iStack_24;
  if (this_ptr->trigger_state == 0) {
    core_event_cpp_CEventList_executeCommands_FUN_0048c150(g_CEventListPtr,this_ptr->off_event);
    this_ptr->triggering_actor = (CDemonActor *)0x0;
    return;
  }
  core_event_cpp_CEventList_executeCommands_FUN_0048c150(g_CEventListPtr,this_ptr->on_event);
  return;
}
