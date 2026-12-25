// Name: core_set.cpp_CDemonSet_processActors_FUN_005353e0
// Address: 005353e0
// Address Range: [[005353e0, 00535a77]]
// Convention: __cdecl
// Signature: void __cdecl core_set_cpp_CDemonSet_processActors_FUN_005353e0(CDemonSet *this_ptr)

#include "nocturne.h"

void __cdecl core_set_cpp_CDemonSet_processActors_FUN_005353e0(CDemonSet *this_ptr)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  CPathMap *this_ptr_00;
  CCharacter *this_ptr_01;
  float fVar4;
  int iVar5;
  CDemonActor *pCVar6;
  CGlass *this_ptr_02;
  CTrigger *this_ptr_03;
  CFlameCan *this_ptr_04;
  CDemonSet *pCVar7;
  int iVar8;
  uint *puVar9;
  int iVar10;
  byte bVar11;
  CPathMap *apCStackY_104c [993];
  CPathMap *damage_info;
  CVector3f aCStack_9c [3];
  EDamageType EStack_78;
  CVector3f CStack_6c;
  CPathMap *apCStack_60 [3];
  float fStack_54;
  float afStack_50 [2];
  float local_48;
  float fStack_44;
  float local_40;
  CVector3f *pCStack_3c;
  CCharacter *local_38;
  CCharacter *local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  CDemonSet *local_1c;
  int local_18;
  int iStack_14;
  
  bVar11 = 0;
  iVar3 = 0;
  if (0 < this_ptr->actor_count) {
    do {
      iVar3 = iVar3 + 1;
    } while (iVar3 < this_ptr->actor_count);
  }
  if (g_CGamePtr->profile_mode != 0) {
    local_48 = (float)wincore_winrun_cpp_getTime_FUN_005806a0();
    local_24 = 0;
  }
  g_INT_0203ad1c = 0;
  g_INT_0203ad30 = 0;
  damage_info = (CPathMap *)g_CGamePtr->delta_time_float;
  if (0.0 < (float)damage_info) {
    apCStack_60[2] = damage_info;
    core_setcolid_cpp_CDemonSet_buildCollidableActorList_FUN_0053eda0(this_ptr);
    iVar3 = 0;
    pCVar7 = this_ptr;
    if (0 < this_ptr->actor_count) {
      do {
        pCVar7->actors[0]->set_list_index = iVar3;
        iVar3 = iVar3 + 1;
        pCVar7 = (CDemonSet *)pCVar7->cameras;
      } while (iVar3 < this_ptr->actor_count);
    }
    if (0.0 < (float)damage_info) {
      local_28 = -999999;
      iVar3 = local_28;
      do {
        local_28 = iVar3;
        local_20 = 999999;
        local_18 = 0;
        if (0 < this_ptr->actor_count) {
          local_1c = this_ptr;
          iVar3 = local_24 << 2;
          do {
            pCVar6 = local_1c->actors[0];
            if (pCVar6->process_disabled == 0) {
              iVar5 = pCVar6->process_order;
              if (iVar5 == local_28) {
                puVar9 = (uint *)((int)pCVar6 + (uint)bVar11 * -8 + 0x34);
                CStack_6c.z = (pCVar6->orient).vec.x;
                apCStack_60[(uint)bVar11 * -2] = (CPathMap *)*puVar9;
                apCStack_60[(uint)bVar11 * -2 + (uint)bVar11 * -2 + 1] =
                     (CPathMap *)puVar9[(uint)bVar11 * -2 + 1];
                g_CurrentProcessingActor = pCVar6;
                if (g_CGamePtr->profile_mode == 2) {
                  local_2c = wincore_winrun_cpp_getTime_FUN_005806a0();
                }
                (*((g_CurrentProcessingActor->vtable)._ub)->process)
                          (g_CurrentProcessingActor,(float)damage_info);
                if (g_CGamePtr->profile_mode == 2) {
                  iVar5 = wincore_winrun_cpp_getTime_FUN_005806a0();
                  *(int *)((int)g_INT_ARRAY_0207bad8 + iVar3) = iVar5 - local_24;
                  *(CDemonActor **)((int)g_CDemonActor_PTR_ARRAY_0207da18 + iVar3) =
                       g_CurrentProcessingActor;
                }
                if (g_CGamePtr->profile_mode != 0) {
                  local_1c = (CDemonSet *)((int)&local_1c->camera_count + 1);
                  iVar3 = iVar3 + 4;
                }
                damage_info = (CPathMap *)0x535608;
                this_ptr_00 = (*((g_CurrentProcessingActor->vtable)._ub)->getPathMap)
                                        (g_CurrentProcessingActor);
                if (this_ptr_00 != (CPathMap *)0x0) {
                  core_path_cpp_CPathMap_updateIfNeeded_FUN_0050b1d0
                            (this_ptr_00,&(g_CurrentProcessingActor->location).position,0);
                  damage_info = this_ptr_00;
                }
                if (((fStack_54 == (g_CurrentProcessingActor->orient).vec.y) &&
                    ((float)apCStack_60[2] == (g_CurrentProcessingActor->orient).vec.x)) &&
                   (afStack_50[0] == (g_CurrentProcessingActor->orient).vec.z)) {
                  g_CurrentProcessingActor = (CDemonActor *)0x0;
                }
                else {
                  core_actor_cpp_CDemonActor_updateOrientationMatrix_FUN_004088f0
                            (g_CurrentProcessingActor);
                  g_CurrentProcessingActor = (CDemonActor *)0x0;
                }
              }
              else if ((local_28 < iVar5) && (iVar5 < local_20)) {
                local_20 = iVar5;
              }
            }
            local_1c = (CDemonSet *)local_1c->cameras;
            local_18 = local_18 + 1;
          } while (local_18 < this_ptr->actor_count);
        }
        iVar3 = local_20;
      } while (local_20 < 999999);
    }
    iVar3 = 0;
    pCVar7 = this_ptr;
    if (0 < this_ptr->actor_count) {
      do {
        this_ptr_01 = (CCharacter *)
                      core_actor_cpp_castToClassHash_FUN_0040c840
                                (pCVar7->actors[0],g_CCharacterClassInfo.name_hash);
        local_38 = this_ptr_01;
        if ((this_ptr_01 != (CCharacter *)0x0) &&
           (fVar4 = (float)(*(((this_ptr_01->base).vtable._uc)->_uc).getDeathState)(this_ptr_01),
           fVar4 == 0.0)) {
          damage_info = (CPathMap *)&local_48;
          afStack_50[0] = fVar4;
          iVar5 = core_fire_cpp_CFireEffect_getExplosionEffect_FUN_004a3790
                            (g_CFireEffect_PTR_005fc5a0,&(this_ptr_01->base).location.position,0.0,
                             &CStack_6c,afStack_50,(int *)damage_info);
          if (iVar5 != 0) {
            if (local_48 == 1.4013e-45) {
              damage_info = (CPathMap *)g_CHeroClassInfo.name_hash;
              pCVar6 = core_actor_cpp_castToClassHash_FUN_0040c840
                                 ((CDemonActor *)this_ptr_01,g_CHeroClassInfo.name_hash);
              if (pCVar6 == (CDemonActor *)0x0) {
                this_ptr_01->bind_time = 10.0;
                this_ptr_01->bind_type = 0;
              }
            }
            else if (local_48 == 0.0) {
              core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)&stack0xffffff58);
              EStack_78 = DAMAGE_TYPE_FALL_APART;
              if (aCStack_9c != &CStack_6c) {
                aCStack_9c[0].x = CStack_6c.x;
                aCStack_9c[0].y = CStack_6c.y;
                aCStack_9c[0].z = CStack_6c.z;
              }
              damage_info = (CPathMap *)&stack0xffffff58;
              (*(((local_34->base).vtable._uc)->_uc).processDamage)
                        (local_34,(SDamageInfo *)damage_info);
            }
          }
        }
        this_ptr_02 = (CGlass *)
                      core_actor_cpp_castToClassHash_FUN_0040c840
                                (pCVar7->actors[0],g_CGlassClassInfo.name_hash);
        if (this_ptr_02 != (CGlass *)0x0) {
          pCStack_3c = &(this_ptr_02->base).location.position;
          iVar5 = core_fire_cpp_CFireEffect_getExplosionEffect_FUN_004a3790
                            (g_CFireEffect_PTR_005fc5a0,pCStack_3c,0.0,(CVector3f *)0x0,(float *)0x0
                             ,(int *)0x0);
          if ((iVar5 != 0) &&
             (iVar5 = core_glass_cpp_CGlass_checkBreakableCondition_FUN_004cc5d0(this_ptr_02),
             iVar5 != 0)) {
            core_glass_cpp_CGlass_shatter_FUN_004cc040(this_ptr_02,pCStack_3c);
          }
        }
        this_ptr_03 = (CTrigger *)
                      core_actor_cpp_castToClassHash_FUN_0040c840
                                (pCVar7->actors[0],g_CTriggerClassInfo.name_hash);
        if (((this_ptr_03 != (CTrigger *)0x0) &&
            (this_ptr_03->trigger_cause == TRIGGER_CAUSE_DAMAGE)) &&
           (this_ptr_03->damage_actor_wildcard_name[0] == '\0')) {
          afStack_50[0] = 0.0;
          iVar5 = core_fire_cpp_CFireEffect_getExplosionEffect_FUN_004a3790
                            (g_CFireEffect_PTR_005fc5a0,&(this_ptr_03->base).location.position,0.0,
                             (CVector3f *)0x0,afStack_50,(int *)0x0);
          if (iVar5 != 0) {
            core_trigger_cpp_CTrigger_applyDamage_FUN_0056ee20(this_ptr_03,afStack_50[0]);
          }
        }
        this_ptr_04 = (CFlameCan *)
                      core_actor_cpp_castToClassHash_FUN_0040c840
                                (pCVar7->actors[0],g_CFlameCanClassInfo.name_hash);
        if ((this_ptr_04 != (CFlameCan *)0x0) &&
           (iVar5 = core_fire_cpp_CFireEffect_getExplosionEffect_FUN_004a3790
                              (g_CFireEffect_PTR_005fc5a0,&(this_ptr_04->base).location.position,0.0
                               ,(CVector3f *)0x0,(float *)0x0,(int *)0x0), iVar5 != 0)) {
          core_flamecan_cpp_CFlameCan_ignite_FUN_004a7110(this_ptr_04);
        }
        iVar3 = iVar3 + 1;
        pCVar7 = (CDemonSet *)pCVar7->cameras;
      } while (iVar3 < this_ptr->actor_count);
    }
    if (g_CGamePtr->profile_mode != 0) {
      if (g_CGamePtr->profile_mode == 2) {
        local_30 = 0;
        local_40 = (float)(local_24 + -1);
        local_34 = (CCharacter *)0x0;
        if (0 < (int)local_40) {
          fStack_44 = (float)(local_24 << 2);
          do {
            if (local_30 + 1 < local_24) {
              iVar3 = (local_30 + 1) * 4;
              do {
                iVar5 = *(int *)(local_34[0x286].flames[0x12].off_event + 0x10);
                if (iVar5 < *(int *)((int)g_INT_ARRAY_0207bad8 + iVar3)) {
                  *(uint *)(local_34[0x286].flames[0x12].off_event + 0x10) =
                       *(uint *)((int)g_INT_ARRAY_0207bad8 + iVar3);
                  *(int *)((int)g_INT_ARRAY_0207bad8 + iVar3) = iVar5;
                  uVar2 = *(uint *)(local_34[0x286].flames[0x1e].on_event + 4);
                  *(uint *)(local_34[0x286].flames[0x1e].on_event + 4) =
                       *(uint *)((int)g_CDemonActor_PTR_ARRAY_0207da18 + iVar3);
                  *(uint *)((int)g_CDemonActor_PTR_ARRAY_0207da18 + iVar3) = uVar2;
                }
                iVar3 = iVar3 + 4;
              } while (iVar3 < (int)fStack_44);
            }
            local_34 = (CCharacter *)((local_34->base).actor_name + 4);
            local_30 = local_30 + 1;
          } while (local_30 < (int)local_40);
        }
        iVar3 = 0x14;
        if (local_24 < 0x14) {
          iVar3 = local_24;
        }
        if (0 < iVar3) {
          iVar8 = 0;
          iVar5 = 0;
          do {
            piVar1 = (int *)((int)g_INT_ARRAY_0207bad8 + iVar8);
            puVar9 = (uint *)((int)g_CDemonActor_PTR_ARRAY_0207da18 + iVar8);
            iVar8 = iVar8 + 4;
            iVar10 = iVar5 + 1;
            engine_console_cpp_CConsole_printf_FUN_00441ff0
                      (g_CConsolePtr,"%d. %s : %3.2f ms\n",iVar5,*puVar9,
                       ((double)*piVar1 * 0.055555555555555601 * 1.52587890625e-05 * 1000)
                       / (double)(float)damage_info);
            iVar5 = iVar10;
          } while (iVar10 < iVar3);
        }
      }
      fVar4 = local_48;
      iStack_14 = wincore_winrun_cpp_getTime_FUN_005806a0();
      iStack_14 = iStack_14 - (int)fVar4;
      engine_console_cpp_CConsole_printf_FUN_00441ff0
                (g_CConsolePtr,"Process time (%d actors) : %3.2f ms\n",local_24,
                 ((double)iStack_14 * 0.055555555555555601 * 1.52587890625e-05 * 1000) /
                 (double)(float)damage_info);
    }
    iVar3 = 0;
    if (0 < this_ptr->actor_count) {
      do {
        iVar3 = iVar3 + 1;
      } while (iVar3 < this_ptr->actor_count);
    }
  }
  return;
}
