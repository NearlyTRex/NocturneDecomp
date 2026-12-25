// Name: core_set.cpp_CDemonSet_processActors_FUN_0052e940
// Address: 0052e940
// Address Range: [[0052e940, 0052ef76]]
// Convention: __cdecl
// Signature: void __cdecl core_set_cpp_CDemonSet_processActors_FUN_0052e940(CDemonSet *this_ptr)

#include "nocturne.h"

void __cdecl core_set_cpp_CDemonSet_processActors_FUN_0052e940(CDemonSet *this_ptr)

{
  int *piVar1;
  uint *puVar2;
  CDemonActor *pCVar3;
  int iVar4;
  CPathMap *this_ptr_00;
  CCharacter *this_ptr_01;
  float fVar5;
  int iVar6;
  CGlass *this_ptr_02;
  CTrigger *this_ptr_03;
  CFlameCan *this_ptr_04;
  CDemonSet *pCVar7;
  int iVar8;
  float *pfVar9;
  int iVar10;
  byte bVar11;
  float afStackY_104c [993];
  CPathMap *damage_info;
  float fStack_a4;
  CVector3f aCStack_9c [3];
  EDamageType EStack_78;
  CVector3f CStack_6c;
  float afStack_60 [3];
  CPathMap *local_54;
  float fStack_50;
  float local_4c;
  float fStack_48;
  float local_44;
  CVector3f *pCStack_40;
  CCharacter *local_3c;
  CCharacter *local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  CDemonSet *local_20;
  int local_1c;
  int iStack_18;
  
  bVar11 = 0;
  iVar4 = 0;
  if (0 < this_ptr->actor_count) {
    do {
      iVar4 = iVar4 + 1;
    } while (iVar4 < this_ptr->actor_count);
  }
  if (g_CGamePtr->profile_mode != 0) {
    local_4c = (float)wincore_winrun_cpp_getTime_FUN_0058e9e0();
    local_28 = 0;
  }
  g_INT_01fc9608 = 0;
  g_INT_01fc961c = 0;
  damage_info = (CPathMap *)g_CGamePtr->delta_time_float;
  if (0.0 < (float)damage_info) {
    local_54 = damage_info;
    core_setcolid_cpp_CDemonSet_buildCollidableActorList_FUN_00537fc0(this_ptr);
    iVar4 = 0;
    pCVar7 = this_ptr;
    if (0 < this_ptr->actor_count) {
      do {
        pCVar7->actors[0]->set_list_index = iVar4;
        iVar4 = iVar4 + 1;
        pCVar7 = (CDemonSet *)pCVar7->cameras;
      } while (iVar4 < this_ptr->actor_count);
    }
    if (0.0 < (float)damage_info) {
      local_2c = -999999;
      iVar4 = local_2c;
      do {
        local_2c = iVar4;
        local_24 = 999999;
        local_1c = 0;
        if (0 < this_ptr->actor_count) {
          local_20 = this_ptr;
          iVar4 = local_28 << 2;
          do {
            pCVar3 = local_20->actors[0];
            if (pCVar3->process_disabled == 0) {
              iVar6 = pCVar3->process_order;
              if (iVar6 == local_2c) {
                pfVar9 = (float *)((int)pCVar3 + (uint)bVar11 * -8 + 0x34);
                CStack_6c.z = (pCVar3->orient).vec.x;
                afStack_60[(uint)bVar11 * -2] = *pfVar9;
                afStack_60[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
                     pfVar9[(uint)bVar11 * -2 + 1];
                g_CurrentProcessingActor = pCVar3;
                if (g_CGamePtr->profile_mode == 2) {
                  local_30 = wincore_winrun_cpp_getTime_FUN_0058e9e0();
                }
                (*((g_CurrentProcessingActor->vtable)._ub)->process)
                          (g_CurrentProcessingActor,(float)damage_info);
                if (g_CGamePtr->profile_mode == 2) {
                  iVar6 = wincore_winrun_cpp_getTime_FUN_0058e9e0();
                  *(int *)((int)g_ActorProfileTimes + iVar4) = iVar6 - local_28;
                  *(CDemonActor **)((int)g_ActorProfileActors + iVar4) = g_CurrentProcessingActor;
                }
                if (g_CGamePtr->profile_mode != 0) {
                  local_20 = (CDemonSet *)((int)&local_20->camera_count + 1);
                  iVar4 = iVar4 + 4;
                }
                damage_info = (CPathMap *)0x52eb68;
                this_ptr_00 = (*((g_CurrentProcessingActor->vtable)._ub)->getPathMap)
                                        (g_CurrentProcessingActor);
                if (this_ptr_00 != (CPathMap *)0x0) {
                  core_path_cpp_CPathMap_updateIfNeeded_FUN_005121a0
                            (this_ptr_00,&(g_CurrentProcessingActor->location).position,0);
                  damage_info = this_ptr_00;
                }
                if ((((float)local_54 == (g_CurrentProcessingActor->orient).vec.y) &&
                    (afStack_60[2] == (g_CurrentProcessingActor->orient).vec.x)) &&
                   (fStack_50 == (g_CurrentProcessingActor->orient).vec.z)) {
                  g_CurrentProcessingActor = (CDemonActor *)0x0;
                }
                else {
                  core_actor_cpp_CDemonActor_updateOrientationMatrix_FUN_00408ae0
                            (g_CurrentProcessingActor);
                  g_CurrentProcessingActor = (CDemonActor *)0x0;
                }
              }
              else if ((local_2c < iVar6) && (iVar6 < local_24)) {
                local_24 = iVar6;
              }
            }
            local_20 = (CDemonSet *)local_20->cameras;
            local_1c = local_1c + 1;
          } while (local_1c < this_ptr->actor_count);
        }
        iVar4 = local_24;
      } while (local_24 < 999999);
    }
    iVar4 = 0;
    pCVar7 = this_ptr;
    if (0 < this_ptr->actor_count) {
      do {
        this_ptr_01 = (CCharacter *)
                      core_actor_cpp_castToClassHash_FUN_0040c8f0
                                (pCVar7->actors[0],g_CCharacterClassInfo.name_hash);
        local_3c = this_ptr_01;
        if ((this_ptr_01 != (CCharacter *)0x0) &&
           (fVar5 = (float)(*(((this_ptr_01->base).vtable._uc)->_uc).getDeathState)(this_ptr_01),
           fVar5 == 0.0)) {
          damage_info = (CPathMap *)&local_4c;
          local_4c = fVar5;
          iVar6 = core_fire_cpp_CFireEffect_getExplosionEffect_FUN_0049e3e0
                            (g_CFireEffectPtr,&(this_ptr_01->base).location.position,0.0,&CStack_6c,
                             (float *)damage_info);
          if (iVar6 != 0) {
            core_charactr_cpp_SDamageInfo_ctor_FUN_004222d0((SDamageInfo *)&stack0xffffff58);
            fStack_a4 = local_4c;
            EStack_78 = DAMAGE_TYPE_FALL_APART;
            if (aCStack_9c != &CStack_6c) {
              aCStack_9c[0].x = CStack_6c.x;
              aCStack_9c[0].y = CStack_6c.y;
              aCStack_9c[0].z = CStack_6c.z;
            }
            damage_info = (CPathMap *)&stack0xffffff58;
            (*(((local_38->base).vtable._uc)->_uc).processDamage)
                      (local_38,(SDamageInfo *)damage_info);
          }
        }
        this_ptr_02 = (CGlass *)
                      core_actor_cpp_castToClassHash_FUN_0040c8f0
                                (pCVar7->actors[0],g_CGlassClassInfo.name_hash);
        if (this_ptr_02 != (CGlass *)0x0) {
          pCStack_40 = &(this_ptr_02->base).location.position;
          iVar6 = core_fire_cpp_CFireEffect_getExplosionEffect_FUN_0049e3e0
                            (g_CFireEffectPtr,pCStack_40,0.0,(CVector3f *)0x0,(float *)0x0);
          if ((iVar6 != 0) &&
             (iVar6 = core_glass_cpp_CGlass_checkBreakableCondition_FUN_004c72d0(this_ptr_02),
             iVar6 != 0)) {
            core_glass_cpp_CGlass_shatter_FUN_004c6d40(this_ptr_02,pCStack_40);
          }
        }
        this_ptr_03 = (CTrigger *)
                      core_actor_cpp_castToClassHash_FUN_0040c8f0
                                (pCVar7->actors[0],g_CTriggerClassInfo.name_hash);
        if (((this_ptr_03 != (CTrigger *)0x0) &&
            (this_ptr_03->trigger_cause == TRIGGER_CAUSE_DAMAGE)) &&
           (this_ptr_03->damage_actor_wildcard_name[0] == '\0')) {
          afStack_60[2] = 0.0;
          iVar6 = core_fire_cpp_CFireEffect_getExplosionEffect_FUN_0049e3e0
                            (g_CFireEffectPtr,&(this_ptr_03->base).location.position,0.0,
                             (CVector3f *)0x0,afStack_60 + 2);
          if (iVar6 != 0) {
            core_trigger_cpp_CTrigger_applyDamage_FUN_005785b0(this_ptr_03,afStack_60[2]);
          }
        }
        this_ptr_04 = (CFlameCan *)
                      core_actor_cpp_castToClassHash_FUN_0040c8f0
                                (pCVar7->actors[0],g_CFlameCanClassInfo.name_hash);
        if ((this_ptr_04 != (CFlameCan *)0x0) &&
           (iVar6 = core_fire_cpp_CFireEffect_getExplosionEffect_FUN_0049e3e0
                              (g_CFireEffectPtr,&(this_ptr_04->base).location.position,0.0,
                               (CVector3f *)0x0,(float *)0x0), iVar6 != 0)) {
          core_flamecan_cpp_CFlameCan_ignite_FUN_004a08d0(this_ptr_04);
        }
        iVar4 = iVar4 + 1;
        pCVar7 = (CDemonSet *)pCVar7->cameras;
      } while (iVar4 < this_ptr->actor_count);
    }
    if (g_CGamePtr->profile_mode != 0) {
      if (g_CGamePtr->profile_mode == 2) {
        local_34 = 0;
        local_44 = (float)(local_28 + -1);
        local_38 = (CCharacter *)0x0;
        if (0 < (int)local_44) {
          fStack_48 = (float)(local_28 << 2);
          do {
            if (local_34 + 1 < local_28) {
              iVar4 = (local_34 + 1) * 4;
              do {
                iVar6 = local_38[0x1ec].flames[0x1e].base.footstep_particle_count;
                if (iVar6 < *(int *)((int)g_ActorProfileTimes + iVar4)) {
                  local_38[0x1ec].flames[0x1e].base.footstep_particle_count =
                       *(int *)((int)g_ActorProfileTimes + iVar4);
                  *(int *)((int)g_ActorProfileTimes + iVar4) = iVar6;
                  fVar5 = local_38[0x1ec].flames[0x26].base.orient_matrix.m[2].z;
                  local_38[0x1ec].flames[0x26].base.orient_matrix.m[2].z =
                       *(float *)((int)g_ActorProfileActors + iVar4);
                  *(float *)((int)g_ActorProfileActors + iVar4) = fVar5;
                }
                iVar4 = iVar4 + 4;
              } while (iVar4 < (int)fStack_48);
            }
            local_38 = (CCharacter *)((local_38->base).actor_name + 4);
            local_34 = local_34 + 1;
          } while (local_34 < (int)local_44);
        }
        iVar4 = 0x14;
        if (local_28 < 0x14) {
          iVar4 = local_28;
        }
        if (0 < iVar4) {
          iVar10 = 0;
          iVar6 = 0;
          do {
            piVar1 = (int *)((int)g_ActorProfileTimes + iVar10);
            puVar2 = (uint *)((int)g_ActorProfileActors + iVar10);
            iVar10 = iVar10 + 4;
            iVar8 = iVar6 + 1;
            engine_console_cpp_CConsole_printf_FUN_00436710
                      (g_CConsolePtr,"%d. %s : %3.2f ms\n",iVar6,*puVar2,
                       ((double)*piVar1 * 0.055555555555555601 * 1.52587890625e-05 * 1000)
                       / (double)(float)damage_info);
            iVar6 = iVar8;
          } while (iVar8 < iVar4);
        }
      }
      fVar5 = local_4c;
      iStack_18 = wincore_winrun_cpp_getTime_FUN_0058e9e0();
      iStack_18 = iStack_18 - (int)fVar5;
      engine_console_cpp_CConsole_printf_FUN_00436710
                (g_CConsolePtr,"Process time (%d actors) : %3.2f ms\n",local_28,
                 ((double)iStack_18 * 0.055555555555555601 * 1.52587890625e-05 * 1000) /
                 (double)(float)damage_info);
    }
    iVar4 = 0;
    if (0 < this_ptr->actor_count) {
      do {
        iVar4 = iVar4 + 1;
      } while (iVar4 < this_ptr->actor_count);
    }
  }
  return;
}
