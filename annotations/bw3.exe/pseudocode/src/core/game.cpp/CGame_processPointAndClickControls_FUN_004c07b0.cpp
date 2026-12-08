// Name: core_game.cpp_CGame_processPointAndClickControls_FUN_004c07b0
// Address: 004c07b0
// Address Range: [[004c07b0, 004c4867]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_CGame_processPointAndClickControls_FUN_004c07b0(CGame *this_ptr,SPlayerInput *player_control)

#include "nocturne.h"

void __cdecl core_game_cpp_CGame_processPointAndClickControls_FUN_004c07b0(CGame *this_ptr,SPlayerInput *player_control)

{
  bool bVar1;
  float fVar2;
  _BIT_INTEGER32 _Var3;
  uint class_name_hash;
  float fVar4;
  float fVar5;
  CPrye *this_ptr_00;
  CDemonActor *actor_ptr;
  int iVar6;
  float fVar7;
  CDemonActor *this_ptr_01;
  CDemonActor *pCVar8;
  CPrye *pCVar9;
  CDemonActor *pCVar10;
  CDemonActor *this_ptr_02;
  CHero *pCVar11;
  CPathMap *this_ptr_03;
  EDeathState EVar12;
  CDemonActor *pCVar13;
  CDemonActor *pCVar14;
  CCharacter *pCVar15;
  CLocation *pCVar16;
  CDemonActor *pCVar17;
  CDoor *this_ptr_04;
  int iVar18;
  int *piVar19;
  float unaff_EBX;
  float *pfVar20;
  CBoundingBox3D *pCVar21;
  byte bVar22;
  byte bVar23;
  int unaff_retaddr;
  int iStack0000000c;
  float afStackY_16e4 [925];
  CVector3i *pCVar24;
  CVector3f *pCVar25;
  float fStack_814;
  float fStack_810;
  float fStack_80c;
  float fStack_808;
  float fStack_804;
  float fStack_800;
  float fStack_7fc;
  float fStack_7f8;
  float fStack_7f4;
  float fStack_7f0;
  CBoundingBox3D CStack_7ec;
  float afStack_7d4 [6];
  float afStack_7bc [4];
  float fStack_7ac;
  CBoundingBox3D CStack_7a4;
  float afStack_78c [5];
  float fStack_778;
  CBoundingBox3D CStack_774;
  CBoundingBox3D CStack_75c;
  float fStack_744;
  float fStack_740;
  float fStack_73c;
  float fStack_738;
  float fStack_734;
  float fStack_730;
  CBoundingBox3D CStack_72c;
  float fStack_714;
  float fStack_710;
  float fStack_70c;
  float fStack_708;
  float fStack_704;
  float fStack_700;
  CVector3f CStack_6fc;
  float fStack_6f0;
  float afStack_6ec [3];
  byte auStack_6e0 [12];
  float afStack_6d4 [4];
  float fStack_6c4;
  float fStack_6c0;
  float fStack_6bc;
  CVector3f CStack_6b4;
  CVector3f CStack_6a8;
  CVector3i CStack_69c;
  CVector3i CStack_690;
  CVector3f CStack_684;
  CVector3f CStack_678;
  float fStack_66c;
  float fStack_664;
  uint uStack_65c;
  float fStack_654;
  float fStack_650;
  float fStack_64c;
  float fStack_648;
  float fStack_644;
  float fStack_640;
  CVector3f CStack_638;
  float afStack_62c [4];
  float fStack_61c;
  CVector3i CStack_618;
  float fStack_60c;
  float fStack_608;
  float afStack_604 [4];
  float fStack_5f4;
  float fStack_5f0;
  float fStack_5ec;
  float fStack_5e8;
  float fStack_5e4;
  float fStack_5e0;
  CVector3f CStack_5dc;
  float fStack_5d0;
  float afStack_5cc [2];
  CVector3i CStack_5c4;
  CVector3f CStack_5b8;
  float fStack_5ac;
  float afStack_5a8 [4];
  float fStack_598;
  float fStack_594;
  float afStack_590 [4];
  float fStack_580;
  float fStack_57c;
  float fStack_578;
  float fStack_574;
  CVector3f CStack_570;
  float fStack_564;
  float fStack_560;
  float fStack_55c;
  CVector3f CStack_558;
  float fStack_54c;
  float afStack_548 [4];
  float fStack_538;
  float fStack_534;
  float fStack_530;
  float fStack_52c;
  CVector3i CStack_528;
  float fStack_51c;
  float afStack_518 [4];
  float fStack_508;
  CVector3f CStack_504;
  CVector3i CStack_4f8;
  float fStack_4ec;
  float afStack_4e8 [2];
  CVector3i CStack_4e0;
  CVector3f CStack_4d4;
  CVector3f CStack_4c8;
  float fStack_4bc;
  float afStack_4b8 [4];
  float fStack_4a8;
  CVector3f CStack_4a4;
  float fStack_498;
  float afStack_494 [4];
  float fStack_484;
  CVector3f CStack_480;
  CVector3f CStack_474;
  CVector3f CStack_468;
  uint uStack_45c;
  float afStack_458 [2];
  CVector3f CStack_450;
  float fStack_444;
  float afStack_440 [2];
  CVector3f CStack_438;
  float fStack_42c;
  float afStack_428 [4];
  float fStack_418;
  float fStack_414;
  float fStack_410;
  float fStack_40c;
  float fStack_408;
  float fStack_404;
  float fStack_400;
  float fStack_3fc;
  float fStack_3f4;
  byte auStack_3ec [12];
  float afStack_3e0 [2];
  CVector3f CStack_3d8;
  float fStack_3cc;
  float afStack_3c8 [2];
  CVector3f CStack_3c0;
  CVector3f CStack_3b4;
  CVector3i CStack_3a8;
  CVector3f CStack_39c;
  CVector3f CStack_390;
  CVector3f CStack_384;
  CVector3f CStack_378;
  float fStack_36c;
  float afStack_368 [4];
  float fStack_358;
  CVector3f CStack_354;
  float fStack_348;
  float afStack_344 [5];
  CVector3f CStack_330;
  CVector3i CStack_324;
  CVector3f CStack_318;
  CVector3f CStack_30c;
  float fStack_300;
  float fStack_2fc;
  float fStack_2f4;
  float fStack_2f0;
  float fStack_2ec;
  CVector3f CStack_2e8;
  CVector3f CStack_2dc;
  float fStack_2d0;
  float fStack_2cc;
  float fStack_2c8;
  CVector3f CStack_2c4;
  CVector3f CStack_2b8;
  float fStack_2ac;
  float afStack_2a8 [2];
  CVector3i CStack_2a0;
  CVector3f CStack_294;
  CVector3f CStack_288;
  float fStack_27c;
  float afStack_278 [4];
  float fStack_268;
  float fStack_264;
  float fStack_260;
  float fStack_25c;
  CVector3f CStack_258;
  CVector3f CStack_24c;
  float fStack_240;
  float afStack_23c [4];
  float fStack_22c;
  CVector3f CStack_228;
  float fStack_21c;
  float afStack_218 [2];
  CVector3f CStack_210;
  float fStack_204;
  float fStack_200;
  float fStack_1fc;
  CVector3f CStack_1f8;
  float fStack_1ec;
  CVector3i CStack_1e0;
  CVector3f CStack_1d4;
  CVector3i CStack_1c8;
  CVector3i CStack_1bc;
  float fStack_1b0;
  float afStack_1ac [2];
  CVector3f CStack_1a4;
  float fStack_198;
  float afStack_194 [4];
  float fStack_184;
  CVector3i CStack_180;
  CVector3i CStack_174;
  CVector3f CStack_168;
  float fStack_15c;
  float afStack_158 [4];
  float fStack_148;
  CVector3f CStack_144;
  float fStack_138;
  float afStack_134 [2];
  CVector3i CStack_12c;
  CVector3f CStack_120;
  float fStack_114;
  float afStack_110 [2];
  CVector3f CStack_108;
  float fStack_fc;
  float fStack_f8;
  float fStack_f4;
  CVector3i CStack_f0;
  float fStack_e4;
  float afStack_e0 [2];
  CVector3f CStack_d8;
  float fStack_cc;
  float afStack_c8 [2];
  CVector3f CStack_c0;
  CVector3f CStack_b4;
  float fStack_a8;
  float afStack_a4 [2];
  CVector3i CStack_9c;
  float local_90;
  float afStack_8c [2];
  CVector3f CStack_84;
  float fStack_78;
  float afStack_74 [2];
  int iStack_6c;
  CDemonActor *pCStack_64;
  int iStack_60;
  int iStack_5c;
  float fStack_58;
  CDemonActor *local_54;
  CDemonActor *local_50;
  CPrye *local_4c;
  CDemonActor *pCStack_48;
  CDemonActor *pCStack_44;
  int iStack_40;
  int iStack_38;
  CDemonActor *pCStack_34;
  float fStack_30;
  CDemonActor *pCStack_24;
  float fStack_20;
  CDemonActor *pCStack_1c;
  float fStack_18;
  SPlayerInput *pSVar26;
  
  bVar22 = 0;
  if ((g_BYTE_01d1e35c & 1) == 0) {
    g_BYTE_01d1e35c = g_BYTE_01d1e35c | 1;
  }
  if ((g_BYTE_01d1e35c & 2) == 0) {
    g_BYTE_01d1e35c = g_BYTE_01d1e35c | 2;
  }
  local_54 = (CDemonActor *)0x41000000;
  local_50 = core_actor_cpp_castToClassHash_FUN_0040c840
                       ((CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14],
                        g_CPryeClassInfo.name_hash);
  pCVar11 = g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14];
  if (((pCVar11 != (CHero *)0x0) &&
      (EVar12 = (*(((pCVar11->base).base.vtable._uc)->_uc).getDeathState)(&pCVar11->base),
      0 < (int)EVar12)) ||
     ((local_4c != (CPrye *)0x0 &&
      (iVar6 = core_prye_cpp_CPrye_isPerformingAction_FUN_00527110(local_4c), iVar6 != 0)))) {
    return;
  }
  CStack_84.x = (float)g_MouseX;
  pCStack_48 = (CDemonActor *)g_MouseY;
  afStack_8c[0] = (float)g_INT_005fba18;
  fStack_a8 = (float)g_INT_005fba1c;
  if (0x1e0 < g_INT_005fba1c) {
    CStack_84.x = (float)((g_MouseX * 0x1e0) / g_INT_005fba1c);
    pCStack_48 = (CDemonActor *)((g_MouseY * 0x1e0) / g_INT_005fba1c);
    afStack_8c[0] = 8.96831e-43;
    fStack_a8 = 6.72623e-43;
  }
  if (this_ptr->screen_clear_enabled != 0) {
    fStack_a8 = 3.36312e-43;
    afStack_8c[0] = 4.48416e-43;
  }
  if ((int)CStack_84.x < 2) {
    CStack_84.x = 2.8026e-45;
  }
  if ((int)afStack_8c[0] + -2 < (int)CStack_84.x) {
    CStack_84.x = (float)((int)afStack_8c[0] + -2);
  }
  if ((int)pCStack_48 < 2) {
    pCStack_48 = (CDemonActor *)0x2;
  }
  if ((int)fStack_a8 + -2 < (int)pCStack_48) {
    pCStack_48 = (CDemonActor *)((int)fStack_a8 + -2);
  }
  CStack_84.z = 0.2;
  memset(player_control,0,0x34);
  piVar19 = &(player_control->action_state).use_item;
  if (g_PrevKeyboardState[this_ptr->key_use_item] == g_KeyboardState[this_ptr->key_use_item]) {
    *piVar19 = 0;
  }
  else {
    *piVar19 = (uint)(byte)g_KeyboardState[this_ptr->key_use_item];
  }
  piVar19 = &(player_control->action_state).light;
  if (g_PrevKeyboardState[this_ptr->key_light] == g_KeyboardState[this_ptr->key_light]) {
    *piVar19 = 0;
  }
  else {
    *piVar19 = (uint)(byte)g_KeyboardState[this_ptr->key_light];
  }
  piVar19 = &(player_control->action_state).draw;
  if (g_PrevKeyboardState[this_ptr->key_draw] == g_KeyboardState[this_ptr->key_draw]) {
    *piVar19 = 0;
  }
  else {
    *piVar19 = (uint)(byte)g_KeyboardState[this_ptr->key_draw];
  }
  iVar6 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,this_ptr->key_next_weapon);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_selectWeapon_FUN_004dbb40
              (&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->inventory,(CDemonActor *)0x0,5,1);
  }
  iVar6 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,this_ptr->key_prev_weapon);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_selectWeapon_FUN_004dbb40
              (&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->inventory,(CDemonActor *)0x0,5,-1);
  }
  iVar6 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,this_ptr->key_next_item);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_selectItem_FUN_004dbc40
              (&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->inventory,1);
  }
  iVar6 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,this_ptr->key_prev_item);
  if (iVar6 != 0) {
    core_inv_cpp_CInventory_selectItem_FUN_004dbc40
              (&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->inventory,-1);
  }
  fVar7 = (float)(*(((g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.vtable._ue)->_ue).
                   randomize)((CEnemy *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]);
  afStack_8c[0] = fVar7;
  iVar6 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,this_ptr->key_weapon_1);
  if ((iVar6 != 0) &&
     (core_inv_cpp_CInventory_selectWeapon_FUN_004dbb40
                (&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->inventory,(CDemonActor *)0x0,0,1),
     fVar7 == 0.0)) {
    (player_control->action_state).draw = 1;
  }
  iVar6 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,this_ptr->key_weapon_2);
  if ((iVar6 != 0) &&
     (core_inv_cpp_CInventory_selectWeapon_FUN_004dbb40
                (&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->inventory,(CDemonActor *)0x0,1,1),
     CStack_84.z == 0.0)) {
    (player_control->action_state).draw = 1;
  }
  iVar6 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,this_ptr->key_weapon_3);
  if ((iVar6 != 0) &&
     (core_inv_cpp_CInventory_selectWeapon_FUN_004dbb40
                (&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->inventory,(CDemonActor *)0x0,2,1),
     afStack_74[0] == 0.0)) {
    (player_control->action_state).draw = 1;
  }
  iVar6 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,this_ptr->key_weapon_4);
  if ((iVar6 != 0) &&
     (core_inv_cpp_CInventory_selectWeapon_FUN_004dbb40
                (&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->inventory,(CDemonActor *)0x0,3,1),
     iStack_6c == 0)) {
    (player_control->action_state).draw = 1;
  }
  iVar6 = (*g_CKeysPtr->vtable->getAndClearKeyState)(g_CKeysPtr,this_ptr->key_weapon_5);
  if ((iVar6 != 0) &&
     (core_inv_cpp_CInventory_selectWeapon_FUN_004dbb40
                (&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->inventory,(CDemonActor *)0x0,4,1),
     pCStack_64 == (CDemonActor *)0x0)) {
    (player_control->action_state).draw = 1;
  }
  if ((g_INT_01d22c9c != 0) ||
     (iVar6 = core_script_cpp_CScript_getLetterboxHeight_FUN_00528f60(g_CScriptPtr), 2 < iVar6)) {
    g_INT_01d22c9c = 0;
    g_INT_01d1e334 = 0;
    g_INT_01d1e324 = 0;
    g_MouseButtonFlags.dword = 0;
    g_CDemonActor_PTR_01d1e34c = (CDemonActor *)0x0;
    sound_sndmain_cpp_killAllSfx_FUN_00556c60();
    g_FLOAT_01d22c30 = 1e+30;
    g_INT_01d1e358 = g_CDemonSetPtr->selected_camera_index;
  }
  if (g_INT_01d22b48 < 0) {
    g_MouseButtonFlags.dword = 0;
    g_INT_01d1e334 = 0;
    g_CDemonActor_PTR_01d1e34c = (CDemonActor *)0x0;
    g_FLOAT_01d22c30 = 1e+30;
    g_INT_01d1e324 = 0;
  }
  if (this_ptr->goggles_active != 0) {
    if ((g_MouseButtonFlags.dword & 1) != 0) {
      if ((float10)0 < (float10)((int)this_ptr - iStack_40 / 2) / (float10)(iStack_5c / 2)) {
        (player_control->action_state).backup = 1;
      }
      else {
        (player_control->action_state).walk = 1;
      }
      if (this_ptr->always_run == 0) {
        bVar22 = g_KeyboardState[this_ptr->key_run];
      }
      else {
        bVar22 = g_KeyboardState[this_ptr->key_run] == '\0';
      }
      (player_control->action_state).run = (uint)bVar22;
    }
    fVar7 = (float)(iStack_38 - iStack_40 / 2) / (float)(iStack_40 / 2);
    player_control->turn_speed = fVar7;
    _Var3 = g_MouseButtonFlags;
    player_control->turn_speed =
         fVar7 * player_control->turn_speed * player_control->turn_speed * 0.25f;
    if ((_Var3.dword & 2) == 0) {
      return;
    }
    (player_control->action_state).fire = 1;
    return;
  }
  if (g_FLOAT_005fe9d4 < 0.0) {
    g_FLOAT_005fe9d4 = 0.25;
    core_setcolid_cpp_CDemonSet_init_FUN_0053ebe0(g_CDemonSetPtr);
    core_dcamera_cpp_CDemonCamera_screenToWorldCoord_FUN_00449eb0
              (&g_CDemonCameraInstance,iStack_38,(int)this_ptr,&CStack_1c8);
    pCVar24 = &CStack_2a0;
    CStack_2a0.x = CStack_1c8.x;
    *(uint *)((int)&CStack_2a0 + (uint)bVar22 * -8 + 4) =
         *(uint *)((int)&CStack_1c8 + (uint)bVar22 * -8 + 4);
    *(uint *)((int)&CStack_2a0 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
         *(uint *)((int)&CStack_1c8 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
    core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_00449f80
              (&g_CDemonCameraInstance,pCVar24,&CStack_618);
    CStack_2a0.x = CStack_618.x;
    *(uint *)((int)&CStack_2a0 + (uint)bVar22 * -8 + 4) =
         *(uint *)((int)&CStack_618 + (uint)bVar22 * -8 + 4);
    *(uint *)((int)&CStack_2a0 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
         *(uint *)((int)&CStack_618 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
    CStack_39c.x = (float)CStack_2a0.x * 0.00390625f;
    CStack_39c.y = (float)CStack_2a0.y * 0.00390625f;
    CStack_39c.z = (float)CStack_2a0.z * 0.00390625f;
    fStack_6f0 = g_CDemonCameraInstance.base.position.f.x;
    afStack_6ec[(uint)bVar22 * -2] =
         *(float *)((int)&g_CDemonCameraInstance + (uint)bVar22 * -8 + 8);
    fVar4 = CStack_39c.y;
    fVar7 = CStack_39c.x;
    afStack_6ec[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
         *(float *)((uint)bVar22 * -8 + 0x2038f58 + (uint)bVar22 * -8);
    CStack_570.x = fStack_6f0;
    *(float *)((int)&CStack_570 + (uint)bVar22 * -8 + 4) = afStack_6ec[(uint)bVar22 * -2];
    *(float *)((int)&CStack_570 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
         afStack_6ec[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
    afStack_194[2] = fVar7 - CStack_570.x;
    afStack_194[3] = fVar4 - CStack_570.y;
    fStack_184 = CStack_39c.z - CStack_570.z;
    fStack_444 = fVar7 - CStack_570.x;
    afStack_440[(uint)bVar22 * -2] = afStack_194[(uint)bVar22 * -2 + 3];
    afStack_440[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
         afStack_194[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4];
    fVar7 = SQRT(afStack_440[1] * afStack_440[1] +
                 fStack_444 * fStack_444 + afStack_440[0] * afStack_440[0]);
    if (fVar7 <= 0.0) {
      afStack_440[0] = 0.0;
      fStack_444 = 0.0;
      afStack_440[1] = 0.0;
    }
    else {
      fVar7 = 1.0 / fVar7;
      fStack_444 = fStack_444 * fVar7;
      afStack_440[0] = afStack_440[0] * fVar7;
      afStack_440[1] = afStack_440[1] * fVar7;
    }
    fStack_444 = fStack_444 * 1000.0f;
    afStack_440[0] = afStack_440[0] * 1000.0f;
    afStack_440[1] = afStack_440[1] * 1000.0f;
    fStack_114 = CStack_570.x + fStack_444;
    afStack_110[0] = CStack_570.y + afStack_440[0];
    afStack_110[1] = CStack_570.z + afStack_440[1];
    CStack_1f8.x = fStack_114;
    afStack_218[(uint)bVar22 * -2 + 9] = afStack_110[(uint)bVar22 * -2];
    afStack_218[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 10] =
         afStack_110[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
    if (&CStack_39c != (CVector3f *)(afStack_218 + 8)) {
      CStack_39c.x = CStack_1f8.x;
      CStack_39c.y = CStack_1f8.y;
      CStack_39c.z = CStack_1f8.z;
    }
    core_setcolid_cpp_CDemonSet_setRayType_FUN_0053ec90(g_CDemonSetPtr,4);
    core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10
              (g_CDemonSetPtr,(CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]);
    g_INT_01d22c2c = 0;
    iStack_60 = 0;
    while( true ) {
      iVar6 = iStack_60 + 1;
      bVar1 = 3 < iStack_60;
      pCVar17 = (CDemonActor *)g_INT_01d22c2c;
      iStack_60 = iVar6;
      if (((bVar1) ||
          (fVar7 = core_setcolid_cpp_CDemonSet_raycast_FUN_0053ccc0
                             (g_CDemonSetPtr,&CStack_570,&CStack_39c),
          pCVar17 = (CDemonActor *)g_INT_01d22c2c, fVar7 < 0.0)) || (0x3f800000 < (int)fVar7))
      goto LAB_004c23a6;
      pCVar14 = g_CDemonSetPtr->collision_actor;
      pCVar17 = (CDoor *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar14,g_CDoorClassInfo.name_hash);
      if (((pCVar17 != (CDemonActor *)0x0) &&
          (pCVar17 = core_actor_cpp_castToClassHash_FUN_0040c840(pCVar14,g_CDoorClassInfo.name_hash)
          , pCVar17[2].orient.vec.x == 0.0)) &&
         (iVar6 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                            (g_CEventListPtr,(char *)((int)&pCVar17[2].orient + 8)), iVar6 == 0))
      break;
      pCVar17 = (CBoxActor *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar14,g_CBoxActorClassInfo.name_hash);
      if (pCVar17 != (CDemonActor *)0x0) {
        pCVar13 = core_actor_cpp_castToClassHash_FUN_0040c840
                            (pCVar14,g_CBoxActorClassInfo.name_hash);
        pCVar17 = (CDemonActor *)g_INT_01d22c2c;
        if (pCVar13[2].process_order != 0) {
          g_INT_01d22c2c = (int)pCVar14;
          g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->hero_action = 4;
          pCVar17 = (CDemonActor *)g_INT_01d22c2c;
        }
        goto LAB_004c23a6;
      }
      pCVar13 = (CWeapon *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar14,g_CWeaponClassInfo.name_hash);
      pCVar17 = pCVar14;
      if (pCVar13 != (CDemonActor *)0x0) goto LAB_004c23a6;
      pCVar13 = (CAmmo *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar14,g_CAmmoClassInfo.name_hash);
      if (pCVar13 != (CDemonActor *)0x0) {
        pCVar17 = (CAmmo *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar14,g_CAmmoClassInfo.name_hash);
        iVar6 = (*((pCVar17->vtable)._ub)->canPickup)
                          (pCVar17,(CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]);
        pCVar17 = (CDemonActor *)g_INT_01d22c2c;
        if (iVar6 != 5) {
          pCVar17 = pCVar14;
        }
        goto LAB_004c23a6;
      }
      pCVar13 = core_actor_cpp_castToClassHash_FUN_0040c840
                          (pCVar14,g_CHealthItemClassInfo.name_hash);
      if (pCVar13 != (CDemonActor *)0x0) {
        pCVar17 = core_actor_cpp_castToClassHash_FUN_0040c840
                            (pCVar14,g_CHealthItemClassInfo.name_hash);
        iVar6 = (*((pCVar17->vtable)._ub)->canPickup)
                          (pCVar17,(CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]);
        pCVar17 = (CDemonActor *)g_INT_01d22c2c;
        if (iVar6 != 5) {
          pCVar17 = pCVar14;
        }
        goto LAB_004c23a6;
      }
      pCVar13 = (CLever *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar14,g_CLeverClassInfo.name_hash);
      if (pCVar13 != (CDemonActor *)0x0) {
        g_INT_01d22c2c = (int)pCVar14;
        g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->hero_action = 8;
        pCVar17 = (CDemonActor *)g_INT_01d22c2c;
        goto LAB_004c23a6;
      }
      pCVar13 = (CEnemy *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar14,g_CEnemyClassInfo.name_hash);
      if (pCVar13 != (CDemonActor *)0x0) {
        pCVar15 = (CCharacter *)
                  core_actor_cpp_castToClassHash_FUN_0040c840(pCVar14,g_CEnemyClassInfo.name_hash);
        EVar12 = (*(((pCVar15->base).vtable._uc)->_uc).getDeathState)(pCVar15);
        if (EVar12 == DEATH_STATE_ALIVE) goto LAB_004c23a6;
      }
      pCVar13 = (CNPC *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar14,g_CNPCClassInfo.name_hash);
      if (pCVar13 != (CDemonActor *)0x0) goto LAB_004c23a6;
      pCVar13 = (CConstruct *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar14,g_CConstructClassInfo.name_hash)
      ;
      if (((pCVar13 != (CDemonActor *)0x0) &&
          (pCVar13 = core_actor_cpp_castToClassHash_FUN_0040c840
                               (pCVar14,g_CConstructClassInfo.name_hash),
          pCVar13[0xa0].previous_transform_state.dirty_flags == 1)) &&
         (-1 < pCVar13[0xa0].render_needs_update)) {
        g_INT_01d22c2c =
             (int)(&pCVar13[0x9c].orient_matrix)[pCVar13[0xa0].render_needs_update * 2 + -1].m[1].y;
        g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->hero_action = 4;
        pCVar17 = (CDemonActor *)g_INT_01d22c2c;
        goto LAB_004c23a6;
      }
      pCVar13 = (CHero *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar14,g_CHeroClassInfo.name_hash);
      iVar6 = g_INT_01d5ba14;
      if ((pCVar13 != (CDemonActor *)0x0) &&
         (pCVar11 = (CHero *)core_actor_cpp_castToClassHash_FUN_0040c840
                                       (pCVar14,g_CHeroClassInfo.name_hash),
         pCVar11 != g_CHero_PTR_ARRAY_01d5ba04[iVar6])) goto LAB_004c23a6;
      pCVar17 = (CDemonActor *)g_INT_01d22c2c;
      if (pCVar14 != (CDemonActor *)g_INT_01d22c2c) {
        iVar18 = 0;
        iVar6 = 0;
        while ((pCVar17 = (CDemonActor *)g_INT_01d22c2c, iVar6 < g_CDemonSetPtr->actor_count &&
               ((pCVar17 = core_actor_cpp_castToClassHash_FUN_0040c840
                                     (*(CDemonActor **)((int)g_CDemonSetPtr->actors + iVar18),
                                      g_CTriggerClassInfo.name_hash), pCVar17 == (CDemonActor *)0x0
                || (pCVar14 != (CDemonActor *)pCVar17[2].orient_matrix.m[1].y))))) {
          iVar6 = iVar6 + 1;
          iVar18 = iVar18 + 4;
        }
      }
      g_INT_01d22c2c = (int)pCVar17;
      core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10(g_CDemonSetPtr,pCVar14);
      pCVar17 = (CDemonActor *)g_INT_01d22c2c;
      if ((fVar7 < 0.0) || (0x3f800000 < (int)fVar7)) goto LAB_004c23a6;
    }
    g_INT_01d22c2c = (int)pCVar14;
    g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->hero_action = 3;
    pCVar17 = (CDemonActor *)g_INT_01d22c2c;
LAB_004c23a6:
    g_INT_01d22c2c = (int)pCVar17;
    if (g_INT_01d22c2c == 0) {
      core_hero_cpp_CHero_clearHeroAction_FUN_004d3210(g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]);
    }
    else {
      pCVar17 = core_actor_cpp_castToClassHash_FUN_0040c840
                          ((CDemonActor *)g_INT_01d22c2c,g_CTriggerClassInfo.name_hash);
      class_name_hash = g_CTriggerClassInfo.name_hash;
      iVar18 = g_INT_01d5ba14;
      iVar6 = g_INT_01d22c2c;
      if (pCVar17 == (CDemonActor *)0x0) {
        g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->hero_action_actor =
             (CDemonActor *)g_INT_01d22c2c;
        g_CHero_PTR_ARRAY_01d5ba04[iVar18]->hero_action_target = (CDemonActor *)iVar6;
        g_CHero_PTR_ARRAY_01d5ba04[iVar18]->hero_action_range = 0.0;
        g_CHero_PTR_ARRAY_01d5ba04[iVar18]->hero_action_started = 1;
      }
      else {
        g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->hero_action = 1;
        iVar6 = g_INT_01d22c2c;
        g_CHero_PTR_ARRAY_01d5ba04[iVar18]->hero_action_actor = (CDemonActor *)g_INT_01d22c2c;
        pCVar17 = core_actor_cpp_castToClassHash_FUN_0040c840((CDemonActor *)iVar6,class_name_hash);
        iVar6 = g_INT_01d5ba14;
        g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->hero_action_target =
             (CDemonActor *)pCVar17[2].orient_matrix.m[1].y;
        g_CHero_PTR_ARRAY_01d5ba04[iVar6]->hero_action_range = 0.0;
        g_CHero_PTR_ARRAY_01d5ba04[iVar6]->hero_action_started = 1;
      }
    }
  }
  else {
    g_FLOAT_005fe9d4 = g_FLOAT_005fe9d4 - g_CGamePtr->delta_time_float;
  }
  if (iStack_38 < 0x20) {
    g_INT_01d22b48 = 3;
  }
  else if (iStack_40 + -0x20 < iStack_38) {
    g_INT_01d22b48 = 4;
  }
  else if ((int)this_ptr < 0x20) {
    g_INT_01d22b48 = 1;
  }
  else if (iStack_5c + -0x20 < (int)this_ptr) {
    g_INT_01d22b48 = 2;
  }
  else if (g_INT_01d22c2c == 0) {
    g_INT_01d22b48 = g_INT_01d22c2c;
    if (g_CDemonActor_PTR_01d1e34c != (CDemonActor *)0x0) {
      g_INT_01d22b48 = 7;
    }
  }
  else {
    iVar6 = core_actor_cpp_isOfClass_FUN_0040c790((CDemonActor *)g_INT_01d22c2c,"CEnemy");
    if (iVar6 == 0) {
      g_INT_01d22b48 = 5;
    }
    else {
      g_INT_01d22b48 = 6;
    }
  }
  pCStack_24 = (CDemonActor *)0x0;
  if ((g_INT_01d1e324 == 0) &&
     ((g_MouseButtonFlags.dword == 1 || ((g_MouseButtonFlags.dword & 2) != 0)))) {
    core_setcolid_cpp_CDemonSet_init_FUN_0053ebe0(g_CDemonSetPtr);
    core_dcamera_cpp_CDemonCamera_screenToWorldCoord_FUN_00449eb0
              (&g_CDemonCameraInstance,iStack_38,(int)this_ptr,&CStack_4e0);
    pCVar24 = &CStack_174;
    CStack_174.x = CStack_4e0.x;
    *(uint *)((int)&CStack_174 + (uint)bVar22 * -8 + 4) =
         *(uint *)((int)&CStack_4e0 + (uint)bVar22 * -8 + 4);
    *(uint *)((int)&CStack_174 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
         *(uint *)((int)&CStack_4e0 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
    core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_00449f80
              (&g_CDemonCameraInstance,pCVar24,(CVector3i *)(auStack_3ec + 8));
    CStack_174.x = auStack_3ec._8_4_;
    *(float *)((int)&CStack_174 + (uint)bVar22 * -8 + 4) = afStack_3e0[(uint)bVar22 * -2];
    *(float *)((int)&CStack_174 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
         afStack_3e0[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
    CStack_258.x = (float)CStack_174.x * 0.00390625f;
    CStack_258.y = (float)CStack_174.y * 0.00390625f;
    CStack_258.z = (float)CStack_174.z * 0.00390625f;
    local_90 = g_CDemonCameraInstance.base.position.f.x;
    afStack_8c[(uint)bVar22 * -2] = *(float *)((int)&g_CDemonCameraInstance + (uint)bVar22 * -8 + 8)
    ;
    afStack_8c[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
         *(float *)((uint)bVar22 * -8 + 0x2038f58 + (uint)bVar22 * -8);
    fVar4 = CStack_258.y;
    fVar7 = CStack_258.x;
    CStack_684.x = local_90;
    *(float *)((int)&CStack_684 + (uint)bVar22 * -8 + 4) = afStack_8c[(uint)bVar22 * -2];
    *(float *)((int)&CStack_684 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
         afStack_8c[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
    fStack_5d0 = fVar7 - CStack_684.x;
    afStack_5cc[0] = fVar4 - CStack_684.y;
    afStack_5cc[1] = CStack_258.z - CStack_684.z;
    fStack_27c = fVar7 - CStack_684.x;
    afStack_278[(uint)bVar22 * -2] = afStack_5cc[(uint)bVar22 * -2];
    afStack_278[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
         afStack_5cc[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
    fStack_58 = SQRT(afStack_278[1] * afStack_278[1] +
                     fStack_27c * fStack_27c + afStack_278[0] * afStack_278[0]);
    if (fStack_58 <= 0.0) {
      afStack_278[0] = 0.0;
      fStack_27c = 0.0;
      afStack_278[1] = 0.0;
    }
    else {
      fVar7 = 1.0 / fStack_58;
      fStack_27c = fStack_27c * fVar7;
      afStack_278[0] = afStack_278[0] * fVar7;
      afStack_278[1] = afStack_278[1] * fVar7;
    }
    fStack_27c = fStack_27c * 1000.0f;
    afStack_278[0] = afStack_278[0] * 1000.0f;
    afStack_278[1] = afStack_278[1] * 1000.0f;
    afStack_548[2] = CStack_684.x + fStack_27c;
    afStack_548[3] = CStack_684.y + afStack_278[0];
    fStack_538 = CStack_684.z + afStack_278[1];
    CStack_638.z = afStack_548[2];
    afStack_62c[(uint)bVar22 * -2] = afStack_548[(uint)bVar22 * -2 + 3];
    afStack_62c[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
         afStack_548[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4];
    if (&CStack_258 != (CVector3f *)&CStack_638.z) {
      CStack_258.x = CStack_638.z;
      CStack_258.y = afStack_62c[0];
      CStack_258.z = afStack_62c[1];
    }
    g_INT_01d1e354 = 0;
    core_setcolid_cpp_CDemonSet_setRayType_FUN_0053ec90(g_CDemonSetPtr,4);
    core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10
              (g_CDemonSetPtr,(CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]);
    iStack0000000c = 0;
    while( true ) {
      if (((3 < iStack0000000c) ||
          (fVar7 = core_setcolid_cpp_CDemonSet_raycast_FUN_0053ccc0
                             (g_CDemonSetPtr,&CStack_684,&CStack_258), fVar7 < 0.0)) ||
         (0x3f800000 < (int)fVar7)) goto LAB_004c122b;
      pCVar17 = g_CDemonSetPtr->collision_actor;
      pCVar14 = (CDoor *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar17,g_CDoorClassInfo.name_hash);
      if (((pCVar14 != (CDemonActor *)0x0) &&
          (pCVar14 = core_actor_cpp_castToClassHash_FUN_0040c840(pCVar17,g_CDoorClassInfo.name_hash)
          , pCVar14[2].orient.vec.x == 0.0)) &&
         (iVar6 = core_event_cpp_CEventList_evaluateCondition_FUN_00491aa0
                            (g_CEventListPtr,(char *)((int)&pCVar14[2].orient + 8)), iVar6 == 0))
      break;
      pCVar14 = (CBoxActor *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar17,g_CBoxActorClassInfo.name_hash);
      if (pCVar14 != (CDemonActor *)0x0) {
        pCVar14 = core_actor_cpp_castToClassHash_FUN_0040c840
                            (pCVar17,g_CBoxActorClassInfo.name_hash);
        if (pCVar14[2].process_order != 0) {
          pCStack_24 = pCVar17;
          g_INT_01d1e354 = 4;
        }
        goto LAB_004c122b;
      }
      pCVar14 = (CWeapon *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar17,g_CWeaponClassInfo.name_hash);
      if (pCVar14 != (CDemonActor *)0x0) {
        pCStack_24 = pCVar17;
        goto LAB_004c122b;
      }
      pCVar14 = (CAmmo *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar17,g_CAmmoClassInfo.name_hash);
      if (pCVar14 != (CDemonActor *)0x0) {
        pCVar14 = (CAmmo *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar17,g_CAmmoClassInfo.name_hash);
        iVar6 = (*((pCVar14->vtable)._ub)->canPickup)
                          (pCVar14,(CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]);
        if (iVar6 != 5) {
          pCStack_1c = pCVar17;
        }
        goto LAB_004c122b;
      }
      pCVar14 = core_actor_cpp_castToClassHash_FUN_0040c840
                          (pCVar17,g_CHealthItemClassInfo.name_hash);
      if (pCVar14 != (CDemonActor *)0x0) {
        pCVar14 = core_actor_cpp_castToClassHash_FUN_0040c840
                            (pCVar17,g_CHealthItemClassInfo.name_hash);
        iVar6 = (*((pCVar14->vtable)._ub)->canPickup)
                          (pCVar14,(CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]);
        if (iVar6 != 5) {
          pCStack_1c = pCVar17;
        }
        goto LAB_004c122b;
      }
      pCVar14 = (CLever *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar17,g_CLeverClassInfo.name_hash);
      if (pCVar14 != (CDemonActor *)0x0) {
        pCStack_24 = pCVar17;
        g_INT_01d1e354 = 8;
        goto LAB_004c122b;
      }
      pCVar14 = (CNPC *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar17,g_CNPCClassInfo.name_hash);
      if (pCVar14 != (CDemonActor *)0x0) {
        pCStack_24 = pCVar17;
        goto LAB_004c122b;
      }
      pCVar14 = (CHero *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar17,g_CHeroClassInfo.name_hash);
      if (pCVar14 != (CDemonActor *)0x0) {
        pCStack_24 = pCVar17;
        goto LAB_004c122b;
      }
      pCVar14 = (CConstruct *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar17,g_CConstructClassInfo.name_hash)
      ;
      if (((pCVar14 != (CDemonActor *)0x0) &&
          (pCVar14 = core_actor_cpp_castToClassHash_FUN_0040c840
                               (pCVar17,g_CConstructClassInfo.name_hash),
          pCVar14[0xa0].previous_transform_state.dirty_flags == 1)) &&
         (-1 < pCVar14[0xa0].render_needs_update)) {
        pCStack_24 = (CDemonActor *)
                     (&pCVar14[0x9c].orient_matrix)[pCVar14[0xa0].render_needs_update * 2 + -1].m[1]
                     .y;
        g_INT_01d1e354 = 4;
        goto LAB_004c122b;
      }
      pCVar14 = (CTrigger *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar17,g_CTriggerClassInfo.name_hash);
      if (pCVar14 != (CDemonActor *)0x0) {
        pCStack_24 = pCVar17;
        goto LAB_004c122b;
      }
      if (pCVar17 != pCStack_24) {
        iVar6 = 0;
        for (iVar18 = 0; iVar18 < g_CDemonSetPtr->actor_count; iVar18 = iVar18 + 1) {
          pCVar14 = core_actor_cpp_castToClassHash_FUN_0040c840
                              (*(CDemonActor **)((int)g_CDemonSetPtr->actors + iVar6),
                               g_CTriggerClassInfo.name_hash);
          if ((pCVar14 != (CDemonActor *)0x0) &&
             (pCVar17 == (CDemonActor *)pCVar14[2].orient_matrix.m[1].y)) {
            g_INT_01d1e354 = 1;
            pCStack_24 = pCVar14;
            break;
          }
          iVar6 = iVar6 + 4;
        }
      }
      core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10(g_CDemonSetPtr,pCVar17);
      if ((fVar7 < 0.0) || (iStack0000000c = iStack0000000c + 1, 0x3f800000 < (int)fVar7))
      goto LAB_004c122b;
    }
    pCStack_24 = pCVar17;
    g_INT_01d1e354 = 3;
LAB_004c122b:
    g_CDemonActor_PTR_01d1e350 = pCStack_24;
  }
  if ((pCStack_64 == (CDemonActor *)0x0) && ((g_MouseButtonFlags.dword & 2) != 0)) {
    (player_control->action_state).fire = 1;
  }
  if ((((unaff_retaddr != 0) &&
       (pCVar17 = *(CDemonActor **)(unaff_retaddr + 0x20c24), pCVar17 != (CDemonActor *)0x0)) &&
      ((pCVar17[2].orient.vec.x == 4.2039e-45 ||
       (((iVar6 = core_actor_cpp_isOfClass_FUN_0040c790(pCVar17,"CStorm"), iVar6 != 0 ||
         (iVar6 = core_actor_cpp_isOfClass_FUN_0040c790(pCVar17,"CHeal"), iVar6 != 0)) ||
        (iVar6 = core_actor_cpp_isOfClass_FUN_0040c790(pCVar17,"CFireStaff"), iVar6 != 0)))
       ))) && (g_CDemonActor_PTR_01d1e34c = (CDemonActor *)0x0, g_INT_01d22b48 == 5)) {
    g_INT_01d22b48 = 0;
  }
  if ((pCStack_64 == (CDemonActor *)0x0) || ((g_MouseButtonFlags.dword & 2) == 0)) {
    if (pCStack_64 == (CDemonActor *)0x0) {
      g_CDemonActor_PTR_01d1e34c = pCStack_64;
    }
  }
  else {
    if (((unaff_retaddr == 0) || (*(int *)(unaff_retaddr + 0x20c24) == 0)) ||
       (*(int *)(*(int *)(unaff_retaddr + 0x20c24) + 0x2e0) != 3)) {
      core_setcolid_cpp_CDemonSet_init_FUN_0053ebe0(g_CDemonSetPtr);
      core_dcamera_cpp_CDemonCamera_screenToWorldCoord_FUN_00449eb0
                (&g_CDemonCameraInstance,iStack_38,(int)this_ptr,&CStack_324);
      pCVar24 = &CStack_1bc;
      CStack_1bc.x = CStack_324.x;
      *(uint *)((int)&CStack_1bc + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_324 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_1bc + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
           *(uint *)((int)&CStack_324 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_00449f80
                (&g_CDemonCameraInstance,pCVar24,&CStack_180);
      CStack_1bc.x = CStack_180.x;
      *(uint *)((int)&CStack_1bc + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_180 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_1bc + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
           *(uint *)((int)&CStack_180 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      CStack_3d8.x = (float)CStack_1bc.x * 0.00390625f;
      CStack_3d8.y = (float)CStack_1bc.y * 0.00390625f;
      CStack_3d8.z = (float)CStack_1bc.z * 0.00390625f;
      fStack_1ec = g_CDemonCameraInstance.base.position.f.x;
      afStack_218[(uint)bVar22 * -2 + 0xc] =
           *(float *)((int)&g_CDemonCameraInstance + (uint)bVar22 * -8 + 8);
      afStack_218[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 0xd] =
           *(float *)((uint)bVar22 * -8 + 0x2038f58 + (uint)bVar22 * -8);
      fVar4 = CStack_3d8.y;
      fVar7 = CStack_3d8.x;
      CStack_294.x = fStack_1ec;
      *(float *)((int)&CStack_294 + (uint)bVar22 * -8 + 4) = afStack_218[(uint)bVar22 * -2 + 0xc];
      *(float *)((int)&CStack_294 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
           afStack_218[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 0xd];
      fStack_e4 = fVar7 - CStack_294.x;
      afStack_e0[0] = fVar4 - CStack_294.y;
      afStack_e0[1] = CStack_3d8.z - CStack_294.z;
      fStack_594 = fVar7 - CStack_294.x;
      afStack_590[(uint)bVar22 * -2] = afStack_e0[(uint)bVar22 * -2];
      afStack_590[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
           afStack_e0[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
      fVar7 = SQRT(afStack_590[1] * afStack_590[1] +
                   fStack_594 * fStack_594 + afStack_590[0] * afStack_590[0]);
      if (fVar7 <= 0.0) {
        afStack_590[0] = 0.0;
        fStack_594 = 0.0;
        afStack_590[1] = 0.0;
      }
      else {
        fVar7 = 1.0 / fVar7;
        fStack_594 = fStack_594 * fVar7;
        afStack_590[0] = afStack_590[0] * fVar7;
        afStack_590[1] = afStack_590[1] * fVar7;
      }
      fStack_594 = fStack_594 * 1000.0f;
      afStack_590[0] = afStack_590[0] * 1000.0f;
      afStack_590[1] = afStack_590[1] * 1000.0f;
      fStack_264 = CStack_294.x + fStack_594;
      fStack_260 = CStack_294.y + afStack_590[0];
      fStack_25c = CStack_294.z + afStack_590[1];
      CStack_108.x = fStack_264;
      afStack_110[(uint)bVar22 * -2 + 3] = afStack_278[(uint)bVar22 * -2 + 6];
      afStack_110[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
           afStack_278[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 7];
      if (&CStack_3d8 != (CVector3f *)(afStack_110 + 2)) {
        CStack_3d8.x = CStack_108.x;
        CStack_3d8.y = CStack_108.y;
        CStack_3d8.z = CStack_108.z;
      }
      core_setcolid_cpp_CDemonSet_setRayType_FUN_0053ec90(g_CDemonSetPtr,4);
      core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10
                (g_CDemonSetPtr,(CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]);
      iVar6 = 0;
      while (iVar6 < 4) {
        fStack_80c = core_setcolid_cpp_CDemonSet_raycast_FUN_0053ccc0
                               (g_CDemonSetPtr,&CStack_294,&CStack_3d8);
        if ((fStack_80c < 0.0) || (0x3f800000 < (int)fStack_80c)) break;
        pCVar15 = (CCharacter *)
                  core_actor_cpp_castToClassHash_FUN_0040c840
                            (g_CDemonSetPtr->collision_actor,g_CEnemyClassInfo.name_hash);
        if ((pCVar15 != (CCharacter *)0x0) &&
           (EVar12 = (*(((pCVar15->base).vtable._uc)->_uc).getDeathState)(pCVar15),
           EVar12 == DEATH_STATE_ALIVE)) {
          g_INT_01d22b48 = 5;
          g_CDemonActor_PTR_01d1e34c = (CDemonActor *)pCVar15;
          break;
        }
        core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10
                  (g_CDemonSetPtr,g_CDemonSetPtr->collision_actor);
        if ((fStack_80c < 0.0) || (iVar6 = iVar6 + 1, 0x3f800000 < (int)fStack_80c)) break;
      }
      if ((CCharacter *)g_CDemonActor_PTR_01d1e34c != (CCharacter *)0x0) {
        core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                  ((CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14],
                   &(((CCharacter *)g_CDemonActor_PTR_01d1e34c)->base).location.position,
                   (CVector3f *)auStack_6e0);
        auStack_3ec._0_4_ = auStack_6e0._0_4_;
        *(uint *)(auStack_3ec + (uint)bVar22 * -8 + 4) =
             *(uint *)(auStack_6e0 + (uint)bVar22 * -8 + 4);
        afStack_3e0[(uint)bVar22 * -2 + (uint)bVar22 * -2 + -1] =
             afStack_6d4[(uint)bVar22 * -2 + (uint)bVar22 * -2 + -1];
        core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_00576250
                  ((CVector3f *)auStack_3ec,&CStack_638);
        afStack_604[2] = CStack_638.x;
        afStack_604[(uint)bVar22 * -2 + 3] = afStack_62c[(uint)bVar22 * -2 + -2];
        afStack_604[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
             afStack_62c[(uint)bVar22 * -2 + (uint)bVar22 * -2 + -1];
        if ((afStack_604[3] <= -0.2617994f) || (0x3e860a91 < (int)afStack_604[3]))
        goto LAB_004c15df;
      }
    }
    else {
      core_setcolid_cpp_CDemonSet_init_FUN_0053ebe0(g_CDemonSetPtr);
      core_dcamera_cpp_CDemonCamera_screenToWorldCoord_FUN_00449eb0
                (&g_CDemonCameraInstance,iStack_38,(int)this_ptr,&CStack_4f8);
      pCVar24 = &CStack_3a8;
      CStack_3a8.x = CStack_4f8.x;
      *(uint *)((int)&CStack_3a8 + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_4f8 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_3a8 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
           *(uint *)((int)&CStack_4f8 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_00449f80
                (&g_CDemonCameraInstance,pCVar24,&CStack_9c);
      CStack_3a8.x = CStack_9c.x;
      *(uint *)((int)&CStack_3a8 + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_9c + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_3a8 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
           *(uint *)((int)&CStack_9c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      CStack_378.x = (float)CStack_3a8.x * 0.00390625f;
      CStack_378.y = (float)CStack_3a8.y * 0.00390625f;
      CStack_378.z = (float)CStack_3a8.z * 0.00390625f;
      fStack_2ac = g_CDemonCameraInstance.base.position.f.x;
      afStack_2a8[(uint)bVar22 * -2] =
           *(float *)((int)&g_CDemonCameraInstance + (uint)bVar22 * -8 + 8);
      afStack_2a8[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
           *(float *)((uint)bVar22 * -8 + 0x2038f58 + (uint)bVar22 * -8);
      fVar4 = CStack_378.y;
      fVar7 = CStack_378.x;
      CStack_144.x = fStack_2ac;
      *(float *)((int)&CStack_144 + (uint)bVar22 * -8 + 4) = afStack_2a8[(uint)bVar22 * -2];
      *(float *)((int)&CStack_144 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
           afStack_2a8[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
      fStack_a8 = fVar7 - CStack_144.x;
      afStack_a4[0] = fVar4 - CStack_144.y;
      afStack_a4[1] = CStack_378.z - CStack_144.z;
      fStack_21c = fVar7 - CStack_144.x;
      afStack_218[(uint)bVar22 * -2] = afStack_a4[(uint)bVar22 * -2];
      afStack_218[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
           afStack_a4[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
      fVar7 = SQRT(afStack_218[1] * afStack_218[1] +
                   fStack_21c * fStack_21c + afStack_218[0] * afStack_218[0]);
      if (fVar7 <= 0.0) {
        afStack_218[0] = 0.0;
        fStack_21c = 0.0;
        afStack_218[1] = 0.0;
      }
      else {
        fVar7 = 1.0 / fVar7;
        fStack_21c = fStack_21c * fVar7;
        afStack_218[0] = afStack_218[0] * fVar7;
        afStack_218[1] = afStack_218[1] * fVar7;
      }
      fStack_21c = fStack_21c * 1000.0f;
      afStack_218[0] = afStack_218[0] * 1000.0f;
      afStack_218[1] = afStack_218[1] * 1000.0f;
      fStack_648 = CStack_144.x + fStack_21c;
      fStack_644 = CStack_144.y + afStack_218[0];
      fStack_640 = CStack_144.z + afStack_218[1];
      CStack_2dc.x = fStack_648;
      *(uint *)((int)&CStack_2dc + (uint)bVar22 * -8 + 4) =
           *(uint *)((int)&CStack_678 + ((uint)bVar22 * -2 + 0xb) * 4 + 8);
      *(uint *)((int)&CStack_2dc + ((uint)bVar22 * -2 + (uint)bVar22 * -2 + 1) * 4 + 4) =
           *(uint *)((int)&CStack_678 + ((uint)bVar22 * -2 + (uint)bVar22 * -2 + 0xc) * 4 + 8)
      ;
      if (&CStack_378 != &CStack_2dc) {
        CStack_378.x = CStack_2dc.x;
        CStack_378.y = CStack_2dc.y;
        CStack_378.z = CStack_2dc.z;
      }
      core_setcolid_cpp_CDemonSet_setRayType_FUN_0053ec90(g_CDemonSetPtr,4);
      core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10
                (g_CDemonSetPtr,(CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]);
      core_setcolid_cpp_CDemonSet_raycast_FUN_0053ccc0(g_CDemonSetPtr,&CStack_144,&CStack_378);
      if (&g_CDemonSetPtr->collision_impact_position != (CVector3f *)&g_FLOAT_01d22c30) {
        g_FLOAT_01d22c30 = (g_CDemonSetPtr->collision_impact_position).x;
        g_FLOAT_01d22c38 = (g_CDemonSetPtr->collision_impact_position).z;
        g_FLOAT_01d22c34 = (g_CDemonSetPtr->collision_impact_position).y;
      }
      pCVar11 = g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14];
      pCVar16 = &(pCVar11->base).base.location;
      if (pCVar16 != (CLocation *)&g_CVector3f_01d1e328) {
        g_CVector3f_01d1e328.x = (pCVar16->position).x;
        g_CVector3f_01d1e328.z = (pCVar11->base).base.location.position.z;
        g_CVector3f_01d1e328.y = (pCVar11->base).base.location.position.y;
      }
    }
    (player_control->action_state).fire = 1;
  }
LAB_004c15df:
  if (((((g_MouseButtonFlags.dword & 2) != 0) && (unaff_retaddr != 0)) &&
      (*(int *)(unaff_retaddr + 0x20c24) != 0)) &&
     (*(int *)(*(int *)(unaff_retaddr + 0x20c24) + 0x2e0) == 7)) {
    (player_control->action_state).fire = 1;
  }
  if ((g_MouseButtonFlags.dword & 1) == 0) {
    g_INT_01d1e358 = g_CDemonSetPtr->selected_camera_index;
  }
  if ((g_MouseButtonFlags.dword == 1) && (g_CDemonSetPtr->selected_camera_index == g_INT_01d1e358))
  {
    g_FLOAT_01d22c30 = 1e+30;
    core_dcamera_cpp_CDemonCamera_screenToWorldCoord_FUN_00449eb0
              (&g_CDemonCameraInstance,iStack_38,(int)this_ptr,&CStack_690);
    pCVar17 = pCStack_24;
    CStack_69c.x = CStack_690.x;
    *(uint *)((int)&CStack_69c + (uint)bVar22 * -8 + 4) =
         *(uint *)((int)&CStack_690 + (uint)bVar22 * -8 + 4);
    *(uint *)((int)&CStack_69c + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
         *(uint *)((int)&CStack_690 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
    if (pCVar17 == (CDemonActor *)0x0) {
      if (((iStack_38 < 0x20) || (iStack_40 + -0x20 < iStack_38)) ||
         (((int)this_ptr < 0x20 || (iStack_5c + -0x20 < (int)this_ptr)))) {
        core_dcamera_cpp_CDemonCamera_screenToWorldCoord_FUN_00449eb0
                  (&g_CDemonCameraInstance,iStack_40 / 2,iStack_5c / 2,&CStack_528);
        pCVar24 = &CStack_5c4;
        CStack_5c4.x = CStack_528.x;
        *(uint *)((int)&CStack_5c4 + (uint)bVar22 * -8 + 4) =
             *(uint *)((int)&CStack_528 + (uint)bVar22 * -8 + 4);
        *(uint *)((int)&CStack_5c4 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
             *(uint *)((int)&CStack_528 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
        core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_00449f80
                  (&g_CDemonCameraInstance,pCVar24,&CStack_1e0);
        CStack_5c4.x = CStack_1e0.x;
        *(uint *)((int)&CStack_5c4 + (uint)bVar22 * -8 + 4) =
             *(uint *)((int)&CStack_1e0 + (uint)bVar22 * -8 + 4);
        *(uint *)((int)&CStack_5c4 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
             *(uint *)((int)&CStack_1e0 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
        afStack_5a8[2] = (float)CStack_5c4.x * 0.00390625f;
        afStack_5a8[3] = (float)CStack_5c4.y * 0.00390625f;
        fStack_598 = (float)CStack_5c4.z * 0.00390625f;
        core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_00449f80
                  (&g_CDemonCameraInstance,&CStack_69c,&CStack_12c);
        CStack_69c.x = CStack_12c.x;
        *(uint *)((int)&CStack_69c + (uint)bVar22 * -8 + 4) =
             *(uint *)((int)&CStack_12c + (uint)bVar22 * -8 + 4);
        *(uint *)((int)&CStack_69c + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
             *(uint *)((int)&CStack_12c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
        fStack_564 = (float)CStack_69c.x * 0.00390625f;
        fStack_560 = (float)CStack_69c.y * 0.00390625f;
        fStack_55c = (float)CStack_69c.z * 0.00390625f;
        fStack_4ec = (float)CStack_69c.x * 0.00390625f - afStack_5a8[2];
        afStack_4e8[0] = (float)CStack_69c.y * 0.00390625f - afStack_5a8[3];
        afStack_4e8[1] = (float)CStack_69c.z * 0.00390625f - fStack_598;
        fStack_54c = fStack_4ec;
        afStack_548[(uint)bVar22 * -2] = afStack_4e8[(uint)bVar22 * -2];
        afStack_548[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
             afStack_4e8[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
        fVar5 = fStack_55c;
        fVar4 = fStack_560;
        fVar7 = fStack_564;
        fStack_20 = SQRT(afStack_548[1] * afStack_548[1] + fStack_54c * fStack_54c);
        afStack_548[0] = 0.0;
        if (fStack_20 <= 0.0) {
          fStack_54c = 0.0;
          afStack_548[1] = 0.0;
        }
        else {
          fVar2 = 1.0 / fStack_20;
          fStack_54c = fStack_54c * fVar2;
          afStack_548[0] = fVar2 * 0.0;
          afStack_548[1] = afStack_548[1] * fVar2;
        }
        if ((pCStack_64 != (CDemonActor *)0x0) && ((g_MouseButtonFlags.dword & 2) != 0)) {
          if (g_INT_01d1e334 != 1) {
            g_INT_01d1e334 = 0;
          }
          goto LAB_004c3ec2;
        }
        fStack_60c = fStack_54c * unaff_EBX;
        fStack_608 = afStack_548[0] * unaff_EBX;
        afStack_604[0] = afStack_548[1] * unaff_EBX;
        afStack_23c[2] = fStack_54c * unaff_EBX;
        afStack_23c[(uint)bVar22 * -2 + 3] = afStack_604[(uint)bVar22 * -2 + -1];
        afStack_23c[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
             afStack_604[(uint)bVar22 * -2 + (uint)bVar22 * -2];
        fStack_5f4 = fVar7 + afStack_23c[2];
        fStack_5f0 = fVar4 + afStack_23c[3];
        fStack_5ec = fVar5 + fStack_22c;
        fStack_414 = fVar7 + afStack_23c[2];
        afStack_428[(uint)bVar22 * -2 + 6] = afStack_604[(uint)bVar22 * -2 + 5];
        afStack_428[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 7] =
             afStack_604[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 6];
        if ((int *)&stack0x00000000 != &g_CDemonLightInstance.base.rect_array[0x20].y_min) {
          g_CVector3f_01d1e328.x = fStack_414;
          g_CVector3f_01d1e328.y = fStack_410;
          g_CVector3f_01d1e328.z = fStack_40c;
        }
        g_FLOAT_01d1e344 = 0.0;
        g_INT_01d1e334 = 1;
      }
      else {
        core_dcamera_cpp_CDemonCamera_screenToWorldTransform_FUN_00449f80
                  (&g_CDemonCameraInstance,&CStack_69c,&CStack_f0);
        CStack_69c.x = CStack_f0.x;
        *(uint *)((int)&CStack_69c + (uint)bVar22 * -8 + 4) =
             *(uint *)((int)&CStack_f0 + (uint)bVar22 * -8 + 4);
        *(uint *)((int)&CStack_69c + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
             *(uint *)((int)&CStack_f0 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
        CStack_3b4.x = (float)CStack_69c.x * 0.00390625f;
        CStack_3b4.y = (float)CStack_69c.y * 0.00390625f;
        CStack_3b4.z = (float)CStack_69c.z * 0.00390625f;
        fStack_15c = g_CDemonCameraInstance.base.position.f.x;
        afStack_158[(uint)bVar22 * -2] =
             *(float *)((int)&g_CDemonCameraInstance + (uint)bVar22 * -8 + 8);
        afStack_158[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
             *(float *)((uint)bVar22 * -8 + 0x2038f58 + (uint)bVar22 * -8);
        fVar4 = CStack_3b4.y;
        fVar7 = CStack_3b4.x;
        CStack_354.x = fStack_15c;
        *(float *)((int)&CStack_354 + (uint)bVar22 * -8 + 4) = afStack_158[(uint)bVar22 * -2];
        *(float *)((int)&CStack_354 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8) =
             afStack_158[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
        fStack_2d0 = fVar7 - CStack_354.x;
        fStack_2cc = fVar4 - CStack_354.y;
        fStack_2c8 = CStack_3b4.z - CStack_354.z;
        afStack_344[2] = fVar7 - CStack_354.x;
        afStack_344[(uint)bVar22 * -2 + 3] =
             *(float *)((int)&CStack_2dc + ((uint)bVar22 * -2 + 3) * 4 + 4);
        afStack_344[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
             *(float *)((int)&CStack_2dc + ((uint)bVar22 * -2 + (uint)bVar22 * -2 + 4) * 4 + 4);
        fStack_18 = SQRT(afStack_344[4] * afStack_344[4] +
                         afStack_344[2] * afStack_344[2] + afStack_344[3] * afStack_344[3]);
        if (fStack_18 <= 0.0) {
          afStack_344[3] = 0.0;
          afStack_344[2] = 0.0;
          afStack_344[4] = 0.0;
        }
        else {
          fVar7 = 1.0 / fStack_18;
          afStack_344[2] = afStack_344[2] * fVar7;
          afStack_344[3] = afStack_344[3] * fVar7;
          afStack_344[4] = afStack_344[4] * fVar7;
        }
        afStack_344[2] = afStack_344[2] * 1000.0f;
        afStack_344[3] = afStack_344[3] * 1000.0f;
        afStack_344[4] = afStack_344[4] * 1000.0f;
        fStack_240 = CStack_354.x + afStack_344[2];
        afStack_23c[0] = CStack_354.y + afStack_344[3];
        afStack_23c[1] = CStack_354.z + afStack_344[4];
        CStack_30c.x = fStack_240;
        *(float *)((int)&CStack_30c + (uint)bVar22 * -8 + 4) = afStack_23c[(uint)bVar22 * -2];
        *(float *)((int)&CStack_30c + ((uint)bVar22 * -2 + (uint)bVar22 * -2 + 1) * 4 + 4) =
             afStack_23c[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
        if (&CStack_3b4 != &CStack_30c) {
          CStack_3b4.x = CStack_30c.x;
          CStack_3b4.y = CStack_30c.y;
          CStack_3b4.z = CStack_30c.z;
        }
        core_setcolid_cpp_CDemonSet_setRayType_FUN_0053ec90(g_CDemonSetPtr,4);
        core_setcolid_cpp_CDemonSet_ignore_FUN_0053ec10
                  (g_CDemonSetPtr,(CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]);
        core_setcolid_cpp_CDemonSet_raycast_FUN_0053ccc0(g_CDemonSetPtr,&CStack_354,&CStack_3b4);
        if ((pCStack_64 != (CDemonActor *)0x0) && ((g_MouseButtonFlags.dword & 2) != 0)) {
          if (g_INT_01d1e334 != 1) {
            g_INT_01d1e334 = 0;
          }
LAB_004c3ec2:
          g_FLOAT_01d22c30 = 1e+30;
          goto LAB_004c3ecc;
        }
        if (g_MouseButtonFlags.dword != 1) goto LAB_004c3ecc;
        if (&g_CDemonSetPtr->collision_impact_position != &g_CVector3f_01d1e328) {
          g_CVector3f_01d1e328.x = (g_CDemonSetPtr->collision_impact_position).x;
          g_CVector3f_01d1e328.z = (g_CDemonSetPtr->collision_impact_position).z;
          g_CVector3f_01d1e328.y = (g_CDemonSetPtr->collision_impact_position).y;
        }
        g_FLOAT_01d1e344 = 0.0;
        g_INT_01d1e334 = 1;
      }
LAB_004c3ed9:
      if (this_ptr->always_run == 0) {
        bVar23 = g_KeyboardState[this_ptr->key_run];
      }
      else {
        bVar23 = g_KeyboardState[this_ptr->key_run] == '\0';
      }
      (player_control->action_state).run = (uint)bVar23;
      if ((player_control->action_state).run == 0) {
        g_INT_01d1e348 = 0;
      }
      else {
        g_INT_01d1e348 = 1;
      }
    }
    else {
      if (((g_MouseButtonFlags.dword & 2) != 0) &&
         (g_CDemonActor_PTR_01d1e34c == (CDemonActor *)0x0)) {
        g_INT_01d1e320 = 1;
        if (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->action_pending == 0) {
          core_charactr_cpp_CCharacter_dropAllCarriedObjects_FUN_00431ce0
                    (&g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base);
          fStack_7f4 = 2.0;
        }
      }
      fStack_7f4 = fStack_7f4 - this_ptr->delta_time_float;
      this_ptr_01 = core_actor_cpp_castToClassHash_FUN_0040c840
                              (pCStack_24,g_CDoorClassInfo.name_hash);
      pCVar17 = pCStack_24;
      local_54 = this_ptr_01;
      pCVar8 = core_actor_cpp_castToClassHash_FUN_0040c840
                         (pCStack_24,g_CCharacterClassInfo.name_hash);
      local_50 = pCVar8;
      pCVar9 = (CPrye *)core_actor_cpp_castToClassHash_FUN_0040c840
                                  (pCVar17,g_CLeverClassInfo.name_hash);
      local_4c = pCVar9;
      pCStack_48 = core_actor_cpp_castToClassHash_FUN_0040c840
                             (pCVar17,g_CTriggerClassInfo.name_hash);
      pCVar10 = (CBoxActor *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar17,g_CBoxActorClassInfo.name_hash);
      pCStack_44 = pCVar10;
      pCStack_34 = (CMelee *)core_actor_cpp_castToClassHash_FUN_0040c840(pCVar17,g_CMeleeClassInfo.name_hash);
      actor_ptr = pCStack_24;
      this_ptr_02 = core_actor_cpp_castToClassHash_FUN_0040c840
                              (pCStack_24,g_CWeaponClassInfo.name_hash);
      pCVar13 = pCStack_34;
      pCVar14 = pCStack_48;
      this_ptr_00 = local_4c;
      pCVar17 = local_54;
      fStack_810 = 2.5;
      if (local_50 == (CDemonActor *)0x0) {
        if (this_ptr_01 == (CDemonActor *)0x0) {
          if (local_4c == (CPrye *)0x0) {
            if (pCStack_44 == (CDemonActor *)0x0) {
              if (pCStack_34 == (CDemonActor *)0x0) {
                if (this_ptr_02 == (CDemonActor *)0x0) {
                  if (pCStack_48 == (CDemonActor *)0x0) {
                    if ((g_MouseButtonFlags.dword == 1) &&
                       (&pCStack_24->location != (CLocation *)&g_CVector3f_01d1e328)) {
                      g_CVector3f_01d1e328.x = (pCStack_24->location).position.x;
                      g_CVector3f_01d1e328.z = (pCStack_24->location).position.z;
                      g_CVector3f_01d1e328.y = (pCStack_24->location).position.y;
                    }
                  }
                  else {
                    pCVar25 = &(g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.location.
                               position;
                    pfVar20 = (float *)((int)pCStack_48 + (uint)bVar22 * -8 + 0x24);
                    fStack_cc = (pCStack_48->location).position.x;
                    afStack_c8[(uint)bVar22 * -2] = *pfVar20;
                    afStack_c8[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
                         pfVar20[(uint)bVar22 * -2 + 1];
                    core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                              (pCVar14,pCVar25,&CStack_1d4);
                    pCVar17 = pCStack_48;
                    afStack_c8[0] =
                         (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.location.position.y
                    ;
                    (*((pCStack_48->vtable)._ub)->getBoundingBox)(pCStack_48,&CStack_7a4);
                    pCVar21 = &CStack_7a4;
                    pfVar20 = afStack_7bc;
                    for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
                      *pfVar20 = (pCVar21->min).x;
                      pCVar21 = (CBoundingBox3D *)((int)pCVar21 + ((uint)bVar22 * -2 + 1) * 4);
                      pfVar20 = pfVar20 + (uint)bVar22 * -2 + 1;
                    }
                    CStack_474.y = fStack_7ac;
                    CStack_474.x = 0.0;
                    CStack_474.z = 0.0;
                    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                              (pCVar17,&CStack_474,&CStack_5dc);
                    CStack_210.x = CStack_5dc.x;
                    afStack_218[(uint)bVar22 * -2 + 3] =
                         *(float *)((int)&CStack_5dc + (uint)bVar22 * -8 + 4);
                    afStack_218[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
                         *(float *)((int)&CStack_5dc + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
                    if (&CStack_474 != (CVector3f *)(afStack_218 + 2)) {
                      CStack_474.x = CStack_210.x;
                      CStack_474.y = CStack_210.y;
                      CStack_474.z = CStack_210.z;
                    }
                    if (&stack0x00000000 != g_CDemonLightInstance.base.camera_name + 0x54) {
                      g_CVector3f_01d1e328.x = fStack_cc;
                      g_CVector3f_01d1e328.y = afStack_c8[0];
                      g_CVector3f_01d1e328.z = afStack_c8[1];
                    }
                    if ((EBloodType *)&stack0x00000000 != &g_BloodParticles[6].blood_type) {
                      g_FLOAT_01d22c30 = CStack_474.x;
                      g_FLOAT_01d22c34 = CStack_474.y;
                      g_FLOAT_01d22c38 = CStack_474.z;
                    }
                  }
                }
                else {
                  pCVar25 = &(g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.location.
                             position;
                  pfVar20 = (float *)((int)this_ptr_02 + (uint)bVar22 * -8 + 0x24);
                  fStack_204 = (this_ptr_02->location).position.x;
                  afStack_218[(uint)bVar22 * -2 + 6] = *pfVar20;
                  afStack_218[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 7] =
                       pfVar20[(uint)bVar22 * -2 + 1];
                  core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                            (this_ptr_02,pCVar25,&CStack_2c4);
                  fStack_200 = (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.location.
                               position.y;
                  if ((int *)&stack0x00000000 !=
                      &g_CDemonLightInstance.base.cached_projection.center_y_fixed) {
                    g_CVector3f_01d1e328.x = fStack_204;
                    g_CVector3f_01d1e328.z = fStack_1fc;
                    g_CVector3f_01d1e328.y = fStack_200;
                  }
                  if (&this_ptr_02->location != (CLocation *)&g_FLOAT_01d22c30) {
                    g_FLOAT_01d22c30 = (this_ptr_02->location).position.x;
                    g_FLOAT_01d22c38 = (this_ptr_02->location).position.z;
                    g_FLOAT_01d22c34 = (this_ptr_02->location).position.y;
                  }
                }
              }
              else {
                pfVar20 = (float *)((int)pCStack_34 + (uint)bVar22 * -8 + 0x24);
                fStack_5e8 = (pCStack_34->location).position.x;
                afStack_604[(uint)bVar22 * -2 + 8] = *pfVar20;
                afStack_604[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 9] =
                     pfVar20[(uint)bVar22 * -2 + 1];
                (*((pCVar13->vtable)._ub)->getBoundingBox)(pCVar13,&CStack_774);
                pCVar21 = &CStack_774;
                pfVar20 = afStack_78c;
                for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
                  *pfVar20 = (pCVar21->min).x;
                  pCVar21 = (CBoundingBox3D *)((int)pCVar21 + ((uint)bVar22 * -2 + 1) * 4);
                  pfVar20 = pfVar20 + (uint)bVar22 * -2 + 1;
                }
                CStack_3c0.z = fStack_778;
                CStack_3c0.x = (float)this_ptr_00;
                CStack_3c0.y = (float)this_ptr_00;
                core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                          (pCStack_34,&CStack_3c0,&CStack_330);
                CStack_678.x = CStack_330.x;
                *(uint *)((int)&CStack_678 + (uint)bVar22 * -8 + 4) =
                     *(uint *)((int)&CStack_330 + (uint)bVar22 * -8 + 4);
                *(uint *)((int)&CStack_678 + ((uint)bVar22 * -2 + (uint)bVar22 * -2) * 4 + 8)
                     = *(uint *)((int)&CStack_330 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8)
                ;
                if (&CStack_3c0 != &CStack_678) {
                  CStack_3c0.x = CStack_678.x;
                  CStack_3c0.y = CStack_678.y;
                  CStack_3c0.z = CStack_678.z;
                }
                fStack_5e4 = (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.location.
                             position.y;
                if ((int *)&stack0x00000000 != &g_CDemonLightInstance.base.rect_array[0x3d].y_max) {
                  g_CVector3f_01d1e328.x = fStack_5e8;
                  g_CVector3f_01d1e328.z = fStack_5e0;
                  g_CVector3f_01d1e328.y = fStack_5e4;
                }
                if ((float *)&stack0x00000000 != &g_BloodParticles[4].base.acceleration.y) {
                  g_FLOAT_01d22c30 = CStack_3c0.x;
                  g_FLOAT_01d22c34 = CStack_3c0.y;
                  g_FLOAT_01d22c38 = CStack_3c0.z;
                }
              }
            }
            else {
              pCVar11 = g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14];
              pfVar20 = (float *)((int)pCStack_44 + (uint)bVar22 * -8 + 0x24);
              fStack_42c = (pCStack_44->location).position.x;
              afStack_428[(uint)bVar22 * -2] = *pfVar20;
              afStack_428[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
                   pfVar20[(uint)bVar22 * -2 + 1];
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                        (pCStack_44,&(pCVar11->base).base.location.position,&CStack_6a8);
              afStack_428[0] =
                   (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.location.position.y;
              if ((CRect *)&stack0x00000000 != g_CDemonLightInstance.base.rect_array + 0x22) {
                g_CVector3f_01d1e328.x = fStack_42c;
                g_CVector3f_01d1e328.z = afStack_428[1];
                g_CVector3f_01d1e328.y = afStack_428[0];
              }
              if (&pCVar10->location != (CLocation *)&g_FLOAT_01d22c30) {
                g_FLOAT_01d22c30 = (pCVar10->location).position.x;
                g_FLOAT_01d22c38 = (pCVar10->location).position.z;
                g_FLOAT_01d22c34 = (pCVar10->location).position.y;
              }
            }
          }
          else {
            pCVar25 = &(g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.location.position;
            pfVar20 = (float *)((int)local_4c + (uint)bVar22 * -8 + 0x24);
            afStack_494[2] = (local_4c->base).base.base.location.position.x;
            afStack_494[(uint)bVar22 * -2 + 3] = *pfVar20;
            afStack_494[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] = pfVar20[(uint)bVar22 * -2 + 1];
            core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                      ((CDemonActor *)this_ptr_00,pCVar25,&CStack_558);
            pCVar11 = g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14];
            fStack_348 = CStack_558.x;
            afStack_344[(uint)bVar22 * -2] = *(float *)((int)&CStack_558 + (uint)bVar22 * -8 + 4);
            afStack_344[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
                 *(float *)((int)&CStack_558 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
            afStack_494[3] = (pCVar11->base).base.location.position.y;
            if (0.0 <= afStack_344[1]) {
              CStack_84.x = 0.0;
              CStack_84.y = 0.0;
              CStack_84.z = 2.0;
              core_actor_cpp_CDemonActor_transformVector_FUN_00408b00
                        ((CDemonActor *)local_4c,&CStack_84,&CStack_468);
              afStack_278[2] = CStack_468.x;
              afStack_278[(uint)bVar22 * -2 + 3] =
                   *(float *)((int)&CStack_468 + (uint)bVar22 * -8 + 4);
              afStack_278[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
                   *(float *)((int)&CStack_468 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
              afStack_494[2] = afStack_494[2] + afStack_278[2];
              afStack_494[3] = afStack_494[3] + afStack_278[3];
              fStack_484 = fStack_484 + fStack_268;
            }
            else {
              CStack_d8.x = 0.0;
              CStack_d8.y = 0.0;
              CStack_d8.z = -2.0;
              core_actor_cpp_CDemonActor_transformVector_FUN_00408b00
                        ((CDemonActor *)this_ptr_00,&CStack_d8,&CStack_2b8);
              afStack_158[2] = CStack_2b8.x;
              afStack_158[(uint)bVar22 * -2 + 3] =
                   *(float *)((int)&CStack_2b8 + (uint)bVar22 * -8 + 4);
              afStack_158[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
                   *(float *)((int)&CStack_2b8 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
              afStack_494[2] = afStack_494[2] + afStack_158[2];
              afStack_494[3] = afStack_494[3] + afStack_158[3];
              fStack_484 = fStack_484 + fStack_148;
            }
            if ((CRect *)&stack0x00000000 != g_CDemonLightInstance.base.rect_array + 0x28) {
              g_CVector3f_01d1e328.x = afStack_494[2];
              g_CVector3f_01d1e328.y = afStack_494[3];
              g_CVector3f_01d1e328.z = fStack_484;
            }
            pCVar16 = &(pCVar9->base).base.base.location;
            if (pCVar16 != (CLocation *)&g_FLOAT_01d22c30) {
              g_FLOAT_01d22c30 = (pCVar16->position).x;
              g_FLOAT_01d22c38 = (pCVar9->base).base.base.location.position.z;
              g_FLOAT_01d22c34 = (pCVar9->base).base.base.location.position.y;
            }
          }
        }
        else if ((this_ptr_01[7].lifecycle_state == ACTOR_NOT_CREATED) &&
                (this_ptr_01[2].location.position.z != 0.0)) {
          (*((this_ptr_01->vtable)._ub)->getBoundingBox)(this_ptr_01,&CStack_75c);
          pCVar21 = &CStack_75c;
          pfVar20 = &fStack_714;
          for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
            *pfVar20 = (pCVar21->min).x;
            pCVar21 = (CBoundingBox3D *)((int)pCVar21 + ((uint)bVar22 * -2 + 1) * 4);
            pfVar20 = pfVar20 + (uint)bVar22 * -2 + 1;
          }
          fStack_4bc = fStack_714 + fStack_708;
          afStack_4b8[0] = fStack_710 + fStack_704;
          afStack_4b8[1] = fStack_70c + fStack_700;
          fStack_3cc = fStack_714 + fStack_708;
          afStack_3c8[(uint)bVar22 * -2] = afStack_4b8[(uint)bVar22 * -2];
          afStack_3c8[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
               afStack_4b8[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
          pCVar25 = &CStack_4a4;
          afStack_368[2] = fStack_3cc * 0.5f;
          afStack_368[3] = afStack_3c8[0] * 0.5f;
          fStack_358 = afStack_3c8[1] * 0.5f;
          CStack_4a4.x = fStack_3cc * 0.5f;
          *(float *)((int)&CStack_4a4 + (uint)bVar22 * -8 + 4) = afStack_368[(uint)bVar22 * -2 + 3];
          *(float *)((int)&CStack_4a4 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
               afStack_368[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4];
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(this_ptr_01,pCVar25,&CStack_6fc)
          ;
          pCVar25 = &(g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.location.position;
          fStack_138 = CStack_6fc.x;
          afStack_134[(uint)bVar22 * -2] = *(float *)((int)&CStack_6fc + (uint)bVar22 * -8 + 4);
          afStack_134[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
               *(float *)((int)&CStack_6fc + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0(this_ptr_01,pCVar25,&CStack_318)
          ;
          fStack_5ac = CStack_318.x;
          afStack_5a8[(uint)bVar22 * -2] = *(float *)((int)&CStack_318 + (uint)bVar22 * -8 + 4);
          afStack_5a8[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
               *(float *)((int)&CStack_318 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
          (*((this_ptr_01->vtable)._ub)->getBoundingBox)(this_ptr_01,&CStack_72c);
          pCVar21 = &CStack_72c;
          pfVar20 = afStack_7d4;
          for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
            *pfVar20 = (pCVar21->min).x;
            pCVar21 = (CBoundingBox3D *)((int)pCVar21 + ((uint)bVar22 * -2 + 1) * 4);
            pfVar20 = pfVar20 + (uint)bVar22 * -2 + 1;
          }
          afStack_134[0] = afStack_7d4[0];
          if (0.0 <= afStack_5a8[1]) {
            CStack_384.x = 0.0;
            CStack_384.y = 0.0;
            CStack_384.z = 1.5;
            core_actor_cpp_CDemonActor_transformVector_FUN_00408b00
                      (this_ptr_01,&CStack_384,&CStack_228);
            fStack_36c = CStack_228.x;
            afStack_368[(uint)bVar22 * -2] = *(float *)((int)&CStack_228 + (uint)bVar22 * -8 + 4);
            afStack_368[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
                 *(float *)((int)&CStack_228 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
            fStack_138 = fStack_138 + fStack_36c;
            afStack_134[0] = afStack_134[0] + afStack_368[0];
            afStack_134[1] = afStack_134[1] + afStack_368[1];
          }
          else {
            CStack_c0.z = -1.5;
            CStack_c0.x = 0.0;
            CStack_c0.y = 0.0;
            core_actor_cpp_CDemonActor_transformVector_FUN_00408b00
                      (this_ptr_01,&CStack_c0,&CStack_288);
            afStack_6d4[2] = CStack_288.x;
            afStack_6d4[(uint)bVar22 * -2 + 3] =
                 *(float *)((int)&CStack_288 + (uint)bVar22 * -8 + 4);
            afStack_6d4[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
                 *(float *)((int)&CStack_288 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
            fStack_138 = fStack_138 + afStack_6d4[2];
            afStack_134[0] = afStack_134[0] + afStack_6d4[3];
            afStack_134[1] = afStack_134[1] + fStack_6c4;
          }
          if (&stack0x00000000 != g_CDemonLightInstance.base.camera_name + 0xc0) {
            g_CVector3f_01d1e328.x = fStack_138;
            g_CVector3f_01d1e328.y = afStack_134[0];
            g_CVector3f_01d1e328.z = afStack_134[1];
          }
          (*((local_54->vtable)._ub)->getBoundingBox)(local_54,&CStack_7ec);
          pCVar21 = &CStack_7ec;
          pfVar20 = &fStack_744;
          for (iVar6 = 6; iVar6 != 0; iVar6 = iVar6 + -1) {
            *pfVar20 = (pCVar21->min).x;
            pCVar21 = (CBoundingBox3D *)((int)pCVar21 + ((uint)bVar22 * -2 + 1) * 4);
            pfVar20 = pfVar20 + (uint)bVar22 * -2 + 1;
          }
          fStack_1b0 = fStack_744 + fStack_738;
          afStack_1ac[0] = fStack_740 + fStack_734;
          afStack_1ac[1] = fStack_73c + fStack_730;
          fStack_408 = fStack_744 + fStack_738;
          afStack_428[(uint)bVar22 * -2 + 9] = afStack_1ac[(uint)bVar22 * -2];
          pCVar17 = local_54;
          afStack_428[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 10] =
               afStack_1ac[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
          pCVar25 = &CStack_438;
          fStack_198 = fStack_408 * 0.5f;
          afStack_194[0] = fStack_404 * 0.5f;
          afStack_194[1] = fStack_400 * 0.5f;
          CStack_438.x = fStack_408 * 0.5f;
          *(float *)((int)&CStack_438 + (uint)bVar22 * -8 + 4) = afStack_194[(uint)bVar22 * -2];
          *(float *)((int)&CStack_438 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
               afStack_194[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80(pCVar17,pCVar25,&CStack_168);
          afStack_428[2] = CStack_168.x;
          afStack_428[(uint)bVar22 * -2 + 3] = *(float *)((int)&CStack_168 + (uint)bVar22 * -8 + 4);
          afStack_428[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
               *(float *)((int)&CStack_168 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
          if ((float *)&stack0x00000000 != &g_BloodParticles[5].base.previous_position.z) {
            g_FLOAT_01d22c30 = afStack_428[2];
            g_FLOAT_01d22c34 = afStack_428[3];
            g_FLOAT_01d22c38 = fStack_418;
          }
        }
        else {
          pCVar25 = &(g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.location.position;
          pfVar20 = (float *)((int)local_54 + (uint)bVar22 * -8 + 0x9c0);
          fStack_51c = local_54[7].orient_matrix.m[2].x;
          afStack_518[(uint)bVar22 * -2] = *pfVar20;
          afStack_518[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] = pfVar20[(uint)bVar22 * -2 + 1];
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0(pCVar17,pCVar25,&CStack_4c8);
          afStack_62c[2] = CStack_4c8.x;
          afStack_62c[(uint)bVar22 * -2 + 3] = *(float *)((int)&CStack_4c8 + (uint)bVar22 * -8 + 4);
          afStack_62c[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
               *(float *)((int)&CStack_4c8 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
          if (0.0 <= fStack_61c) {
            CStack_450.z = 1.5;
            CStack_450.x = 0.0;
            CStack_450.y = -3.5;
            core_actor_cpp_CDemonActor_transformVector_FUN_00408b00(pCVar17,&CStack_450,&CStack_b4);
            fStack_534 = CStack_b4.x;
            afStack_548[(uint)bVar22 * -2 + 6] = *(float *)((int)&CStack_b4 + (uint)bVar22 * -8 + 4)
            ;
            afStack_548[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 7] =
                 *(float *)((int)&CStack_b4 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
            fStack_51c = fStack_51c + fStack_534;
            afStack_518[0] = afStack_518[0] + fStack_530;
            afStack_518[1] = afStack_518[1] + fStack_52c;
          }
          else {
            CStack_5b8.x = 0.0;
            CStack_5b8.z = -1.5;
            CStack_5b8.y = -3.5;
            core_actor_cpp_CDemonActor_transformVector_FUN_00408b00
                      (local_54,&CStack_5b8,&CStack_24c);
            afStack_590[2] = CStack_24c.x;
            afStack_590[(uint)bVar22 * -2 + 3] =
                 *(float *)((int)&CStack_24c + (uint)bVar22 * -8 + 4);
            afStack_590[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
                 *(float *)((int)&CStack_24c + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
            fStack_51c = fStack_51c + afStack_590[2];
            afStack_518[0] = afStack_518[0] + afStack_590[3];
            afStack_518[1] = afStack_518[1] + fStack_580;
          }
          if ((CRect *)&stack0x00000000 != g_CDemonLightInstance.base.rect_array + 0x31) {
            g_CVector3f_01d1e328.x = fStack_51c;
            g_CVector3f_01d1e328.y = afStack_518[0];
            g_CVector3f_01d1e328.z = afStack_518[1];
          }
          pCVar25 = local_54[7].orient_matrix.m + 2;
          if (pCVar25 != (CVector3f *)&g_FLOAT_01d22c30) {
            g_FLOAT_01d22c30 = pCVar25->x;
            g_FLOAT_01d22c38 = local_54[7].orient_matrix.m[2].z;
            g_FLOAT_01d22c34 = local_54[7].orient_matrix.m[2].y;
          }
        }
      }
      else {
        iVar6 = core_actor_cpp_isOfClass_FUN_0040c790(local_50,"CEnemy");
        if (iVar6 == 0) {
          pCVar11 = g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14];
          pfVar20 = (float *)((int)local_50 + (uint)bVar22 * -8 + 0x24);
          afStack_518[2] = (local_50->location).position.x;
          afStack_518[(uint)bVar22 * -2 + 3] = *pfVar20;
          afStack_518[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] = pfVar20[(uint)bVar22 * -2 + 1];
          afStack_518[3] = (pCVar11->base).base.location.position.y;
          CStack_4d4.x = 0.0;
          CStack_4d4.y = 0.0;
          CStack_4d4.z = 2.0;
          core_actor_cpp_CDemonActor_transformVector_FUN_00408b00(local_50,&CStack_4d4,&CStack_480);
          afStack_4b8[2] = CStack_480.x;
          afStack_4b8[(uint)bVar22 * -2 + 3] = *(float *)((int)&CStack_480 + (uint)bVar22 * -8 + 4);
          afStack_4b8[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 4] =
               *(float *)((int)&CStack_480 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
          afStack_518[2] = afStack_518[2] + afStack_4b8[2];
          afStack_518[3] = afStack_518[3] + afStack_4b8[3];
          fStack_508 = fStack_508 + fStack_4a8;
          if ((int *)&stack0x00000000 != &g_CDemonLightInstance.base.rect_array[0x30].x_max) {
            g_CVector3f_01d1e328.x = afStack_518[2];
            g_CVector3f_01d1e328.y = afStack_518[3];
            g_CVector3f_01d1e328.z = fStack_508;
          }
          if (&pCVar8->location != (CLocation *)&g_FLOAT_01d22c30) {
            g_FLOAT_01d22c30 = (pCVar8->location).position.x;
            g_FLOAT_01d22c38 = (pCVar8->location).position.z;
            g_FLOAT_01d22c34 = (pCVar8->location).position.y;
          }
          fStack_810 = 3.0;
        }
        else {
          pCVar11 = (CHero *)core_actor_cpp_castToClassHash_FUN_0040c840
                                       (actor_ptr,g_CConstructClassInfo.name_hash);
          if (pCVar11 != (CHero *)0x0) {
            fStack_810 = 5.0;
            (*(((pCVar11->base).base.vtable._uh)->_uh).reset)(pCVar11);
            uStack_45c = uStack_65c;
            afStack_458[(uint)bVar22 * -2] =
                 *(float *)((int)&CStack_678 + ((uint)bVar22 * -2 + 6) * 4 + 8);
            afStack_458[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
                 *(float *)((int)&CStack_678 + ((uint)bVar22 * -2 + (uint)bVar22 * -2 + 7) * 4 + 8);
            if ((int *)&stack0x00000000 != &g_CDemonLightInstance.base.rect_array[0x24].y_max) {
              g_CVector3f_01d1e328.x = afStack_458[0];
              g_CVector3f_01d1e328.y = afStack_458[1];
              g_CVector3f_01d1e328.z = CStack_450.x;
            }
            if ((float *)&stack0x00000000 != &g_BloodParticles[6].base.lifetime_remaining) {
              g_FLOAT_01d22c30 = afStack_458[0];
              g_FLOAT_01d22c34 = afStack_458[1];
              g_FLOAT_01d22c38 = CStack_450.x;
            }
          }
        }
      }
      if ((pCStack_64 == (CDemonActor *)0x0) || ((g_MouseButtonFlags.dword & 2) == 0)) {
        g_FLOAT_01d1e344 = 0.0;
        g_INT_01d1e334 = 1;
        if (g_CDemonActor_PTR_01d1e34c != (CDemonActor *)0x0) goto LAB_004c3ec2;
LAB_004c3ecc:
        if (g_INT_01d1e334 != 0) goto LAB_004c3ed9;
      }
      else {
        g_FLOAT_01d22c30 = 1e+30;
        g_INT_01d1e334 = 0;
      }
    }
  }
  pCVar11 = g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14];
  fStack_78 = (pCVar11->base).base.location.position.x - g_CVector3f_01d1e328.x;
  afStack_74[0] = (pCVar11->base).base.location.position.y - g_CVector3f_01d1e328.y;
  afStack_74[1] = (pCVar11->base).base.location.position.z - g_CVector3f_01d1e328.z;
  fStack_498 = fStack_78;
  afStack_494[(uint)bVar22 * -2] = afStack_74[(uint)bVar22 * -2];
  afStack_494[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
       afStack_74[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1];
  fStack_804 = SQRT(afStack_494[1] * afStack_494[1] +
                    fStack_498 * fStack_498 + afStack_494[0] * afStack_494[0]);
  if (((g_INT_01d1e334 == 0) || (g_CDemonActor_PTR_01d1e34c != (CDemonActor *)0x0)) &&
     ((float)9.9999999999999991e+28 <= g_FLOAT_01d22c30)) goto LAB_004c1e34;
  if (fStack_804 - fStack_804 * (float)0.25 <
      ABS(g_CVector3f_01d1e328.y -
          (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.location.position.y)) {
    g_INT_01d1e320 = 0;
    g_FLOAT_01d22c30 = 1e+30;
    g_INT_01d1e334 = 0;
  }
  this_ptr_03 = core_path_cpp_getPathMap_FUN_0050ced0((CLocation *)&g_CVector3f_01d1e328);
  iVar6 = core_path_cpp_CPathMap_findPathWithRetry_FUN_0050c680
                    (this_ptr_03,
                     &(g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.location.position,
                     &CStack_120,0);
  if (iVar6 == 0) {
    g_INT_01d1e334 = 0;
  }
  else {
    fStack_800 = core_actor_cpp_normalizeAngleToPi_FUN_0040cfa0
                           (CStack_120.y -
                            (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.orient.vec.y);
    fVar7 = fStack_800 * 0.3183099f * (float)4;
    player_control->turn_speed = fVar7;
    if (fVar7 < -fStack_808) {
      player_control->turn_speed = ABS(fStack_800) * -fStack_808 * (float)2;
    }
    if (fStack_808 < player_control->turn_speed) {
      player_control->turn_speed = ABS(fStack_800) * fStack_808 * (float)2;
    }
    if (ABS(player_control->turn_speed) < (float)0.080000000000000002) {
      player_control->turn_speed = 0.0;
    }
    iVar6 = g_INT_01d1e348;
    (player_control->action_state).walk = 1;
    if (iVar6 != 0) {
      (player_control->action_state).run = 1;
    }
  }
  if (((fStack_804 < fStack_810 * 0.5f) && (g_INT_01d1e348 == 0)) ||
     ((fStack_804 < fStack_810 * (float)1.5 && (g_INT_01d1e348 == 1)))) {
    (player_control->action_state).walk = 0;
    if ((float)9.9999999999999991e+28 <= g_FLOAT_01d22c30) {
      g_INT_01d1e334 = 0;
    }
    else {
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                ((CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14],&g_CVector3f_01d1e328,
                 &CStack_504);
      fStack_66c = CStack_504.x;
      *(uint *)((int)&CStack_678 + ((uint)bVar22 * -2 + 2) * 4 + 8) =
           *(uint *)((int)&CStack_504 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_678 + ((uint)bVar22 * -2 + (uint)bVar22 * -2 + 3) * 4 + 8) =
           *(uint *)((int)&CStack_504 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      if (fStack_30 < fStack_66c) {
        (player_control->action_state).run = 0;
        player_control->strafe_speed = 0.2;
      }
      if (fStack_66c < -fStack_30) {
        (player_control->action_state).run = 0;
        player_control->strafe_speed = -0.2;
      }
      if (fStack_30 < fStack_664) {
        (player_control->action_state).run = 0;
        (player_control->action_state).walk = 1;
      }
      if (fStack_664 < -fStack_30) {
        (player_control->action_state).run = 0;
        (player_control->action_state).backup = 1;
      }
      pCVar11 = g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14];
      fStack_654 = g_FLOAT_01d22c30 - (pCVar11->base).base.location.position.x;
      fStack_650 = g_FLOAT_01d22c34 - (pCVar11->base).base.location.position.y;
      fStack_64c = g_FLOAT_01d22c38 - (pCVar11->base).base.location.position.z;
      auStack_6e0._8_4_ = fStack_654;
      afStack_6d4[(uint)bVar22 * -2] =
           *(float *)((int)&CStack_678 + ((uint)bVar22 * -2 + 8) * 4 + 8);
      afStack_6d4[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 1] =
           *(float *)((int)&CStack_678 + ((uint)bVar22 * -2 + (uint)bVar22 * -2 + 9) * 4 + 8);
      core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_00576250
                ((CVector3f *)(auStack_6e0 + 8),&CStack_6b4);
      fStack_300 = CStack_6b4.x;
      *(uint *)((int)&CStack_30c + ((uint)bVar22 * -2 + 3) * 4 + 4) =
           *(uint *)((int)&CStack_6b4 + (uint)bVar22 * -8 + 4);
      *(uint *)((int)&CStack_30c + ((uint)bVar22 * -2 + (uint)bVar22 * -2 + 4) * 4 + 4) =
           *(uint *)((int)&CStack_6b4 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      fStack_7fc = core_actor_cpp_normalizeAngleToPi_FUN_0040cfa0
                             (fStack_2fc -
                              (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.orient.vec.y);
      fVar7 = fStack_7fc * 0.3183099f * (float)4;
      fStack_7f0 = -fStack_808;
      player_control->turn_speed = fVar7;
      if (fVar7 < fStack_7f0) {
        player_control->turn_speed = ABS(fStack_7fc) * fStack_7f0 * (float)2;
      }
      if (fStack_808 < player_control->turn_speed) {
        player_control->turn_speed = ABS(fStack_7fc) * fStack_808 * (float)2;
      }
      if (ABS(player_control->turn_speed) < (float)0.080000000000000002) {
        (player_control->action_state).walk = 0;
        player_control->turn_speed = 0.0;
        g_INT_01d1e334 = 0;
        g_FLOAT_01d22c30 = 1e+30;
      }
    }
    if (((g_INT_01d1e320 != 0) && ((float)9.9999999999999991e+28 < g_FLOAT_01d22c30)) &&
       ((g_INT_01d1e320 = 0, pCStack_64 == (CDemonActor *)0x0 && (fStack_7f4 <= 0.0)))) {
      (player_control->action_state).fire = 1;
    }
  }
  pCVar11 = g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14];
  fStack_57c = g_FLOAT_01d1e338 - (pCVar11->base).base.location.position.x;
  fStack_578 = g_FLOAT_01d1e33c - (pCVar11->base).base.location.position.y;
  fStack_574 = g_FLOAT_01d1e340 - (pCVar11->base).base.location.position.z;
  fStack_fc = fStack_57c;
  afStack_110[(uint)bVar22 * -2 + 6] = afStack_590[(uint)bVar22 * -2 + 6];
  afStack_110[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 7] =
       afStack_590[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 7];
  player_control =
       (SPlayerInput *)SQRT(fStack_f4 * fStack_f4 + fStack_fc * fStack_fc + fStack_f8 * fStack_f8);
  pSVar26 = player_control;
  if (0.0 < this_ptr->delta_time_float) {
    pSVar26 = (SPlayerInput *)((float)player_control / this_ptr->delta_time_float);
  }
  if (0.4f <= (float)pSVar26) {
    g_FLOAT_01d1e344 = 0.0;
  }
  else {
    g_FLOAT_01d1e344 = this_ptr->delta_time_float + g_FLOAT_01d1e344;
    if (((0x3effffff < (int)g_FLOAT_01d1e344) && (g_INT_01d1e334 = 0, g_INT_01d1e320 != 0)) &&
       (g_INT_01d1e320 = 0, pCStack_64 == (CDemonActor *)0x0)) {
      (player_control->action_state).fire = 1;
    }
  }
  if ((g_INT_01d1e334 != 0) || (g_CDemonActor_PTR_01d1e350 == (CDemonActor *)0x0))
  goto LAB_004c1e34;
  pCVar17 = core_actor_cpp_castToClassHash_FUN_0040c840
                      (g_CDemonActor_PTR_01d1e350,g_CTriggerClassInfo.name_hash);
  iVar6 = g_INT_01d5ba14;
  if (pCVar17 == (CDemonActor *)0x0) {
    pCVar17 = core_actor_cpp_castToClassHash_FUN_0040c840
                        (g_CDemonActor_PTR_01d1e350,g_CDoorClassInfo.name_hash);
    if ((pCVar17 == (CDemonActor *)0x0) ||
       (pCVar17 = core_actor_cpp_castToClassHash_FUN_0040c840
                            (g_CDemonActor_PTR_01d1e350,g_CDoorClassInfo.name_hash),
       pCVar17[7].lifecycle_state != ACTOR_NOT_CREATED)) {
      pCVar17 = core_actor_cpp_castToClassHash_FUN_0040c840
                          (g_CDemonActor_PTR_01d1e350,g_CDoorClassInfo.name_hash);
      iVar6 = g_INT_01d5ba14;
      if (pCVar17 == (CDemonActor *)0x0) {
        g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->hero_action = g_INT_01d1e354;
        g_CHero_PTR_ARRAY_01d5ba04[iVar6]->hero_action_actor = g_CDemonActor_PTR_01d1e350;
        g_CHero_PTR_ARRAY_01d5ba04[iVar6]->hero_action_target = g_CDemonActor_PTR_01d1e350;
        g_CHero_PTR_ARRAY_01d5ba04[iVar6]->hero_action_range = 0.0;
        pCVar11 = g_CHero_PTR_ARRAY_01d5ba04[iVar6];
        goto LAB_004c46c3;
      }
      this_ptr_04 = (CDoor *)core_actor_cpp_castToClassHash_FUN_0040c840
                                       (g_CDemonActor_PTR_01d1e350,g_CDoorClassInfo.name_hash);
      iVar18 = core_door_cpp_CDoor_getMoveType_FUN_00465380
                         (this_ptr_04,(CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14],1);
      iVar6 = g_INT_01d5ba14;
      if (iVar18 != 0) {
        g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->hero_action = g_INT_01d1e354;
        pCVar17 = g_CDemonActor_PTR_01d1e350;
        g_CHero_PTR_ARRAY_01d5ba04[iVar6]->hero_action_actor = g_CDemonActor_PTR_01d1e350;
        g_CHero_PTR_ARRAY_01d5ba04[iVar6]->hero_action_target = pCVar17;
        g_CHero_PTR_ARRAY_01d5ba04[iVar6]->hero_action_range = 0.0;
        g_CHero_PTR_ARRAY_01d5ba04[iVar6]->hero_action_started = 1;
        iVar6 = core_door_cpp_CDoor_getMoveType_FUN_00465380
                          (this_ptr_04,(CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[iVar6],1);
        g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->hero_action_data = iVar6;
      }
    }
    else {
      core_hero_cpp_CHero_tryInteract_FUN_004d2cf0(g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]);
    }
  }
  else {
    g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->hero_action = g_INT_01d1e354;
    g_CHero_PTR_ARRAY_01d5ba04[iVar6]->hero_action_actor = g_CDemonActor_PTR_01d1e350;
    pCVar17 = core_actor_cpp_castToClassHash_FUN_0040c840
                        (g_CDemonActor_PTR_01d1e350,g_CTriggerClassInfo.name_hash);
    iVar6 = g_INT_01d5ba14;
    g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->hero_action_target =
         (CDemonActor *)pCVar17[2].orient_matrix.m[1].y;
    g_CHero_PTR_ARRAY_01d5ba04[iVar6]->hero_action_range = 0.0;
    pCVar11 = g_CHero_PTR_ARRAY_01d5ba04[iVar6];
LAB_004c46c3:
    pCVar11->hero_action_started = 1;
  }
  g_CDemonActor_PTR_01d1e350 = (CDemonActor *)0x0;
  g_INT_01d1e354 = 0;
  (player_control->action_state).action = 1;
LAB_004c1e34:
  if (g_CDemonActor_PTR_01d1e34c != (CDemonActor *)0x0) {
    pCVar11 = g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14];
    fStack_2f4 = (g_CDemonActor_PTR_01d1e34c->location).position.x -
                 (pCVar11->base).base.location.position.x;
    fStack_2f0 = (g_CDemonActor_PTR_01d1e34c->location).position.y -
                 (pCVar11->base).base.location.position.y;
    fStack_2ec = (g_CDemonActor_PTR_01d1e34c->location).position.z -
                 (pCVar11->base).base.location.position.z;
    CStack_390.x = fStack_2f4;
    *(uint *)((int)&CStack_390 + (uint)bVar22 * -8 + 4) =
         *(uint *)((int)&CStack_30c + ((uint)bVar22 * -2 + 6) * 4 + 4);
    *(uint *)((int)&CStack_390 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8) =
         *(uint *)((int)&CStack_30c + ((uint)bVar22 * -2 + (uint)bVar22 * -2 + 7) * 4 + 4);
    core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_00576250(&CStack_390,&CStack_2e8);
    fStack_6c0 = CStack_2e8.x;
    afStack_6d4[(uint)bVar22 * -2 + 6] = *(float *)((int)&CStack_2e8 + (uint)bVar22 * -8 + 4);
    afStack_6d4[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 7] =
         *(float *)((int)&CStack_2e8 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
    fStack_7f8 = core_actor_cpp_normalizeAngleToPi_FUN_0040cfa0
                           (fStack_6bc -
                            (g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14]->base).base.orient.vec.y);
    if ((float)2.8274333881499998 < ABS(fStack_7f8)) {
      g_FLOAT_01d1e344 = -1.0;
      (player_control->action_state).quick_turn = 1;
    }
    fVar7 = fStack_7f8 * 0.3183099f * (float)4;
    fStack_814 = -fStack_808;
    player_control->turn_speed = fVar7;
    if (fVar7 < fStack_814) {
      player_control->turn_speed = ABS(fStack_7f8) * fStack_814 * (float)2;
    }
    if (fStack_808 < player_control->turn_speed) {
      player_control->turn_speed = ABS(fStack_7f8) * fStack_808 * (float)2;
    }
    if (ABS(player_control->turn_speed) < (float)0.080000000000000002) {
      player_control->turn_speed = 0.0;
    }
    if (g_INT_01d1e334 != 0) {
      core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                ((CDemonActor *)g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14],&g_CVector3f_01d1e328,
                 &CStack_1a4);
      fStack_3fc = CStack_1a4.x;
      afStack_428[(uint)bVar22 * -2 + 0xc] = *(float *)((int)&CStack_1a4 + (uint)bVar22 * -8 + 4);
      afStack_428[(uint)bVar22 * -2 + (uint)bVar22 * -2 + 0xd] =
           *(float *)((int)&CStack_1a4 + (uint)bVar22 * -8 + (uint)bVar22 * -8 + 8);
      if (fStack_810 < fStack_3fc) {
        (player_control->action_state).run = 1;
        player_control->strafe_speed = 1.0;
      }
      if (fStack_3fc < -fStack_810) {
        (player_control->action_state).run = 1;
        player_control->strafe_speed = -1.0;
      }
      if (fStack_810 < fStack_3f4) {
        (player_control->action_state).run = 1;
        (player_control->action_state).walk = 1;
      }
      if (fStack_3f4 < -fStack_810) {
        (player_control->action_state).run = 1;
        (player_control->action_state).backup = 1;
      }
    }
    EVar12 = (*(((g_CDemonActor_PTR_01d1e34c->vtable)._uc)->_uc).getDeathState)
                       ((CCharacter *)g_CDemonActor_PTR_01d1e34c);
    if (EVar12 != DEATH_STATE_ALIVE) {
      g_CDemonActor_PTR_01d1e34c = (CDemonActor *)0x0;
    }
  }
  g_INT_01d1e324 = g_MouseButtonFlags.dword;
  pCVar11 = g_CHero_PTR_ARRAY_01d5ba04[g_INT_01d5ba14];
  pCVar16 = &(pCVar11->base).base.location;
  if (pCVar16 != (CLocation *)&g_FLOAT_01d1e338) {
    g_FLOAT_01d1e338 = (pCVar16->position).x;
    g_FLOAT_01d1e340 = (pCVar11->base).base.location.position.z;
    g_FLOAT_01d1e33c = (pCVar11->base).base.location.position.y;
  }
  core_setcolid_cpp_CDemonSet_init_FUN_0053ebe0(g_CDemonSetPtr);
  return;
}
