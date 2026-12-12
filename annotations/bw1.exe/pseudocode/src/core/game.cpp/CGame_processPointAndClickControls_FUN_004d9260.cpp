// Name: core_game.cpp_CGame_processPointAndClickControls_FUN_004d9260
// Address: 004d9260
// Address Range: [[004d9260, 004dbff8]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_CGame_processPointAndClickControls_FUN_004d9260(CGame *this_ptr,SPlayerInput *player_control)

#include "nocturne.h"

void __cdecl core_game_cpp_CGame_processPointAndClickControls_FUN_004d9260(CGame *this_ptr,SPlayerInput *player_control)

{
  float fVar1;
  _BIT_INTEGER32 _Var2;
  int iVar3;
  float fVar4;
  float fVar5;
  int iVar6;
  float fVar7;
  CDemonActor *pCVar8;
  CDemonActor *pCVar9;
  CDemonActor *this_ptr_00;
  CDemonActor *this_ptr_01;
  CDemonActor *this_ptr_02;
  CHero *pCVar10;
  CPathMap *this_ptr_03;
  EDeathState EVar11;
  CLocation *pCVar12;
  CDemonActor *pCVar13;
  int *piVar14;
  float *pfVar15;
  CBoundingBox3D *pCVar16;
  uint *puVar17;
  byte bVar18;
  byte bVar19;
  float in_stack_0000000c;
  CDemonActor *in_stack_00000014;
  CDemonActor *pCStack00000028;
  CDemonActor *in_stack_0000002c;
  float in_stack_00000030;
  float in_stack_00000034;
  int in_stack_00000038;
  CParticle_vtable *in_stack_0000003c;
  CDemonActor *pCStack00000040;
  float afStackY_1524 [19];
  int aiStackY_14d8 [2];
  float afStackY_14d0 [15];
  int aiStackY_1494 [6];
  float afStackY_147c [37];
  int aiStackY_13e8 [8];
  float afStackY_13c8 [13];
  int aiStackY_1394 [9];
  float afStackY_1370 [56];
  int aiStackY_1290 [3];
  float afStackY_1284 [6];
  int aiStackY_126c [4];
  float afStackY_125c [83];
  int aiStackY_1110 [6];
  float afStackY_10f8 [13];
  int aiStackY_10c4 [8];
  float afStackY_10a4 [630];
  uint uStack_668;
  CDemonSet *pCVar20;
  CVector3i *pCVar21;
  CVector3f *pCVar22;
  float fStack_654;
  float fStack_650;
  float fStack_64c;
  float fStack_648;
  float fStack_644;
  float fStack_640;
  float fStack_63c;
  float fStack_638;
  float fStack_634;
  float fStack_630;
  float fStack_618;
  float fStack_604;
  float fStack_5fc;
  float fStack_5f8;
  float fStack_5f4;
  float fStack_5f0;
  float fStack_5ec;
  float fStack_5e8;
  float fStack_5e4;
  CBoundingBox3D CStack_5cc;
  CBoundingBox3D CStack_5b4;
  float fStack_59c;
  float fStack_598;
  float fStack_594;
  float fStack_590;
  float fStack_58c;
  float fStack_588;
  CBoundingBox3D CStack_584;
  CBoundingBox3D CStack_56c;
  CBoundingBox3D CStack_554;
  CVector3f CStack_53c;
  float fStack_530;
  float fStack_52c;
  float afStack_528 [4];
  float fStack_518;
  CVector3f CStack_50c;
  float fStack_500;
  float fStack_4fc;
  float fStack_4f8;
  float fStack_4f0;
  float fStack_4ec;
  CVector3f CStack_4e8;
  CVector3f CStack_4dc;
  CVector3f CStack_4d0;
  byte auStack_4c0 [12];
  float afStack_4b4 [2];
  CVector3i CStack_4ac;
  float fStack_4a0;
  float fStack_49c;
  float fStack_498;
  float fStack_494;
  float afStack_490 [2];
  CVector3i CStack_488;
  CVector3f CStack_47c;
  CVector3i CStack_470;
  CVector3f CStack_464;
  CVector3f CStack_458;
  float fStack_44c;
  float afStack_448 [2];
  CVector3f CStack_440;
  float fStack_430;
  float fStack_42c;
  CVector3f CStack_428;
  float fStack_418;
  float afStack_414 [5];
  byte auStack_400 [12];
  int aiStack_3f4 [2];
  CVector3f CStack_3ec;
  float fStack_3e0;
  float afStack_3dc [4];
  float fStack_3cc;
  uint uStack_3c8;
  float fStack_3c4;
  float fStack_3c0;
  CVector3f CStack_3bc;
  byte auStack_3ac [12];
  int aiStack_3a0 [2];
  CVector3f CStack_398;
  uint uStack_388;
  CVector3f CStack_380;
  CVector3f CStack_374;
  float fStack_364;
  float afStack_360 [4];
  float fStack_350;
  float fStack_348;
  float fStack_344;
  float fStack_340;
  float fStack_33c;
  CVector3f CStack_338;
  byte auStack_328 [12];
  float afStack_31c [2];
  CVector3f CStack_314;
  float fStack_308;
  float afStack_304 [4];
  float fStack_2f4;
  CVector3f CStack_2f0;
  CVector3f CStack_2e4;
  CVector3f CStack_2d8;
  float fStack_2cc;
  float afStack_2c8 [2];
  CVector3i CStack_2c0;
  float fStack_2b4;
  float fStack_2b0;
  float fStack_2ac;
  CVector3i CStack_2a8;
  CVector3f CStack_29c;
  CVector3i CStack_290;
  CVector3i CStack_284;
  CVector3f CStack_274;
  float afStack_268 [2];
  CVector3f CStack_260;
  CVector3f CStack_254;
  CVector3f CStack_248;
  float fStack_238;
  float afStack_234 [4];
  CVector3i CStack_224;
  float fStack_218;
  float fStack_214;
  float afStack_210 [4];
  float fStack_200;
  float fStack_1fc;
  float fStack_1f8;
  CVector3f CStack_1f4;
  CVector3i CStack_1e8;
  float fStack_1dc;
  float afStack_1d8 [4];
  float fStack_1c8;
  CVector3f CStack_1c4;
  CVector3f CStack_1b8;
  float fStack_1ac;
  float afStack_1a8 [2];
  CVector3f CStack_1a0;
  CVector3i CStack_194;
  CVector3f CStack_188;
  CVector3f CStack_17c;
  float fStack_170;
  float afStack_16c [4];
  float fStack_15c;
  float fStack_158;
  float fStack_154;
  float fStack_150;
  float fStack_148;
  float fStack_144;
  float fStack_140;
  float fStack_13c;
  float fStack_138;
  CVector3f CStack_134;
  CVector3i CStack_128;
  CVector3i CStack_11c;
  float fStack_110;
  float afStack_10c [4];
  float fStack_fc;
  float fStack_f8;
  float fStack_f4;
  float fStack_f0;
  CVector3f CStack_ec;
  float fStack_dc;
  float fStack_d8;
  CVector3f CStack_d4;
  CVector3f CStack_c4;
  float fStack_b8;
  float afStack_b4 [2];
  CVector3f CStack_ac;
  float afStack_a0 [2];
  CVector3i CStack_98;
  float fStack_8c;
  float afStack_88 [4];
  float fStack_78;
  CVector3i CStack_74;
  CVector3f CStack_68;
  float local_5c;
  float local_58 [4];
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  int local_38;
  float local_34;
  float local_30;
  CVector3f local_2c [2];
  
  bVar18 = 0;
  if ((g_BYTE_01ccc3e0 & 1) == 0) {
    g_BYTE_01ccc3e0 = g_BYTE_01ccc3e0 | 1;
  }
  if ((g_BYTE_01ccc3e0 & 2) == 0) {
    g_BYTE_01ccc3e0 = g_BYTE_01ccc3e0 | 2;
  }
  local_30 = (float)g_MouseX;
  local_2c[0].x = (float)g_MouseY;
  local_38 = g_INT_0061b498;
  local_5c = 8.0;
  local_34 = (float)g_INT_0061b49c;
  if (0x1e0 < g_INT_0061b49c) {
    local_30 = (float)((g_MouseX * 0x1e0) / g_INT_0061b49c);
    local_2c[0].x = (float)((g_MouseY * 0x1e0) / g_INT_0061b49c);
    local_38 = 0x280;
    local_34 = 6.72623e-43;
  }
  if (this_ptr->screen_clear_enabled != 0) {
    local_34 = 3.36312e-43;
    local_38 = 0x140;
  }
  if ((int)local_30 < 2) {
    local_30 = 2.8026e-45;
  }
  if (local_38 + -2 < (int)local_30) {
    local_30 = (float)(local_38 + -2);
  }
  if ((int)local_2c[0].x < 2) {
    local_2c[0].x = 2.8026e-45;
  }
  if ((int)local_34 + -2 < (int)local_2c[0].x) {
    local_2c[0].x = (float)((int)local_34 + -2);
  }
  local_58[0] = 0.2;
  memset(player_control,0,0x30);
  piVar14 = &(player_control->action_state).use_item;
  if (g_PrevKeyboardState[this_ptr->key_use_item] == g_KeyboardState[this_ptr->key_use_item]) {
    *piVar14 = 0;
  }
  else {
    *piVar14 = (uint)(byte)g_KeyboardState[this_ptr->key_use_item];
  }
  piVar14 = &(player_control->action_state).light;
  if (g_PrevKeyboardState[this_ptr->key_light] == g_KeyboardState[this_ptr->key_light]) {
    *piVar14 = 0;
  }
  else {
    *piVar14 = (uint)(byte)g_KeyboardState[this_ptr->key_light];
  }
  piVar14 = &(player_control->action_state).draw;
  if (g_PrevKeyboardState[this_ptr->key_draw] == g_KeyboardState[this_ptr->key_draw]) {
    *piVar14 = 0;
  }
  else {
    *piVar14 = (uint)(byte)g_KeyboardState[this_ptr->key_draw];
  }
  iVar6 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                    (g_CKeys_PTR_0061f2a4,this_ptr->key_next_weapon);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_selectWeapon_FUN_004f8dc0
              (&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->inventory,(CDemonActor *)0x0,5,1);
  }
  iVar6 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                    (g_CKeys_PTR_0061f2a4,this_ptr->key_prev_weapon);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_selectWeapon_FUN_004f8dc0
              (&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->inventory,(CDemonActor *)0x0,5,-1);
  }
  iVar6 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                    (g_CKeys_PTR_0061f2a4,this_ptr->key_next_item);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_selectItem_FUN_004f8ec0
              (&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->inventory,1);
  }
  iVar6 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                    (g_CKeys_PTR_0061f2a4,this_ptr->key_prev_item);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_selectItem_FUN_004f8ec0
              (&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->inventory,-1);
  }
  iVar6 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                    (g_CKeys_PTR_0061f2a4,this_ptr->key_next_ammo);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_cycleWeaponOfSameClass_FUN_004f8fe0
              (&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->inventory,1);
  }
  iVar6 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                    (g_CKeys_PTR_0061f2a4,this_ptr->key_item_desc);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_toggleDetailView_FUN_004fc370
              (&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->inventory);
  }
  iVar6 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                    (g_CKeys_PTR_0061f2a4,this_ptr->key_weapon_1);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_selectWeapon_FUN_004f8dc0
              (&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->inventory,(CDemonActor *)0x0,0,1);
  }
  iVar6 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                    (g_CKeys_PTR_0061f2a4,this_ptr->key_weapon_2);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_selectWeapon_FUN_004f8dc0
              (&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->inventory,(CDemonActor *)0x0,1,1);
  }
  iVar6 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                    (g_CKeys_PTR_0061f2a4,this_ptr->key_weapon_3);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_selectWeapon_FUN_004f8dc0
              (&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->inventory,(CDemonActor *)0x0,2,1);
  }
  iVar6 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                    (g_CKeys_PTR_0061f2a4,this_ptr->key_weapon_4);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_selectWeapon_FUN_004f8dc0
              (&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->inventory,(CDemonActor *)0x0,4,1);
  }
  iVar6 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                    (g_CKeys_PTR_0061f2a4,this_ptr->key_weapon_5);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_selectWeapon_FUN_004f8dc0
              (&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->inventory,(CDemonActor *)0x0,3,1);
  }
  iVar6 = (*g_CKeys_PTR_0061f2a4->vtable->getAndClearKeyState)
                    (g_CKeys_PTR_0061f2a4,this_ptr->key_infrared);
  if (iVar6 != 0) {
    uStack_668 = 0x4d970f;
    (*(((g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.vtable._uh)->_uh).toggleGoggles)
              (g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]);
  }
  if ((g_INT_01cd0c94 != 0) ||
     (iVar6 = core_script_cpp_CScript_getLetterboxHeight_FUN_00543950(g_CScriptPtr), 2 < iVar6)) {
    g_INT_01cd0c94 = 0;
    g_INT_01ccc3c4 = 0;
    g_INT_01ccc3b4 = 0;
    g_MouseButtonFlags.dword = 0;
    g_CDemonActor_PTR_01ccc3dc = (CDemonActor *)0x0;
    sound_sndmain_cpp_killAllSfx_FUN_00573b00();
    g_FLOAT_01cd0c28 = 1e+30;
  }
  if (g_INT_01cd0b40 < 0) {
    g_MouseButtonFlags.dword = 0;
    g_INT_01ccc3c4 = 0;
    g_CDemonActor_PTR_01ccc3dc = (CDemonActor *)0x0;
    g_FLOAT_01cd0c28 = 1e+30;
    g_INT_01ccc3b4 = 0;
  }
  pCStack00000028 =
       (CDemonActor *)
       (*(((g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.vtable._uh)->_uh).isWeaponDrawn)
                 (g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]);
  if (this_ptr->goggles_active != 0) {
    if ((g_MouseButtonFlags.dword & 1) != 0) {
      if ((float10)0 <
          (float10)((int)in_stack_0000003c - (int)in_stack_00000030 / 2) /
          (float10)((int)in_stack_00000034 / 2)) {
        (player_control->action_state).backup = 1;
      }
      else {
        (player_control->action_state).walk = 1;
      }
      if (this_ptr->always_run == 0) {
        bVar18 = g_KeyboardState[this_ptr->key_run];
      }
      else {
        bVar18 = g_KeyboardState[this_ptr->key_run] == '\0';
      }
      (player_control->action_state).run = (uint)bVar18;
    }
    fVar7 = (float)(in_stack_00000038 - (int)in_stack_00000030 / 2) /
            (float)((int)in_stack_00000030 / 2);
    player_control->turn_speed = fVar7;
    _Var2 = g_MouseButtonFlags;
    player_control->turn_speed =
         fVar7 * player_control->turn_speed * player_control->turn_speed * 0.25f;
    if ((_Var2.dword & 2) != 0) {
      (player_control->action_state).fire = 1;
      return;
    }
    return;
  }
  if (0.0 <= g_FLOAT_0061d954) {
    g_FLOAT_0061d954 = g_FLOAT_0061d954 - g_CGamePtr->delta_time_float;
  }
  else {
    g_FLOAT_0061d954 = 0.25;
    core_setcolid_cpp_CDemonSet_init_FUN_00559220(g_CDemonSetPtr);
    uStack_668 = 0x4d997f;
    core_dcamera_cpp_CDemonCamera_screenToWorldCoord_FUN_0044dd70
              (&g_CDemonCameraInstance,in_stack_00000038,(int)in_stack_0000003c,&CStack_194);
    pCVar21 = &CStack_224;
    CStack_224.x = CStack_194.x;
    *(uint *)((int)&CStack_224 + (uint)bVar18 * -8 + 4) =
         *(uint *)((int)&CStack_194 + (uint)bVar18 * -8 + 4);
    *(uint *)((int)&CStack_224 + ((uint)bVar18 * -2 + (uint)bVar18 * -2) * 4 + 8) =
         *(uint *)((int)&CStack_194 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
    core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_0044de40
              (&g_CDemonCameraInstance,pCVar21,&CStack_74);
    CStack_224.x = CStack_74.x;
    *(uint *)((int)&CStack_224 + (uint)bVar18 * -8 + 4) =
         *(uint *)((int)&CStack_74 + (uint)bVar18 * -8 + 4);
    *(uint *)((int)&CStack_224 + ((uint)bVar18 * -2 + (uint)bVar18 * -2) * 4 + 8) =
         *(uint *)((int)&CStack_74 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
    CStack_2e4.x = (float)CStack_224.x * 0.00390625f;
    CStack_2e4.y = (float)CStack_224.y * 0.00390625f;
    CStack_2e4.z = (float)CStack_224.z * 0.00390625f;
    iVar6 = 4;
    fStack_110 = g_CDemonCameraInstance.base.position.f.x;
    afStack_10c[(uint)bVar18 * -2] =
         *(float *)((int)&g_CDemonCameraInstance + (uint)bVar18 * -8 + 8);
    afStack_10c[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
         *(float *)((uint)bVar18 * -8 + 0x1fe37f8 + (uint)bVar18 * -8);
    CStack_134.x = fStack_110;
    *(float *)((int)&CStack_134 + (uint)bVar18 * -8 + 4) = afStack_10c[(uint)bVar18 * -2];
    pCVar20 = g_CDemonSetPtr;
    *(float *)((int)&CStack_134 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8) =
         afStack_10c[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1];
    core_setcolid_cpp_CDemonSet_setRayType_FUN_005592d0(pCVar20,iVar6);
    core_setcolid_cpp_CDemonSet_ignore_FUN_00559250
              (g_CDemonSetPtr,(CDemonActor *)g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]);
    g_INT_01cd0c24 = 0;
    iVar6 = 0;
    while (pCVar13 = (CDemonActor *)g_INT_01cd0c24, iVar6 < 4) {
      uStack_668 = 0x4d9a63;
      fVar7 = core_setcolid_cpp_CDemonSet_raycast_FUN_00557300
                        (g_CDemonSetPtr,&CStack_134,&CStack_2e4);
      pCVar13 = (CDemonActor *)g_INT_01cd0c24;
      if ((fVar7 < 0.0) || (0x3f800000 < (int)fVar7)) break;
      pCVar8 = g_CDemonSetPtr->collision_actor;
      pCVar13 = (CDoor *)core_actor_cpp_castToClassHash_FUN_0040c600(pCVar8,g_CDoorClassInfo.name_hash);
      if (pCVar13 != (CDemonActor *)0x0) {
        pCVar9 = (CDoor *)core_actor_cpp_castToClassHash_FUN_0040c600(pCVar8,g_CDoorClassInfo.name_hash);
        pCVar13 = (CDemonActor *)g_INT_01cd0c24;
        if ((pCVar9[7].lifecycle_state != ACTOR_NOT_CREATED) && (pCVar9[2].orient.vec.x == 0.0)) {
          g_INT_01cd0c24 = (int)pCVar8;
          g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->hero_action = 3;
          pCVar13 = (CDemonActor *)g_INT_01cd0c24;
        }
        break;
      }
      pCVar13 = (CBoxActor *)core_actor_cpp_castToClassHash_FUN_0040c600(pCVar8,g_CBoxActorClassInfo.name_hash);
      if ((pCVar13 != (CDemonActor *)0x0) &&
         (pCVar13 = core_actor_cpp_castToClassHash_FUN_0040c600
                              (pCVar8,g_CBoxActorClassInfo.name_hash), pCVar13[2].process_order != 0
         )) {
        g_INT_01cd0c24 = (int)pCVar8;
        g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->hero_action = 4;
        pCVar13 = (CDemonActor *)g_INT_01cd0c24;
        break;
      }
      pCVar9 = (CWeapon *)core_actor_cpp_castToClassHash_FUN_0040c600(pCVar8,g_CWeaponClassInfo.name_hash);
      pCVar13 = pCVar8;
      if (pCVar9 != (CDemonActor *)0x0) break;
      pCVar9 = (CLever *)core_actor_cpp_castToClassHash_FUN_0040c600(pCVar8,g_CLeverClassInfo.name_hash);
      if (pCVar9 != (CDemonActor *)0x0) {
        g_INT_01cd0c24 = (int)pCVar8;
        g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->hero_action = 7;
        pCVar13 = (CDemonActor *)g_INT_01cd0c24;
        break;
      }
      pCVar9 = (CEnemy *)core_actor_cpp_castToClassHash_FUN_0040c600(pCVar8,g_CEnemyClassInfo.name_hash);
      if ((((pCVar9 != (CDemonActor *)0x0) ||
           (pCVar9 = core_actor_cpp_castToClassHash_FUN_0040c600(pCVar8,g_CNPCClassInfo.name_hash),
           pCVar9 != (CDemonActor *)0x0)) ||
          ((pCVar9 = core_actor_cpp_castToClassHash_FUN_0040c600(pCVar8,g_CHeroClassInfo.name_hash),
           iVar3 = g_INT_01d06ab4, pCVar9 != (CDemonActor *)0x0 &&
           (pCVar10 = (CHero *)core_actor_cpp_castToClassHash_FUN_0040c600
                                         (pCVar8,g_CHeroClassInfo.name_hash),
           pCVar10 != g_CHero_PTR_ARRAY_01d06aa4[iVar3])))) ||
         (((pCVar9 = core_actor_cpp_castToClassHash_FUN_0040c600
                               (pCVar8,g_CTriggerClassInfo.name_hash), pCVar9 != (CDemonActor *)0x0
           || (core_setcolid_cpp_CDemonSet_ignore_FUN_00559250(g_CDemonSetPtr,pCVar8),
              pCVar13 = (CDemonActor *)g_INT_01cd0c24, fVar7 < 0.0)) ||
          (iVar6 = iVar6 + 1, 0x3f800000 < (int)fVar7)))) break;
    }
    g_INT_01cd0c24 = (int)pCVar13;
    iVar3 = g_INT_01d06ab4;
    iVar6 = g_INT_01cd0c24;
    if (g_INT_01cd0c24 != 0) {
      g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->hero_action_actor = (CDemonActor *)g_INT_01cd0c24;
      g_CHero_PTR_ARRAY_01d06aa4[iVar3]->hero_action_target = (CDemonActor *)iVar6;
      g_CHero_PTR_ARRAY_01d06aa4[iVar3]->hero_action_range = 0.0;
    }
  }
  if (in_stack_00000038 < 0x20) {
    g_INT_01cd0b40 = 3;
  }
  else if ((int)in_stack_00000030 + -0x20 < in_stack_00000038) {
    g_INT_01cd0b40 = 4;
  }
  else if ((int)in_stack_0000003c < 0x20) {
    g_INT_01cd0b40 = 1;
  }
  else if ((int)in_stack_00000034 + -0x20 < (int)in_stack_0000003c) {
    g_INT_01cd0b40 = 2;
  }
  else if (g_INT_01cd0c24 == 0) {
    g_INT_01cd0b40 = g_INT_01cd0c24;
    if (g_CDemonActor_PTR_01ccc3dc != (CDemonActor *)0x0) {
      g_INT_01cd0b40 = 7;
    }
  }
  else {
    iVar6 = core_actor_cpp_isOfClass_FUN_0040c550((CDemonActor *)g_INT_01cd0c24,"CEnemy");
    if (iVar6 == 0) {
      g_INT_01cd0b40 = 5;
    }
    else {
      g_INT_01cd0b40 = 6;
    }
  }
  pCStack00000040 = (CDemonActor *)0x0;
  pCVar13 = pCStack00000040;
  if ((g_INT_01ccc3b4 == 0) &&
     ((g_MouseButtonFlags.dword == 1 || ((g_MouseButtonFlags.dword & 2) != 0)))) {
    core_setcolid_cpp_CDemonSet_init_FUN_00559220(g_CDemonSetPtr);
    uStack_668 = 0x4d9b3e;
    core_dcamera_cpp_CDemonCamera_screenToWorldCoord_FUN_0044dd70
              (&g_CDemonCameraInstance,in_stack_00000038,(int)in_stack_0000003c,&CStack_2c0);
    pCVar21 = &CStack_488;
    CStack_488.x = CStack_2c0.x;
    *(uint *)((int)&CStack_488 + (uint)bVar18 * -8 + 4) =
         *(uint *)((int)&CStack_2c0 + (uint)bVar18 * -8 + 4);
    *(uint *)((int)&CStack_488 + ((uint)bVar18 * -2 + (uint)bVar18 * -2) * 4 + 8) =
         *(uint *)((int)&CStack_2c0 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
    core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_0044de40
              (&g_CDemonCameraInstance,pCVar21,&CStack_98);
    CStack_488.x = CStack_98.x;
    *(uint *)((int)&CStack_488 + (uint)bVar18 * -8 + 4) =
         *(uint *)((int)&CStack_98 + (uint)bVar18 * -8 + 4);
    *(uint *)((int)&CStack_488 + ((uint)bVar18 * -2 + (uint)bVar18 * -2) * 4 + 8) =
         *(uint *)((int)&CStack_98 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
    CStack_2f0.x = (float)CStack_488.x * 0.00390625f;
    CStack_2f0.y = (float)CStack_488.y * 0.00390625f;
    CStack_2f0.z = (float)CStack_488.z * 0.00390625f;
    iVar6 = 4;
    fStack_518 = g_CDemonCameraInstance.base.position.f.x;
    afStack_528[(uint)bVar18 * -2 + 5] =
         *(float *)((int)&g_CDemonCameraInstance + (uint)bVar18 * -8 + 8);
    afStack_528[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 6] =
         *(float *)((uint)bVar18 * -8 + 0x1fe37f8 + (uint)bVar18 * -8);
    CStack_464.x = fStack_518;
    *(float *)((int)&CStack_464 + (uint)bVar18 * -8 + 4) = afStack_528[(uint)bVar18 * -2 + 5];
    pCVar20 = g_CDemonSetPtr;
    *(float *)((int)&CStack_464 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8) =
         afStack_528[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 6];
    core_setcolid_cpp_CDemonSet_setRayType_FUN_005592d0(pCVar20,iVar6);
    core_setcolid_cpp_CDemonSet_ignore_FUN_00559250
              (g_CDemonSetPtr,(CDemonActor *)g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]);
    iVar6 = 0;
    while (pCVar13 = pCStack00000040, iVar6 < 4) {
      uStack_668 = 0x4d9c1b;
      fVar7 = core_setcolid_cpp_CDemonSet_raycast_FUN_00557300
                        (g_CDemonSetPtr,&CStack_464,&CStack_2f0);
      pCVar13 = pCStack00000040;
      if ((fVar7 < 0.0) || (0x3f800000 < (int)fVar7)) break;
      pCVar13 = g_CDemonSetPtr->collision_actor;
      pCVar8 = (CDoor *)core_actor_cpp_castToClassHash_FUN_0040c600(pCVar13,g_CDoorClassInfo.name_hash);
      if (((((pCVar8 != (CDemonActor *)0x0) ||
            (((pCVar8 = core_actor_cpp_castToClassHash_FUN_0040c600
                                  (pCVar13,g_CBoxActorClassInfo.name_hash),
              pCVar8 != (CDemonActor *)0x0 &&
              (pCVar8 = core_actor_cpp_castToClassHash_FUN_0040c600
                                  (pCVar13,g_CBoxActorClassInfo.name_hash),
              pCVar8[2].process_order != 0)) ||
             (pCVar8 = core_actor_cpp_castToClassHash_FUN_0040c600
                                 (pCVar13,g_CWeaponClassInfo.name_hash),
             pCVar8 != (CDemonActor *)0x0)))) ||
           (((pCVar8 = core_actor_cpp_castToClassHash_FUN_0040c600
                                 (pCVar13,g_CLeverClassInfo.name_hash), pCVar8 != (CDemonActor *)0x0
             || (pCVar8 = core_actor_cpp_castToClassHash_FUN_0040c600
                                    (pCVar13,g_CNPCClassInfo.name_hash),
                pCVar8 != (CDemonActor *)0x0)) ||
            (pCVar8 = core_actor_cpp_castToClassHash_FUN_0040c600
                                (pCVar13,g_CHeroClassInfo.name_hash), pCVar8 != (CDemonActor *)0x0))
           )) || ((pCVar8 = core_actor_cpp_castToClassHash_FUN_0040c600
                                      (pCVar13,g_CConstructClassInfo.name_hash),
                  pCVar8 != (CDemonActor *)0x0 ||
                  (pCVar8 = core_actor_cpp_castToClassHash_FUN_0040c600
                                      (pCVar13,g_CTriggerClassInfo.name_hash),
                  pCVar8 != (CDemonActor *)0x0)))) ||
         ((core_setcolid_cpp_CDemonSet_ignore_FUN_00559250(g_CDemonSetPtr,pCVar13),
          pCVar13 = pCStack00000040, fVar7 < 0.0 || (iVar6 = iVar6 + 1, 0x3f800000 < (int)fVar7))))
      break;
    }
  }
  pCStack00000040 = pCVar13;
  if ((pCStack00000028 == (CDemonActor *)0x0) || ((g_MouseButtonFlags.dword & 2) == 0)) {
    if (pCStack00000028 == (CDemonActor *)0x0) {
      g_CDemonActor_PTR_01ccc3dc = pCStack00000028;
    }
  }
  else {
    core_setcolid_cpp_CDemonSet_init_FUN_00559220(g_CDemonSetPtr);
    uStack_668 = 0x4d9c99;
    core_dcamera_cpp_CDemonCamera_screenToWorldCoord_FUN_0044dd70
              (&g_CDemonCameraInstance,in_stack_00000038,(int)in_stack_0000003c,&CStack_128);
    pCVar21 = (CVector3i *)(auStack_3ac + 8);
    auStack_3ac._8_4_ = CStack_128.x;
    aiStack_3a0[(uint)bVar18 * -2] = *(int *)((int)&CStack_128 + (uint)bVar18 * -8 + 4);
    aiStack_3a0[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
         *(int *)((int)&CStack_128 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
    core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_0044de40
              (&g_CDemonCameraInstance,pCVar21,&CStack_4ac);
    auStack_3ac._8_4_ = CStack_4ac.x;
    aiStack_3a0[(uint)bVar18 * -2] = *(int *)((int)&CStack_4ac + (uint)bVar18 * -8 + 4);
    aiStack_3a0[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
         *(int *)((int)&CStack_4ac + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
    CStack_1f4.x = (float)(int)auStack_3ac._8_4_ * 0.00390625f;
    CStack_1f4.y = (float)aiStack_3a0[0] * 0.00390625f;
    CStack_1f4.z = (float)aiStack_3a0[1] * 0.00390625f;
    iVar6 = 4;
    fStack_8c = g_CDemonCameraInstance.base.position.f.x;
    afStack_88[(uint)bVar18 * -2] = *(float *)((int)&g_CDemonCameraInstance + (uint)bVar18 * -8 + 8)
    ;
    afStack_88[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
         *(float *)((uint)bVar18 * -8 + 0x1fe37f8 + (uint)bVar18 * -8);
    local_2c[0].x = fStack_8c;
    *(float *)((int)local_2c + (uint)bVar18 * -8 + 4) = afStack_88[(uint)bVar18 * -2];
    pCVar20 = g_CDemonSetPtr;
    *(float *)((int)local_2c + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8) =
         afStack_88[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1];
    core_setcolid_cpp_CDemonSet_setRayType_FUN_005592d0(pCVar20,iVar6);
    core_setcolid_cpp_CDemonSet_ignore_FUN_00559250
              (g_CDemonSetPtr,(CDemonActor *)g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]);
    iVar6 = 0;
    while (iVar6 < 4) {
      uStack_668 = 0x4d9d76;
      fStack_630 = core_setcolid_cpp_CDemonSet_raycast_FUN_00557300
                             (g_CDemonSetPtr,local_2c,&CStack_1f4);
      if ((fStack_630 < 0.0) || (0x3f800000 < (int)fStack_630)) break;
      pCVar13 = core_actor_cpp_castToClassHash_FUN_0040c600
                          (g_CDemonSetPtr->collision_actor,g_CEnemyClassInfo.name_hash);
      if (pCVar13 != (CDemonActor *)0x0) {
        g_INT_01cd0b40 = 5;
        g_CDemonActor_PTR_01ccc3dc = pCVar13;
        break;
      }
      core_setcolid_cpp_CDemonSet_ignore_FUN_00559250
                (g_CDemonSetPtr,g_CDemonSetPtr->collision_actor);
      if ((fStack_630 < 0.0) || (iVar6 = iVar6 + 1, 0x3f800000 < (int)fStack_630)) break;
    }
    if (g_CDemonActor_PTR_01ccc3dc != (CDemonActor *)0x0) {
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                ((CDemonActor *)g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4],
                 &(g_CDemonActor_PTR_01ccc3dc->location).position,&CStack_47c);
      fStack_3e0 = CStack_47c.x;
      afStack_3dc[(uint)bVar18 * -2] = *(float *)((int)&CStack_47c + (uint)bVar18 * -8 + 4);
      afStack_3dc[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
           *(float *)((int)&CStack_47c + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
      if (afStack_3dc[1] < 0.0) goto LAB_004d9de9;
    }
    (player_control->action_state).fire = 1;
  }
LAB_004d9de9:
  if (((g_INT_01ccc3b4 != 0) || (g_MouseButtonFlags.dword != 1)) &&
     ((g_MouseButtonFlags.dword & 2) == 0)) goto LAB_004da080;
  g_FLOAT_01cd0c28 = 1e+30;
  uStack_668 = 0x4d9e36;
  core_dcamera_cpp_CDemonCamera_screenToWorldCoord_FUN_0044dd70
            (&g_CDemonCameraInstance,in_stack_00000038,(int)in_stack_0000003c,&CStack_11c);
  CStack_470.x = CStack_11c.x;
  *(uint *)((int)&CStack_470 + (uint)bVar18 * -8 + 4) =
       *(uint *)((int)&CStack_11c + (uint)bVar18 * -8 + 4);
  *(uint *)((int)&CStack_470 + ((uint)bVar18 * -2 + (uint)bVar18 * -2) * 4 + 8) =
       *(uint *)((int)&CStack_11c + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
  if (pCStack00000040 == (CDemonActor *)0x0) {
    if (((in_stack_00000038 < 0x20) || ((int)in_stack_00000030 + -0x20 < in_stack_00000038)) ||
       (((int)in_stack_0000003c < 0x20 || ((int)in_stack_00000034 + -0x20 < (int)in_stack_0000003c))
       )) {
      uStack_668 = 0x4dbb97;
      core_dcamera_cpp_CDemonCamera_screenToWorldCoord_FUN_0044dd70
                (&g_CDemonCameraInstance,(int)in_stack_00000030 / 2,(int)in_stack_00000034 / 2,
                 &CStack_2a8);
      pCVar21 = (CVector3i *)(auStack_400 + 8);
      auStack_400._8_4_ = CStack_2a8.x;
      aiStack_3f4[(uint)bVar18 * -2] = *(int *)((int)&CStack_2a8 + (uint)bVar18 * -8 + 4);
      aiStack_3f4[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
           *(int *)((int)&CStack_2a8 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
      core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_0044de40
                (&g_CDemonCameraInstance,pCVar21,&CStack_284);
      auStack_400._8_4_ = CStack_284.x;
      aiStack_3f4[(uint)bVar18 * -2] = *(int *)((int)&CStack_284 + (uint)bVar18 * -8 + 4);
      aiStack_3f4[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
           *(int *)((int)&CStack_284 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
      fStack_4a0 = (float)(int)auStack_400._8_4_ * 0.00390625f;
      fStack_49c = (float)aiStack_3f4[0] * 0.00390625f;
      fStack_498 = (float)aiStack_3f4[1] * 0.00390625f;
      core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_0044de40
                (&g_CDemonCameraInstance,&CStack_470,&CStack_290);
      CStack_470.x = CStack_290.x;
      *(uint *)((int)&CStack_470 + (uint)bVar18 * -8 + 4) =
           *(uint *)((int)&CStack_290 + (uint)bVar18 * -8 + 4);
      *(uint *)((int)&CStack_470 + ((uint)bVar18 * -2 + (uint)bVar18 * -2) * 4 + 8) =
           *(uint *)((int)&CStack_290 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
      fStack_2b4 = (float)CStack_470.x * 0.00390625f;
      fStack_2b0 = (float)CStack_470.y * 0.00390625f;
      fStack_2ac = (float)CStack_470.z * 0.00390625f;
      afStack_1d8[2] = (float)CStack_470.x * 0.00390625f - fStack_4a0;
      afStack_1d8[3] = (float)CStack_470.y * 0.00390625f - fStack_49c;
      fStack_1c8 = (float)CStack_470.z * 0.00390625f - fStack_498;
      fStack_2cc = afStack_1d8[2];
      afStack_2c8[(uint)bVar18 * -2] = afStack_1d8[(uint)bVar18 * -2 + 3];
      fVar5 = fStack_2ac;
      fVar4 = fStack_2b0;
      fVar7 = fStack_2b4;
      afStack_2c8[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
           afStack_1d8[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 4];
      this_ptr = (CGame *)SQRT(afStack_2c8[1] * afStack_2c8[1] + fStack_2cc * fStack_2cc);
      afStack_2c8[0] = 0.0;
      if ((float)this_ptr <= 0.0) {
        fStack_2cc = 0.0;
        afStack_2c8[1] = 0.0;
      }
      else {
        fVar1 = 1.0 / (float)this_ptr;
        fStack_2cc = fStack_2cc * fVar1;
        afStack_2c8[0] = fVar1 * 0.0;
        afStack_2c8[1] = afStack_2c8[1] * fVar1;
      }
      if ((pCStack00000028 != (CDemonActor *)0x0) && ((g_MouseButtonFlags.dword & 2) != 0)) {
        if (g_INT_01ccc3c4 != 1) {
          g_INT_01ccc3c4 = 0;
        }
        goto LAB_004dbaf8;
      }
      afStack_414[1] = fStack_2cc * in_stack_0000000c;
      afStack_414[2] = afStack_2c8[0] * in_stack_0000000c;
      afStack_414[3] = afStack_2c8[1] * in_stack_0000000c;
      afStack_360[1] = fStack_2cc * in_stack_0000000c;
      afStack_360[(uint)bVar18 * -2 + 2] = afStack_414[(uint)bVar18 * -2 + 2];
      afStack_360[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 3] =
           afStack_414[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 3];
      fStack_200 = fVar7 + afStack_360[1];
      fStack_1fc = fVar4 + afStack_360[2];
      fStack_1f8 = fVar5 + afStack_360[3];
      CStack_c4.z = fVar7 + afStack_360[1];
      afStack_b4[(uint)bVar18 * -2 + -1] = afStack_210[(uint)bVar18 * -2 + 5];
      afStack_b4[(uint)bVar18 * -2 + (uint)bVar18 * -2] =
           afStack_210[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 6];
      if (&stack0x00000000 != g_CDemonLightInstance.base.camera_name + 0x50) {
        g_CVector3f_01ccc3b8.x = CStack_c4.z;
        g_CVector3f_01ccc3b8.y = fStack_b8;
        g_CVector3f_01ccc3b8.z = afStack_b4[0];
      }
      g_FLOAT_01ccc3d4 = 0.0;
      g_INT_01ccc3c4 = 1;
    }
    else {
      core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_0044de40
                (&g_CDemonCameraInstance,&CStack_470,&CStack_1e8);
      CStack_470.x = CStack_1e8.x;
      *(uint *)((int)&CStack_470 + (uint)bVar18 * -8 + 4) =
           *(uint *)((int)&CStack_1e8 + (uint)bVar18 * -8 + 4);
      *(uint *)((int)&CStack_470 + ((uint)bVar18 * -2 + (uint)bVar18 * -2) * 4 + 8) =
           *(uint *)((int)&CStack_1e8 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
      if ((pCStack00000028 != (CDemonActor *)0x0) && ((g_MouseButtonFlags.dword & 2) != 0)) {
        if (g_INT_01ccc3c4 != 1) {
          g_INT_01ccc3c4 = 0;
        }
LAB_004dbaf8:
        g_FLOAT_01cd0c28 = 1e+30;
        goto LAB_004dbb02;
      }
      if (g_MouseButtonFlags.dword != 1) goto LAB_004dbb02;
      g_CVector3f_01ccc3b8.x = (float)CStack_470.x * 0.00390625f;
      g_CVector3f_01ccc3b8.y = (float)CStack_470.y * 0.00390625f;
      g_CVector3f_01ccc3b8.z = (float)CStack_470.z * 0.00390625f;
      g_FLOAT_01ccc3d4 = 0.0;
      g_INT_01ccc3c4 = (int)g_MouseButtonFlags;
    }
  }
  else {
    if (((g_MouseButtonFlags.dword & 2) != 0) && (g_CDemonActor_PTR_01ccc3dc == (CDemonActor *)0x0))
    {
      g_INT_01ccc3b0 = 1;
      if (g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->action_pending == 0) {
        core_charactr_cpp_CCharacter_dropAllCarriedObjects_FUN_004328c0
                  (&g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base);
        fStack_63c = 2.0;
      }
    }
    fStack_63c = fStack_63c - this_ptr->delta_time_float;
    in_stack_0000002c =
         core_actor_cpp_castToClassHash_FUN_0040c600(pCStack00000040,g_CDoorClassInfo.name_hash);
    pCVar13 = pCStack00000040;
    pCVar8 = core_actor_cpp_castToClassHash_FUN_0040c600
                       (pCStack00000040,g_CCharacterClassInfo.name_hash);
    pCVar9 = (CLever *)core_actor_cpp_castToClassHash_FUN_0040c600(pCVar13,g_CLeverClassInfo.name_hash);
    this_ptr_00 = (CTrigger *)core_actor_cpp_castToClassHash_FUN_0040c600(pCVar13,g_CTriggerClassInfo.name_hash)
    ;
    in_stack_00000014 =
         core_actor_cpp_castToClassHash_FUN_0040c600(pCVar13,g_CBoxActorClassInfo.name_hash);
    this_ptr_01 = (CMelee *)core_actor_cpp_castToClassHash_FUN_0040c600(pCVar13,g_CMeleeClassInfo.name_hash);
    pCVar13 = pCStack00000040;
    this_ptr_02 = core_actor_cpp_castToClassHash_FUN_0040c600
                            (pCStack00000040,g_CWeaponClassInfo.name_hash);
    if (pCVar8 == (CDemonActor *)0x0) {
      if (in_stack_0000002c == (CDemonActor *)0x0) {
        if (pCVar9 == (CDemonActor *)0x0) {
          if (in_stack_00000014 == (CDemonActor *)0x0) {
            if (this_ptr_01 == (CDemonActor *)0x0) {
              if (this_ptr_02 == (CDemonActor *)0x0) {
                if (this_ptr_00 == (CDemonActor *)0x0) {
                  if ((g_MouseButtonFlags.dword == 1) &&
                     (&pCStack00000040->location != (CLocation *)&g_CVector3f_01ccc3b8)) {
                    g_CVector3f_01ccc3b8.x = (pCStack00000040->location).position.x;
                    g_CVector3f_01ccc3b8.z = (pCStack00000040->location).position.z;
                    g_CVector3f_01ccc3b8.y = (pCStack00000040->location).position.y;
                  }
                }
                else {
                  pCVar22 = &(g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.location.
                             position;
                  pfVar15 = (float *)((int)this_ptr_00 + (uint)bVar18 * -8 + 0x24);
                  fStack_344 = (this_ptr_00->location).position.x;
                  afStack_360[(uint)bVar18 * -2 + 8] = *pfVar15;
                  afStack_360[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 9] =
                       pfVar15[(uint)bVar18 * -2 + 1];
                  core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                            (this_ptr_00,pCVar22,&CStack_374);
                  fStack_340 = (g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.location.
                               position.y;
                  (*((this_ptr_00->vtable)._ub)->getBoundingBox)(this_ptr_00,&CStack_584);
                  pCVar16 = &CStack_584;
                  pfVar15 = (float *)&stack0xfffff9ec;
                  for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
                    *pfVar15 = (pCVar16->min).x;
                    pCVar16 = (CBoundingBox3D *)((int)pCVar16 + ((uint)bVar18 * -2 + 1) * 4);
                    pfVar15 = pfVar15 + (uint)bVar18 * -2 + 1;
                  }
                  CStack_3ec.y = fStack_604;
                  CStack_3ec.x = 0.0;
                  CStack_3ec.z = 0.0;
                  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                            (this_ptr_00,&CStack_3ec,&CStack_1a0);
                  CStack_398.x = CStack_1a0.x;
                  *(uint *)((int)&CStack_398 + ((uint)bVar18 * -2 + -1) * 4 + 8) =
                       *(uint *)((int)&CStack_1a0 + (uint)bVar18 * -8 + 4);
                  *(uint *)
                   ((int)&CStack_398 + ((uint)bVar18 * -2 + (uint)bVar18 * -2) * 4 + 8) =
                       *(uint *)((int)&CStack_1a0 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8)
                  ;
                  if (&CStack_3ec != &CStack_398) {
                    CStack_3ec.x = CStack_398.x;
                    CStack_3ec.y = CStack_398.y;
                    CStack_3ec.z = CStack_398.z;
                  }
                  if ((int *)&stack0x00000000 != &g_CDemonLightInstance.base.rect_array[0x14].x_max)
                  {
                    g_CVector3f_01ccc3b8.x = fStack_344;
                    g_CVector3f_01ccc3b8.y = fStack_340;
                    g_CVector3f_01ccc3b8.z = fStack_33c;
                  }
                  if ((CBloodParticle *)&stack0x00000000 != g_BloodParticles + 5) {
                    g_FLOAT_01cd0c28 = CStack_3ec.x;
                    g_FLOAT_01cd0c2c = CStack_3ec.y;
                    g_FLOAT_01cd0c30 = CStack_3ec.z;
                  }
                }
              }
              else {
                pCVar22 = &(g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.location.position
                ;
                pfVar15 = (float *)((int)this_ptr_02 + (uint)bVar18 * -8 + 0x24);
                fStack_494 = (this_ptr_02->location).position.x;
                afStack_490[(uint)bVar18 * -2] = *pfVar15;
                afStack_490[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
                     pfVar15[(uint)bVar18 * -2 + 1];
                core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                          (this_ptr_02,pCVar22,&CStack_380);
                afStack_490[0] =
                     (g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.location.position.y;
                if ((int *)&stack0x00000000 != &g_CDemonLightInstance.base.rect_array[0x29].x_max) {
                  g_CVector3f_01ccc3b8.x = fStack_494;
                  g_CVector3f_01ccc3b8.z = afStack_490[1];
                  g_CVector3f_01ccc3b8.y = afStack_490[0];
                }
                if (&this_ptr_02->location != (CLocation *)&g_FLOAT_01cd0c28) {
                  g_FLOAT_01cd0c28 = (this_ptr_02->location).position.x;
                  g_FLOAT_01cd0c30 = (this_ptr_02->location).position.z;
                  g_FLOAT_01cd0c2c = (this_ptr_02->location).position.y;
                }
              }
            }
            else {
              pfVar15 = (float *)((int)this_ptr_01 + (uint)bVar18 * -8 + 0x24);
              afStack_234[1] = (this_ptr_01->location).position.x;
              afStack_234[(uint)bVar18 * -2 + 2] = *pfVar15;
              afStack_234[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 3] =
                   pfVar15[(uint)bVar18 * -2 + 1];
              (*((this_ptr_01->vtable)._ub)->getBoundingBox)(this_ptr_01,&CStack_554);
              pCVar16 = &CStack_554;
              pfVar15 = (float *)&stack0xfffff9d4;
              for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
                *pfVar15 = (pCVar16->min).x;
                pCVar16 = (CBoundingBox3D *)((int)pCVar16 + ((uint)bVar18 * -2 + 1) * 4);
                pfVar15 = pfVar15 + (uint)bVar18 * -2 + 1;
              }
              CStack_458.z = fStack_618;
              CStack_458.x = (float)pCVar9;
              CStack_458.y = (float)pCVar9;
              core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                        (this_ptr_01,&CStack_458,&CStack_254);
              CStack_50c.x = CStack_254.x;
              *(uint *)((int)&CStack_50c + (uint)bVar18 * -8 + 4) =
                   *(uint *)((int)&CStack_254 + (uint)bVar18 * -8 + 4);
              *(uint *)((int)&CStack_50c + ((uint)bVar18 * -2 + (uint)bVar18 * -2) * 4 + 8) =
                   *(uint *)((int)&CStack_254 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
              if (&CStack_458 != &CStack_50c) {
                CStack_458.x = CStack_50c.x;
                CStack_458.y = CStack_50c.y;
                CStack_458.z = CStack_50c.z;
              }
              afStack_234[2] =
                   (g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.location.position.y;
              if ((CRect *)&stack0x00000000 != g_CDemonLightInstance.base.rect_array + 3) {
                g_CVector3f_01ccc3b8.x = afStack_234[1];
                g_CVector3f_01ccc3b8.z = afStack_234[3];
                g_CVector3f_01ccc3b8.y = afStack_234[2];
              }
              if ((float *)&stack0x00000000 != &g_BloodParticles[6].base.lifetime_remaining) {
                g_FLOAT_01cd0c28 = CStack_458.x;
                g_FLOAT_01cd0c2c = CStack_458.y;
                g_FLOAT_01cd0c30 = CStack_458.z;
              }
            }
          }
          else {
            pCVar10 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
            puVar17 = (uint *)((int)in_stack_00000014 + (uint)bVar18 * -8 + 0x24);
            fStack_500 = (in_stack_00000014->location).position.x;
            *(uint *)((int)&CStack_50c + ((uint)bVar18 * -2 + 2) * 4 + 8) = *puVar17;
            *(uint *)((int)&CStack_50c + ((uint)bVar18 * -2 + (uint)bVar18 * -2 + 3) * 4 + 8)
                 = puVar17[(uint)bVar18 * -2 + 1];
            core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                      (in_stack_00000014,&(pCVar10->base).base.location.position,&CStack_4d0);
            fStack_4fc = (g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.location.position.y
            ;
            if ((CRect *)&stack0x00000000 != g_CDemonLightInstance.base.rect_array + 0x30) {
              g_CVector3f_01ccc3b8.x = fStack_500;
              g_CVector3f_01ccc3b8.z = fStack_4f8;
              g_CVector3f_01ccc3b8.y = fStack_4fc;
            }
            if (&in_stack_00000014->location != (CLocation *)&g_FLOAT_01cd0c28) {
              g_FLOAT_01cd0c28 = (in_stack_00000014->location).position.x;
              g_FLOAT_01cd0c30 = (in_stack_00000014->location).position.z;
              g_FLOAT_01cd0c2c = (in_stack_00000014->location).position.y;
            }
          }
        }
        else {
          pCVar22 = &(g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.location.position;
          pfVar15 = (float *)((int)pCVar9 + (uint)bVar18 * -8 + 0x24);
          afStack_10c[2] = (pCVar9->location).position.x;
          afStack_10c[(uint)bVar18 * -2 + 3] = *pfVar15;
          afStack_10c[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 4] = pfVar15[(uint)bVar18 * -2 + 1];
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0(pCVar9,pCVar22,&CStack_1b8);
          pCVar10 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
          CStack_ac.z = CStack_1b8.x;
          afStack_a0[(uint)bVar18 * -2] = *(float *)((int)&CStack_1b8 + (uint)bVar18 * -8 + 4);
          afStack_a0[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
               *(float *)((int)&CStack_1b8 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
          afStack_10c[3] = (pCVar10->base).base.location.position.y;
          if (0.0 <= afStack_a0[1]) {
            CStack_4dc.x = 0.0;
            CStack_4dc.y = 0.0;
            CStack_4dc.z = 2.0;
            core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0(pCVar9,&CStack_4dc,&CStack_4e8);
            CStack_274.z = CStack_4e8.x;
            afStack_268[(uint)bVar18 * -2] = *(float *)((int)&CStack_4e8 + (uint)bVar18 * -8 + 4);
            afStack_268[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
                 *(float *)((int)&CStack_4e8 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
            afStack_10c[2] = afStack_10c[2] + CStack_274.z;
            afStack_10c[3] = afStack_10c[3] + afStack_268[0];
            fStack_fc = fStack_fc + afStack_268[1];
          }
          else {
            CStack_314.x = 0.0;
            CStack_314.y = 0.0;
            CStack_314.z = -2.0;
            core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0(pCVar9,&CStack_314,&CStack_53c);
            fStack_530 = CStack_53c.x;
            afStack_528[(uint)bVar18 * -2 + -1] =
                 *(float *)((int)&CStack_53c + (uint)bVar18 * -8 + 4);
            afStack_528[(uint)bVar18 * -2 + (uint)bVar18 * -2] =
                 *(float *)((int)&CStack_53c + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
            afStack_10c[2] = afStack_10c[2] + fStack_530;
            afStack_10c[3] = afStack_10c[3] + fStack_52c;
            fStack_fc = fStack_fc + afStack_528[0];
          }
          if (&stack0x00000000 != g_CDemonLightInstance.base.camera_name + 0x98) {
            g_CVector3f_01ccc3b8.x = afStack_10c[2];
            g_CVector3f_01ccc3b8.y = afStack_10c[3];
            g_CVector3f_01ccc3b8.z = fStack_fc;
          }
          if (&pCVar9->location != (CLocation *)&g_FLOAT_01cd0c28) {
            g_FLOAT_01cd0c28 = (pCVar9->location).position.x;
            g_FLOAT_01cd0c30 = (pCVar9->location).position.z;
            g_FLOAT_01cd0c2c = (pCVar9->location).position.y;
          }
        }
      }
      else if ((in_stack_0000002c[7].lifecycle_state == ACTOR_NOT_CREATED) &&
              (in_stack_0000002c[2].location.position.z != 0.0)) {
        (*((in_stack_0000002c->vtable)._ub)->getBoundingBox)(in_stack_0000002c,&CStack_56c);
        pCVar16 = &CStack_56c;
        pfVar15 = &stack0xfffffa04;
        for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
          *pfVar15 = (pCVar16->min).x;
          pCVar16 = (CBoundingBox3D *)((int)pCVar16 + ((uint)bVar18 * -2 + 1) * 4);
          pfVar15 = pfVar15 + (uint)bVar18 * -2 + 1;
        }
        fStack_170 = fStack_5fc + fStack_5f0;
        afStack_16c[0] = fStack_5f8 + fStack_5ec;
        afStack_16c[1] = fStack_5f4 + fStack_5e8;
        fStack_140 = fStack_5fc + fStack_5f0;
        afStack_16c[(uint)bVar18 * -2 + 0xc] = afStack_16c[(uint)bVar18 * -2];
        afStack_16c[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 0xd] =
             afStack_16c[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1];
        pCVar22 = (CVector3f *)(auStack_4c0 + 8);
        local_5c = fStack_140 * 0.5f;
        local_58[0] = fStack_13c * 0.5f;
        local_58[1] = fStack_138 * 0.5f;
        auStack_4c0._8_4_ = fStack_140 * 0.5f;
        afStack_4b4[(uint)bVar18 * -2] = local_58[(uint)bVar18 * -2];
        afStack_4b4[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
             local_58[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                  (in_stack_0000002c,pCVar22,&CStack_188);
        pCVar22 = &(g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.location.position;
        local_58[2] = CStack_188.x;
        local_58[(uint)bVar18 * -2 + 3] = *(float *)((int)&CStack_188 + (uint)bVar18 * -8 + 4);
        local_58[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 4] =
             *(float *)((int)&CStack_188 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
        core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                  (in_stack_0000002c,pCVar22,&CStack_ec);
        afStack_304[2] = CStack_ec.x;
        afStack_304[(uint)bVar18 * -2 + 3] = *(float *)((int)&CStack_ec + (uint)bVar18 * -8 + 4);
        afStack_304[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 4] =
             *(float *)((int)&CStack_ec + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
        (*((in_stack_0000002c->vtable)._ub)->getBoundingBox)(in_stack_0000002c,&CStack_5b4);
        pCVar16 = &CStack_5b4;
        pfVar15 = &stack0xfffffa1c;
        for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
          *pfVar15 = (pCVar16->min).x;
          pCVar16 = (CBoundingBox3D *)((int)pCVar16 + ((uint)bVar18 * -2 + 1) * 4);
          pfVar15 = pfVar15 + (uint)bVar18 * -2 + 1;
        }
        local_58[3] = fStack_5e4;
        if (0.0 <= fStack_2f4) {
          CStack_d4.x = 0.0;
          CStack_d4.y = 0.0;
          CStack_d4.z = 1.5;
          core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0
                    (in_stack_0000002c,&CStack_d4,(CVector3f *)(auStack_328 + 8));
          fStack_218 = (float)auStack_328._8_4_;
          afStack_210[(uint)bVar18 * -2 + -1] = afStack_31c[(uint)bVar18 * -2];
          afStack_210[(uint)bVar18 * -2 + (uint)bVar18 * -2] =
               afStack_31c[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1];
          local_58[2] = local_58[2] + fStack_218;
          local_58[3] = local_58[3] + fStack_214;
          fStack_48 = fStack_48 + afStack_210[0];
        }
        else {
          CStack_440.z = -1.5;
          CStack_440.x = 0.0;
          CStack_440.y = 0.0;
          core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0
                    (in_stack_0000002c,&CStack_440,&CStack_428);
          afStack_16c[2] = CStack_428.x;
          afStack_16c[(uint)bVar18 * -2 + 3] = *(float *)((int)&CStack_428 + (uint)bVar18 * -8 + 4);
          afStack_16c[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 4] =
               *(float *)((int)&CStack_428 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
          local_58[2] = local_58[2] + afStack_16c[2];
          local_58[3] = local_58[3] + afStack_16c[3];
          fStack_48 = fStack_48 + fStack_15c;
        }
        if ((float *)&stack0x00000000 != &g_CDemonLightInstance.base.base.rotation_matrix.m[1].z) {
          g_CVector3f_01ccc3b8.x = local_58[2];
          g_CVector3f_01ccc3b8.y = local_58[3];
          g_CVector3f_01ccc3b8.z = fStack_48;
        }
        (*((in_stack_0000002c->vtable)._ub)->getBoundingBox)(in_stack_0000002c,&CStack_5cc);
        pCVar16 = &CStack_5cc;
        pfVar15 = &fStack_59c;
        for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
          *pfVar15 = (pCVar16->min).x;
          pCVar16 = (CBoundingBox3D *)((int)pCVar16 + ((uint)bVar18 * -2 + 1) * 4);
          pfVar15 = pfVar15 + (uint)bVar18 * -2 + 1;
        }
        fStack_158 = fStack_59c + fStack_590;
        fStack_154 = fStack_598 + fStack_58c;
        fStack_150 = fStack_594 + fStack_588;
        afStack_88[2] = fStack_59c + fStack_590;
        afStack_88[(uint)bVar18 * -2 + 3] = afStack_16c[(uint)bVar18 * -2 + 6];
        afStack_88[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 4] =
             afStack_16c[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 7];
        pCVar22 = &CStack_1c4;
        afStack_3dc[2] = afStack_88[2] * 0.5f;
        afStack_3dc[3] = afStack_88[3] * 0.5f;
        fStack_3cc = fStack_78 * 0.5f;
        CStack_1c4.x = afStack_88[2] * 0.5f;
        *(float *)((int)&CStack_1c4 + (uint)bVar18 * -8 + 4) = afStack_3dc[(uint)bVar18 * -2 + 3];
        *(float *)((int)&CStack_1c4 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8) =
             afStack_3dc[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 4];
        core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                  (in_stack_0000002c,pCVar22,&CStack_3bc);
        fStack_1ac = CStack_3bc.x;
        afStack_1a8[(uint)bVar18 * -2] = *(float *)((int)&CStack_3bc + (uint)bVar18 * -8 + 4);
        afStack_1a8[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
             *(float *)((int)&CStack_3bc + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
        if (&stack0x00000000 != g_CGlassClassInfo.class_name + 0x10) {
          g_FLOAT_01cd0c28 = fStack_1ac;
          g_FLOAT_01cd0c2c = afStack_1a8[0];
          g_FLOAT_01cd0c30 = afStack_1a8[1];
        }
      }
      else {
        pCVar22 = &(g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.location.position;
        pfVar15 = (float *)((int)in_stack_0000002c + (uint)bVar18 * -8 + 0x9c0);
        fStack_1dc = in_stack_0000002c[7].orient_matrix.m[2].x;
        afStack_1d8[(uint)bVar18 * -2] = *pfVar15;
        afStack_1d8[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] = pfVar15[(uint)bVar18 * -2 + 1];
        core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                  (in_stack_0000002c,pCVar22,&CStack_260);
        fStack_350 = CStack_260.x;
        afStack_360[(uint)bVar18 * -2 + 5] = *(float *)((int)&CStack_260 + (uint)bVar18 * -8 + 4);
        afStack_360[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 6] =
             *(float *)((int)&CStack_260 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
        if (0.0 <= fStack_348) {
          CStack_68.z = 1.5;
          CStack_68.x = 0.0;
          CStack_68.y = -3.5;
          core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0
                    (in_stack_0000002c,&CStack_68,&CStack_29c);
          fStack_f8 = CStack_29c.x;
          afStack_10c[(uint)bVar18 * -2 + 6] = *(float *)((int)&CStack_29c + (uint)bVar18 * -8 + 4);
          afStack_10c[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 7] =
               *(float *)((int)&CStack_29c + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
          fStack_1dc = fStack_1dc + fStack_f8;
          afStack_1d8[0] = afStack_1d8[0] + fStack_f4;
          afStack_1d8[1] = afStack_1d8[1] + fStack_f0;
        }
        else {
          CStack_248.x = 0.0;
          CStack_248.z = -1.5;
          CStack_248.y = -3.5;
          core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0
                    (in_stack_0000002c,&CStack_248,&CStack_2d8);
          fStack_44 = CStack_2d8.x;
          local_58[(uint)bVar18 * -2 + 6] = *(float *)((int)&CStack_2d8 + (uint)bVar18 * -8 + 4);
          local_58[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 7] =
               *(float *)((int)&CStack_2d8 + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
          fStack_1dc = fStack_1dc + fStack_44;
          afStack_1d8[0] = afStack_1d8[0] + fStack_40;
          afStack_1d8[1] = afStack_1d8[1] + fStack_3c;
        }
        if ((int *)&stack0x00000000 != &g_CDemonLightInstance.base.inverted_matrix.m[1].z) {
          g_CVector3f_01ccc3b8.x = fStack_1dc;
          g_CVector3f_01ccc3b8.y = afStack_1d8[0];
          g_CVector3f_01ccc3b8.z = afStack_1d8[1];
        }
        pCVar22 = in_stack_0000002c[7].orient_matrix.m + 2;
        if (pCVar22 != (CVector3f *)&g_FLOAT_01cd0c28) {
          g_FLOAT_01cd0c28 = pCVar22->x;
          g_FLOAT_01cd0c30 = in_stack_0000002c[7].orient_matrix.m[2].z;
          g_FLOAT_01cd0c2c = in_stack_0000002c[7].orient_matrix.m[2].y;
        }
      }
    }
    else {
      iVar6 = core_actor_cpp_isOfClass_FUN_0040c550(pCVar8,"CEnemy");
      if (iVar6 == 0) {
        pCVar10 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
        pfVar15 = (float *)((int)pCVar8 + (uint)bVar18 * -8 + 0x24);
        fStack_44c = (pCVar8->location).position.x;
        afStack_448[(uint)bVar18 * -2] = *pfVar15;
        afStack_448[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] = pfVar15[(uint)bVar18 * -2 + 1];
        afStack_448[0] = (pCVar10->base).base.location.position.y;
        CStack_338.x = 0.0;
        CStack_338.y = 0.0;
        CStack_338.z = 2.0;
        core_actor_cpp_CDemonActor_transformVector_FUN_00408ac0(pCVar8,&CStack_338,&CStack_17c);
        fStack_308 = CStack_17c.x;
        afStack_304[(uint)bVar18 * -2] = *(float *)((int)&CStack_17c + (uint)bVar18 * -8 + 4);
        afStack_304[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
             *(float *)((int)&CStack_17c + (uint)bVar18 * -8 + (uint)bVar18 * -8 + 8);
        fStack_44c = fStack_44c + fStack_308;
        afStack_448[0] = afStack_448[0] + afStack_304[0];
        afStack_448[1] = afStack_448[1] + afStack_304[1];
        if ((int *)&stack0x00000000 != &g_CDemonLightInstance.base.rect_array[0x24].y_max) {
          g_CVector3f_01ccc3b8.x = fStack_44c;
          g_CVector3f_01ccc3b8.y = afStack_448[0];
          g_CVector3f_01ccc3b8.z = afStack_448[1];
        }
        if (&pCVar8->location != (CLocation *)&g_FLOAT_01cd0c28) {
          g_FLOAT_01cd0c28 = (pCVar8->location).position.x;
          g_FLOAT_01cd0c30 = (pCVar8->location).position.z;
          g_FLOAT_01cd0c2c = (pCVar8->location).position.y;
        }
      }
      else {
        pCVar10 = (CHero *)core_actor_cpp_castToClassHash_FUN_0040c600
                                     (pCVar13,g_CConstructClassInfo.name_hash);
        if (pCVar10 != (CHero *)0x0) {
          (*(((pCVar10->base).base.vtable._uh)->_uh).isWeaponDrawn)(pCVar10);
          uStack_3c8 = uStack_388;
          afStack_3dc[(uint)bVar18 * -2 + 6] =
               *(float *)((int)&CStack_398 + ((uint)bVar18 * -2 + 3) * 4 + 8);
          afStack_3dc[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 7] =
               *(float *)((int)&CStack_380 + (uint)bVar18 * -8 + (uint)bVar18 * -8);
          if ((int *)&stack0x00000000 != &g_CDemonLightInstance.base.rect_array[0x1c].x_max) {
            g_CVector3f_01ccc3b8.x = fStack_3c4;
            g_CVector3f_01ccc3b8.y = fStack_3c0;
            g_CVector3f_01ccc3b8.z = CStack_3bc.x;
          }
          if ((float *)&stack0x00000000 != &g_BloodParticles[4].base.acceleration.z) {
            g_FLOAT_01cd0c28 = fStack_3c4;
            g_FLOAT_01cd0c2c = fStack_3c0;
            g_FLOAT_01cd0c30 = CStack_3bc.x;
          }
        }
      }
    }
    if ((in_stack_0000002c != (CDemonActor *)0x0) && ((g_MouseButtonFlags.dword & 2) != 0)) {
      g_FLOAT_01cd0c28 = 1e+30;
      g_INT_01ccc3c4 = 0;
      goto LAB_004da080;
    }
    g_FLOAT_01ccc3d4 = 0.0;
    g_INT_01ccc3c4 = 1;
    if (g_CDemonActor_PTR_01ccc3dc != (CDemonActor *)0x0) goto LAB_004dbaf8;
LAB_004dbb02:
    if (g_INT_01ccc3c4 == 0) goto LAB_004da080;
  }
  if (this_ptr->always_run == 0) {
    bVar19 = g_KeyboardState[this_ptr->key_run];
  }
  else {
    bVar19 = g_KeyboardState[this_ptr->key_run] == '\0';
  }
  (player_control->action_state).run = (uint)bVar19;
  if ((player_control->action_state).run == 0) {
    g_INT_01ccc3d8 = 0;
  }
  else {
    g_INT_01ccc3d8 = 1;
  }
LAB_004da080:
  pCVar10 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
  fStack_430 = (pCVar10->base).base.location.position.x - g_CVector3f_01ccc3b8.x;
  fStack_42c = (pCVar10->base).base.location.position.y - g_CVector3f_01ccc3b8.y;
  CStack_428.x = (pCVar10->base).base.location.position.z - g_CVector3f_01ccc3b8.z;
  fStack_148 = fStack_430;
  afStack_16c[(uint)bVar18 * -2 + 10] = (&fStack_42c)[(uint)bVar18 * -2];
  afStack_16c[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 0xb] =
       *(float *)((int)&CStack_428 + (uint)bVar18 * -8 + (uint)bVar18 * -8);
  fStack_648 = SQRT(fStack_140 * fStack_140 + fStack_148 * fStack_148 + fStack_144 * fStack_144);
  if (((g_INT_01ccc3c4 != 0) && (g_CDemonActor_PTR_01ccc3dc == (CDemonActor *)0x0)) ||
     (g_FLOAT_01cd0c28 < (float)9.9999999999999991e+28)) {
    if (fStack_648 - fStack_648 * (float)0.25 <
        ABS(g_CVector3f_01ccc3b8.y -
            (g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.location.position.y)) {
      g_INT_01ccc3b0 = 0;
      g_FLOAT_01cd0c28 = 1e+30;
      g_INT_01ccc3c4 = 0;
    }
    this_ptr_03 = core_path_cpp_getPathMap_FUN_005351f0((CLocation *)&g_CVector3f_01ccc3b8);
    uStack_668 = 0x4da18a;
    iVar6 = core_path_cpp_CPathMap_findPathWithRetry_FUN_005349a0
                      (this_ptr_03,
                       &(g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.location.position,
                       &CStack_c4,0);
    if (iVar6 == 0) {
      g_INT_01ccc3c4 = 0;
    }
    else {
      fStack_630 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60
                             (CStack_c4.y -
                              (g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.orient.vec.y);
      fVar7 = fStack_630 * 0.3183099f * (float)4;
      fStack_63c = -fStack_634;
      player_control->turn_speed = fVar7;
      if (fVar7 < fStack_63c) {
        player_control->turn_speed = ABS(fStack_630) * fStack_63c * (float)2;
      }
      if (fStack_634 < player_control->turn_speed) {
        player_control->turn_speed = ABS(fStack_630) * fStack_634 * (float)2;
      }
      if (ABS(player_control->turn_speed) < (float)0.080000000000000002) {
        player_control->turn_speed = 0.0;
      }
      iVar6 = g_INT_01ccc3d8;
      (player_control->action_state).walk = 1;
      if (iVar6 != 0) {
        (player_control->action_state).run = 1;
      }
    }
    if (((fStack_648 < fStack_654 * 0.5f) && (g_INT_01ccc3d8 == 0)) ||
       ((fStack_648 < fStack_654 * (float)1.5 && (g_INT_01ccc3d8 == 1)))) {
      (player_control->action_state).walk = 0;
      if ((float)9.9999999999999991e+28 <= g_FLOAT_01cd0c28) {
        g_INT_01ccc3c4 = 0;
      }
      else {
        core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                  ((CDemonActor *)g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4],&g_CVector3f_01ccc3b8,
                   &CStack_274);
        local_34 = CStack_274.x;
        (&local_30)[(uint)bVar18 * -2] = afStack_268[(uint)bVar18 * -2 + -2];
        *(float *)((int)local_2c + (uint)bVar18 * -8 + (uint)bVar18 * -8) =
             afStack_268[(uint)bVar18 * -2 + (uint)bVar18 * -2 + -1];
        if ((float)in_stack_00000014 < local_34) {
          (player_control->action_state).run = 0;
          player_control->strafe_speed = 0.2;
        }
        if (local_34 < -(float)in_stack_00000014) {
          (player_control->action_state).run = 0;
          player_control->strafe_speed = -0.2;
        }
        if ((float)in_stack_00000014 < local_2c[0].x) {
          (player_control->action_state).run = 0;
          (player_control->action_state).walk = 1;
        }
        if (local_2c[0].x < -(float)in_stack_00000014) {
          (player_control->action_state).run = 0;
          (player_control->action_state).backup = 1;
        }
        pCVar10 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
        afStack_210[2] = g_FLOAT_01cd0c28 - (pCVar10->base).base.location.position.x;
        afStack_210[3] = g_FLOAT_01cd0c2c - (pCVar10->base).base.location.position.y;
        fStack_200 = g_FLOAT_01cd0c30 - (pCVar10->base).base.location.position.z;
        auStack_4c0._0_4_ = afStack_210[2];
        *(float *)(auStack_4c0 + (uint)bVar18 * -8 + 4) = afStack_210[(uint)bVar18 * -2 + 3];
        afStack_4b4[(uint)bVar18 * -2 + (uint)bVar18 * -2 + -1] =
             afStack_210[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 4];
        core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520
                  ((CVector3f *)auStack_4c0,(CVector3f *)auStack_3ac);
        fStack_4f0 = (float)auStack_3ac._0_4_;
        *(uint *)((int)&CStack_50c + ((uint)bVar18 * -2 + 6) * 4 + 8) =
             *(uint *)(auStack_3ac + (uint)bVar18 * -8 + 4);
        *(int *)((int)&CStack_4e8 + (uint)bVar18 * -8 + (uint)bVar18 * -8) =
             aiStack_3a0[(uint)bVar18 * -2 + (uint)bVar18 * -2 + -1];
        fStack_640 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60
                               (fStack_4ec -
                                (g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.orient.vec.y
                               );
        fVar7 = fStack_640 * 0.3183099f * (float)4;
        fStack_64c = -fStack_634;
        player_control->turn_speed = fVar7;
        if (fVar7 < fStack_64c) {
          player_control->turn_speed = ABS(fStack_640) * fStack_64c * (float)2;
        }
        if (fStack_634 < player_control->turn_speed) {
          player_control->turn_speed = ABS(fStack_640) * fStack_634 * (float)2;
        }
        if (ABS(player_control->turn_speed) < (float)0.080000000000000002) {
          (player_control->action_state).walk = 0;
          player_control->turn_speed = 0.0;
          g_INT_01ccc3c4 = 0;
          g_FLOAT_01cd0c28 = 1e+30;
        }
      }
      if (((g_INT_01ccc3b0 != 0) && ((float)9.9999999999999991e+28 < g_FLOAT_01cd0c28)) &&
         ((g_INT_01ccc3b0 = 0, in_stack_0000002c == (CDemonActor *)0x0 && (fStack_638 <= 0.0)))) {
        (player_control->action_state).fire = 1;
      }
    }
    pCVar10 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
    fStack_418 = g_FLOAT_01ccc3c8 - (pCVar10->base).base.location.position.x;
    afStack_414[0] = g_FLOAT_01ccc3cc - (pCVar10->base).base.location.position.y;
    afStack_414[1] = g_FLOAT_01ccc3d0 - (pCVar10->base).base.location.position.z;
    fStack_364 = fStack_418;
    afStack_360[(uint)bVar18 * -2] = afStack_414[(uint)bVar18 * -2];
    afStack_360[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
         afStack_414[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1];
    this_ptr = (CGame *)SQRT(afStack_360[1] * afStack_360[1] +
                             fStack_364 * fStack_364 + afStack_360[0] * afStack_360[0]);
    if (0.0 < this_ptr->delta_time_float) {
      this_ptr = (CGame *)((float)this_ptr / this_ptr->delta_time_float);
    }
    if (0.4f <= (float)this_ptr) {
      g_FLOAT_01ccc3d4 = 0.0;
    }
    else {
      g_FLOAT_01ccc3d4 = this_ptr->delta_time_float + g_FLOAT_01ccc3d4;
      if (((0.5f <= g_FLOAT_01ccc3d4) && (g_INT_01ccc3c4 = 0, g_INT_01ccc3b0 != 0)) &&
         (g_INT_01ccc3b0 = 0, in_stack_0000002c == (CDemonActor *)0x0)) {
        (player_control->action_state).fire = 1;
      }
    }
  }
  if (g_CDemonActor_PTR_01ccc3dc != (CDemonActor *)0x0) {
    pCVar10 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
    afStack_528[2] =
         (g_CDemonActor_PTR_01ccc3dc->location).position.x -
         (pCVar10->base).base.location.position.x;
    afStack_528[3] =
         (g_CDemonActor_PTR_01ccc3dc->location).position.y -
         (pCVar10->base).base.location.position.y;
    fStack_518 = (g_CDemonActor_PTR_01ccc3dc->location).position.z -
                 (pCVar10->base).base.location.position.z;
    auStack_328._0_4_ = afStack_528[2];
    *(float *)(auStack_328 + (uint)bVar18 * -8 + 4) = afStack_528[(uint)bVar18 * -2 + 3];
    afStack_31c[(uint)bVar18 * -2 + (uint)bVar18 * -2 + -1] =
         afStack_528[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 4];
    core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520
              ((CVector3f *)auStack_328,&CStack_ac);
    fStack_238 = CStack_ac.x;
    afStack_234[(uint)bVar18 * -2] = afStack_a0[(uint)bVar18 * -2 + -2];
    afStack_234[(uint)bVar18 * -2 + (uint)bVar18 * -2 + 1] =
         afStack_a0[(uint)bVar18 * -2 + (uint)bVar18 * -2 + -1];
    fStack_644 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60
                           (afStack_234[0] -
                            (g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4]->base).base.orient.vec.y);
    if ((float)2.8274333881499998 < ABS(fStack_644)) {
      g_FLOAT_01ccc3d4 = -1.0;
      (player_control->action_state).quick_turn = 1;
    }
    fVar7 = fStack_644 * 0.3183099f * (float)4;
    fStack_650 = -fStack_634;
    player_control->turn_speed = fVar7;
    if (fVar7 < fStack_650) {
      player_control->turn_speed = ABS(fStack_644) * fStack_650 * (float)2;
    }
    if (fStack_634 < player_control->turn_speed) {
      player_control->turn_speed = ABS(fStack_644) * fStack_634 * (float)2;
    }
    if (ABS(player_control->turn_speed) < (float)0.080000000000000002) {
      player_control->turn_speed = 0.0;
    }
    if (g_INT_01ccc3c4 != 0) {
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                ((CDemonActor *)g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4],&g_CVector3f_01ccc3b8,
                 (CVector3f *)auStack_400);
      fStack_dc = (float)auStack_400._0_4_;
      (&fStack_d8)[(uint)bVar18 * -2] = *(float *)(auStack_400 + (uint)bVar18 * -8 + 4);
      *(int *)((int)&CStack_d4 + ((uint)bVar18 * -2 + (uint)bVar18 * -2) * 4) =
           aiStack_3f4[(uint)bVar18 * -2 + (uint)bVar18 * -2 + -1];
      if (fStack_654 < fStack_dc) {
        (player_control->action_state).run = 1;
        player_control->strafe_speed = 1.0;
      }
      if (fStack_dc < -fStack_654) {
        (player_control->action_state).run = 1;
        player_control->strafe_speed = -1.0;
      }
      if (fStack_654 < CStack_d4.x) {
        (player_control->action_state).run = 1;
        (player_control->action_state).walk = 1;
      }
      if (CStack_d4.x < -fStack_654) {
        (player_control->action_state).run = 1;
        (player_control->action_state).backup = 1;
      }
    }
    EVar11 = (*(((g_CDemonActor_PTR_01ccc3dc->vtable)._uc)->_uc).getDeathState)
                       ((CCharacter *)g_CDemonActor_PTR_01ccc3dc);
    if (EVar11 != DEATH_STATE_ALIVE) {
      g_CDemonActor_PTR_01ccc3dc = (CDemonActor *)0x0;
    }
  }
  g_INT_01ccc3b4 = g_MouseButtonFlags.dword;
  pCVar10 = g_CHero_PTR_ARRAY_01d06aa4[g_INT_01d06ab4];
  pCVar12 = &(pCVar10->base).base.location;
  if (pCVar12 != (CLocation *)&g_FLOAT_01ccc3c8) {
    g_FLOAT_01ccc3c8 = (pCVar12->position).x;
    g_FLOAT_01ccc3d0 = (pCVar10->base).base.location.position.z;
    g_FLOAT_01ccc3cc = (pCVar10->base).base.location.position.y;
  }
  core_setcolid_cpp_CDemonSet_init_FUN_00559220(g_CDemonSetPtr);
  return;
}
