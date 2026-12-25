// Name: core_inv.cpp_CInventory_renderAllItems_FUN_004dd9b0
// Address: 004dd9b0
// Address Range: [[004dd9b0, 004dee69]]
// Convention: __cdecl
// Signature: void __cdecl core_inv_cpp_CInventory_renderAllItems_FUN_004dd9b0(CInventory *this_ptr)

#include "nocturne.h"

void __cdecl core_inv_cpp_CInventory_renderAllItems_FUN_004dd9b0(CInventory *this_ptr)

{
  char cVar1;
  float fVar2;
  CDemonActor *pCVar3;
  int iVar4;
  char *pcVar5;
  CBitFont *pCVar6;
  char *pcVar7;
  int iVar8;
  CAlphaBitmap *this_ptr_00;
  char *pcVar9;
  byte bVar10;
  double dVar11;
  float afStackY_117c [529];
  int iVar12;
  int iVar13;
  CMatrix3x3f *this_ptr_01;
  uint uVar16;
  longlong lVar14;
  ulonglong uVar15;
  CVector3f *euler_angles;
  float fStack_90c;
  float local_908;
  char local_904 [256];
  char acStack_804 [252];
  char acStack_708 [260];
  char acStack_604 [256];
  char acStack_504 [256];
  char acStack_404 [256];
  char acStack_304 [256];
  byte auStack_204 [112];
  float fStack_194;
  float local_190;
  char local_18c [4];
  char local_188 [4];
  float local_184 [2];
  CVector3f local_17c;
  float fStack_170;
  float local_16c;
  char local_168 [4];
  float local_164;
  float local_160;
  char local_15c [4];
  CVector3f local_158;
  CVector3f CStack_14c;
  CVector3i local_140;
  CVector3f CStack_134;
  CVector3i local_128;
  CVector3f CStack_11c;
  float fStack_110;
  float local_10c;
  char local_108 [4];
  CVector3i local_104;
  CVector3i CStack_f8;
  CVector3i CStack_ec;
  CVector3f CStack_e0;
  CVector3f local_d4;
  CVector3f CStack_c8;
  float local_bc;
  float local_b8;
  char local_b4 [4];
  CVector3f local_b0;
  int iStack_a4;
  int local_a0;
  int local_98;
  int local_94;
  int local_90;
  int local_8c;
  int local_88;
  int local_84;
  int local_80;
  int local_7c;
  float local_78;
  float local_74;
  float local_70;
  int local_6c;
  int local_68;
  float local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  CBitFont *local_48;
  CBitFont *local_44;
  int local_40;
  int local_3c;
  CBitFont *local_38;
  CBitFont *local_34;
  CBitFont *local_30;
  char *local_2c;
  int local_28;
  int local_24;
  float local_20;
  int local_1c;
  
  bVar10 = 0;
  if (g_CGamePtr->letterbox_mode != 0) {
    return;
  }
  if ((CHero *)this_ptr->owner != g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]) {
    return;
  }
  if (g_INT_006141bc != g_InventoryScreenHeight) {
    core_inv_cpp_loadAssets_FUN_004da990();
  }
  local_94 = g_INT_01c37788;
  local_30 = g_SmallEditorFont;
  g_INT_01c37788 = 0;
  if ((g_INT_006141bc < 0x180) && (this_ptr->render_mode_flag == 0)) {
    local_30 = g_MicroFont;
  }
  if ((this_ptr->selected_weapons[this_ptr->current_group] == (CWeapon *)0x0) ||
     (this_ptr->weapon_highlight_timer <= 0.0)) goto LAB_004ddd00;
  local_68 = g_InventoryWidth;
  local_5c = 0x10;
  local_88 = 0x70;
  local_78 = (float)g_InventoryHeight;
  iVar8 = 0x24;
  if ((g_INT_006141bc < 0x180) && (this_ptr->render_mode_flag == 0)) {
    local_68 = g_InventoryWidth / 2;
    local_78 = (float)(g_InventoryHeight / 2);
    iVar8 = 0x12;
    local_88 = 0x28;
    local_5c = 8;
  }
  local_8c = 0xffff;
  if (this_ptr->weapon_highlight_timer < 1.0) {
    dVar11 = round
                       ((double)(this_ptr->weapon_highlight_timer * 65535.0f));
    local_90 = (int)ROUND(dVar11);
  }
  pCVar3 = core_actor_cpp_castToClassHash_FUN_0040c8f0
                     (&this_ptr->selected_weapons[this_ptr->current_group]->base,
                      g_CLightGunClassInfo.name_hash);
  if (pCVar3 == (CDemonActor *)0x0) {
    iVar12 = core_inv_cpp_CInventory_isWeaponInCategory_FUN_004dd0a0
                       (this_ptr,&this_ptr->selected_weapons[this_ptr->current_group]->base,3);
    if ((iVar12 == 0) &&
       (iVar12 = core_inv_cpp_CInventory_isWeaponInCategory_FUN_004dd0a0
                           (this_ptr,&this_ptr->selected_weapons[this_ptr->current_group]->base,6),
       iVar12 == 0)) {
      local_94 = g_INT_006141bc - iVar8;
      iVar8 = g_INT_006141b8 - iVar8;
      this_ptr_00 = (CAlphaBitmap *)0x0;
      iVar12 = core_actor_cpp_isOfClass_FUN_0040c840
                         (&this_ptr->selected_weapons[this_ptr->current_group]->base,
                          "CTommyGun");
      if (iVar12 != 0) {
        this_ptr_00 = &CAlphaBitmap_01d02e44;
      }
      iVar12 = core_actor_cpp_isOfClass_FUN_0040c840
                         (&this_ptr->selected_weapons[this_ptr->current_group]->base,
                          "CShotgun");
      if (iVar12 != 0) {
        this_ptr_00 = &CAlphaBitmap_01d02e94;
      }
      iVar12 = core_actor_cpp_isOfClass_FUN_0040c840
                         (&this_ptr->selected_weapons[this_ptr->current_group]->base,
                          "CElephantGun");
      if (iVar12 != 0) {
        this_ptr_00 = &CAlphaBitmap_01d02e94;
      }
      iVar12 = core_actor_cpp_isOfClass_FUN_0040c840
                         (&this_ptr->selected_weapons[this_ptr->current_group]->base,"CGun"
                         );
      if (iVar12 != 0) {
        if (this_ptr->selected_weapons[this_ptr->current_group]->ammo_type == AMMO_TYPE_GENERIC) {
          this_ptr_00 = &CAlphaBitmap_01d02e58;
        }
        if (this_ptr->selected_weapons[this_ptr->current_group]->ammo_type == AMMO_TYPE_SILVER) {
          this_ptr_00 = &CAlphaBitmap_01d02e6c;
        }
        if (this_ptr->selected_weapons[this_ptr->current_group]->ammo_type == AMMO_TYPE_LITHIUM) {
          this_ptr_00 = &CAlphaBitmap_01d02e80;
        }
        if (this_ptr->selected_weapons[this_ptr->current_group]->ammo_type == AMMO_TYPE_MERCURY) {
          this_ptr_00 = &CAlphaBitmap_01d02ea8;
        }
        if (this_ptr->selected_weapons[this_ptr->current_group]->ammo_type == AMMO_TYPE_HOLY) {
          this_ptr_00 = &CAlphaBitmap_01d02ebc;
        }
      }
      if (this_ptr_00 != (CAlphaBitmap *)0x0) {
        engine_alphabit_cpp_CAlphaBitmap_display_FUN_0040d900(this_ptr_00,iVar8,local_94,local_90);
      }
      if ((this_ptr->ammo_detail_timer <= 0.0) || (this_ptr->render_mode_flag != 0)) {
        pcVar7 = "%d";
      }
      else {
        pcVar7 = "Bullets %d";
      }
      _sprintf(acStack_304,pcVar7);
      iVar12 = engine_font_cpp_CBitFont_getCharHeight_FUN_004ab560(local_34,0x58);
      iVar8 = engine_font_cpp_CBitFont_getTextWidth_FUN_004aaf00(local_34,acStack_304);
      lVar14 = 0xf8;
      iVar12 = (g_INT_006141bc - local_60) - iVar12;
      iVar8 = (g_INT_006141b8 - local_60) - iVar8;
      pcVar7 = acStack_304;
      pCVar6 = local_34;
      goto LAB_004ddb97;
    }
  }
  else {
    uVar16 = 0x4ddb13;
    dVar11 = round
                       ((double)(pCVar3[2].particle_systems[0].fade_start * (float)100
                                ));
    local_24 = (int)ROUND(dVar11);
    _sprintf(acStack_708,"%d%%",local_24);
    iVar8 = engine_font_cpp_CBitFont_getCharHeight_FUN_004ab560(local_38,0x58);
    iVar4 = engine_font_cpp_CBitFont_getTextWidth_FUN_004aaf00(local_38,acStack_708);
    lVar14 = (ulonglong)uVar16 << 0x20;
    iVar12 = 0xf8;
    iVar8 = (g_INT_006141bc - (int)local_64) - iVar8;
    pcVar7 = (char *)((g_INT_006141b8 - (int)local_64) - iVar4);
    pCVar6 = (CBitFont *)acStack_708;
LAB_004ddb97:
    engine_font_cpp_CBitFont_drawText_FUN_004a8df0
              (pCVar6,pcVar7,iVar8,iVar12,(int)lVar14,(int)((ulonglong)lVar14 >> 0x20));
  }
  if (this_ptr->render_mode_flag == 0) goto LAB_004ddd00;
  iVar8 = core_inv_cpp_CInventory_isWeaponInCategory_FUN_004dd0a0
                    (this_ptr,&this_ptr->selected_weapons[this_ptr->current_group]->base,3);
  if (iVar8 == 0) {
    iVar8 = core_inv_cpp_CInventory_isWeaponInCategory_FUN_004dd0a0
                      (this_ptr,&this_ptr->selected_weapons[this_ptr->current_group]->base,0);
    if ((iVar8 == 0) &&
       (iVar8 = core_inv_cpp_CInventory_isWeaponInCategory_FUN_004dd0a0
                          (this_ptr,&this_ptr->selected_weapons[this_ptr->current_group]->base,1),
       iVar8 == 0)) {
      pcVar7 = core_inv_cpp_getItemDescription_FUN_004d9f80
                         (&this_ptr->selected_weapons[this_ptr->current_group]->base);
      pcVar5 = core_inv_cpp_getItemDisplayName_FUN_004d9f10
                         (&this_ptr->selected_weapons[this_ptr->current_group]->base);
      uVar15 = CONCAT44(pcVar7,pcVar5);
      pcVar7 = "%s\n\n%s";
      goto LAB_004ddc00;
    }
    pcVar7 = core_inv_cpp_getItemDisplayName_FUN_004d9f10(&this_ptr->ammo_ptr->base);
    pcVar5 = core_inv_cpp_getItemDescription_FUN_004d9f80
                       (&this_ptr->selected_weapons[this_ptr->current_group]->base);
    uVar15 = CONCAT44(pcVar7,pcVar5);
    pcVar7 = core_inv_cpp_getItemDisplayName_FUN_004d9f10
                       (&this_ptr->selected_weapons[this_ptr->current_group]->base);
    _sprintf(local_904,"%s\n\n%s %s",pcVar7,uVar15);
    pcVar5 = support_newmsg_cpp_getLocalizedString_FUN_0050fe80(" are loaded.");
    iVar8 = -1;
    pcVar7 = local_904;
    do {
      pcVar9 = pcVar7;
      if (iVar8 == 0) break;
      iVar8 = iVar8 + -1;
      pcVar9 = pcVar7 + (uint)bVar10 * -2 + 1;
      cVar1 = *pcVar7;
      pcVar7 = pcVar9;
    } while (cVar1 != '\0');
    pcVar9 = pcVar9 + -1;
    do {
      cVar1 = *pcVar5;
      *pcVar9 = cVar1;
      if (cVar1 == '\0') break;
      cVar1 = pcVar5[1];
      pcVar5 = pcVar5 + 2;
      pcVar9[1] = cVar1;
      pcVar9 = pcVar9 + 2;
    } while (cVar1 != '\0');
  }
  else {
    pcVar7 = core_inv_cpp_getItemDescription_FUN_004d9f80
                       (&this_ptr->selected_weapons[this_ptr->current_group]->base);
    pcVar5 = core_inv_cpp_getItemDisplayName_FUN_004d9f10
                       (&this_ptr->selected_weapons[this_ptr->current_group]->base);
    uVar15 = CONCAT44(pcVar7,pcVar5);
    pcVar7 = "%s\n\n%s";
LAB_004ddc00:
    _sprintf(local_904,pcVar7,uVar15);
  }
  local_44 = local_34;
  iVar8 = engine_font_cpp_CBitFont_wrapTextToLines_FUN_004ab2b0
                    (local_34,local_904,&g_CHAR_01cee3b0,10,0x100,local_6c - local_8c);
  local_50 = iVar8;
  local_5c = engine_font_cpp_CBitFont_getCharHeight_FUN_004ab560(local_34,0x58);
  iVar12 = (g_INT_006141bc - local_7c) + local_60;
  local_54 = local_60 + (g_INT_006141b8 - local_6c);
  local_24 = 0;
  if (0 < iVar8) {
    pcVar7 = &g_CHAR_01cee3b0;
    do {
      engine_font_cpp_CBitFont_drawText_FUN_004a8df0(local_44,pcVar7,local_54,iVar12,0xf8,0);
      pcVar7 = pcVar7 + 0x100;
      local_24 = local_24 + 1;
      iVar12 = iVar12 + local_5c;
    } while (local_24 < local_50);
  }
LAB_004ddd00:
  if ((this_ptr->selected_items[this_ptr->current_group] != (CDemonActor *)0x0) &&
     (0.0 < this_ptr->item_highlight_timer)) {
    iVar12 = 0x10;
    local_88 = 0x70;
    local_68 = g_InventoryWidth;
    iVar8 = g_InventoryHeight;
    if ((g_INT_006141bc < 0x180) && (this_ptr->render_mode_flag == 0)) {
      local_68 = g_InventoryWidth / 2;
      iVar8 = g_InventoryHeight / 2;
      iVar12 = 8;
      local_88 = 0x28;
    }
    pCVar3 = core_actor_cpp_castToClassHash_FUN_0040c8f0
                       (this_ptr->selected_items[this_ptr->current_group],
                        g_CHealthItemClassInfo.name_hash);
    if (pCVar3 != (CDemonActor *)0x0) {
      _sprintf(acStack_404,"%d x%3.0f%%",pCVar3[1].particle_systems[0].fade_end,
                 (double)pCVar3[1].particle_systems[0].fade_duration);
      local_20 = (float)engine_font_cpp_CBitFont_getCharHeight_FUN_004ab560(local_34,0x58);
      iVar4 = engine_font_cpp_CBitFont_getTextWidth_FUN_004aaf00(local_34,acStack_404);
      engine_font_cpp_CBitFont_drawText_FUN_004a8df0
                (local_34,acStack_404,(g_INT_006141b8 - iVar12) - iVar4,
                 (g_INT_006141bc - iVar12) - (int)local_20,0xf8,0);
    }
    pCVar3 = core_actor_cpp_castToClassHash_FUN_0040c8f0
                       (this_ptr->selected_items[this_ptr->current_group],g_CAmmoClassInfo.name_hash
                       );
    if (pCVar3 != (CDemonActor *)0x0) {
      _sprintf(acStack_504,"%d x 6");
      local_20 = (float)engine_font_cpp_CBitFont_getCharHeight_FUN_004ab560(local_34,0x58);
      iVar4 = engine_font_cpp_CBitFont_getTextWidth_FUN_004aaf00(local_34,acStack_504);
      engine_font_cpp_CBitFont_drawText_FUN_004a8df0
                (local_34,acStack_504,(g_INT_006141b8 - iVar12) - iVar4,
                 (g_INT_006141bc - iVar12) - (int)local_20,0xf8,0);
    }
    pCVar3 = core_actor_cpp_castToClassHash_FUN_0040c8f0
                       (this_ptr->selected_items[this_ptr->current_group],
                        g_CFilmReelClassInfo.name_hash);
    if (pCVar3 != (CDemonActor *)0x0) {
      core_inv_cpp_getItemDisplayName_FUN_004d9f10(pCVar3);
      _sprintf(acStack_604,"%s");
      local_20 = (float)engine_font_cpp_CBitFont_getCharHeight_FUN_004ab560(local_34,0x58);
      iVar4 = engine_font_cpp_CBitFont_getTextWidth_FUN_004aaf00(local_34,acStack_604);
      engine_font_cpp_CBitFont_drawText_FUN_004a8df0
                (local_34,acStack_604,(g_INT_006141b8 - iVar12) - iVar4,
                 (g_INT_006141bc - iVar12) - (int)local_20,0xf8,0);
    }
    if (this_ptr->render_mode_flag != 0) {
      core_inv_cpp_getItemDescription_FUN_004d9f80
                (this_ptr->selected_items[this_ptr->current_group]);
      pcVar7 = core_inv_cpp_getItemDisplayName_FUN_004d9f10
                         (this_ptr->selected_items[this_ptr->current_group]);
      _sprintf(acStack_804,"%s\n\n%s",pcVar7);
      local_48 = local_34;
      local_4c = engine_font_cpp_CBitFont_wrapTextToLines_FUN_004ab2b0
                           (local_34,acStack_804,&g_CHAR_01ceedb0,10,0x100,local_68 - local_88);
      local_20 = (float)local_4c;
      local_58 = engine_font_cpp_CBitFont_getCharHeight_FUN_004ab560(local_34,0x58);
      iVar8 = (g_INT_006141bc - iVar8) + iVar12;
      local_3c = (g_INT_006141b8 - local_68) + iVar12;
      local_28 = 0;
      if (0 < (int)local_20) {
        pcVar7 = &g_CHAR_01ceedb0;
        do {
          engine_font_cpp_CBitFont_drawText_FUN_004a8df0(local_48,pcVar7,local_3c,iVar8,0xf8,0);
          pcVar7 = pcVar7 + 0x100;
          local_28 = local_28 + 1;
          iVar8 = iVar8 + local_58;
        } while (local_28 < local_4c);
      }
    }
  }
  if ((g_CGamePtr->flashlight_active != 0) || (g_CGamePtr->goggles_active != 0)) {
    iStack_a4 = g_INT_006141bc + -0x21;
    local_20 = (float)(g_INT_006141bc + -6);
    iVar13 = 0x10;
    iVar4 = 0x4de122;
    iVar12 = (int)local_20;
    dVar11 = round
                       ((double)((float)(int)local_20 +
                                (float)(iStack_a4 - (int)local_20) * this_ptr->battery_charge *
                                (float)0.01));
    iVar8 = g_INT_006141bc;
    local_b0.z = (float)(int)ROUND(dVar11);
    engine_2d_c_fillRectColor_FUN_004031c0(6,(int)local_b0.z,iVar4,iVar13,iVar12);
    engine_alphabit_cpp_CAlphaBitmap_display_FUN_0040d900
              (&g_BatteryIconBitmap,4,iVar8 + -0x24,0xffff);
  }
  if ((0.0 < this_ptr->item_highlight_timer) || (0.0 < this_ptr->inventory_display_timer)) {
    fStack_90c = this_ptr->inventory_display_timer;
    if (fStack_90c < this_ptr->item_highlight_timer) {
      fStack_90c = this_ptr->item_highlight_timer;
    }
    local_84 = 0xffff;
    if (fStack_90c < 1.0) {
      dVar11 = round((double)(fStack_90c * 65535.0f));
      local_88 = (int)ROUND(dVar11);
    }
    local_908 = (g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]->base).hit_points *
                (float)0.01;
    if (local_908 < 0.0) {
      local_908 = 0.0;
    }
    if (1.0 < local_908) {
      local_908 = 1.0;
    }
    iVar8 = 0x3f;
    iVar12 = 0x1b;
    if (g_INT_006141bc < 0x180) {
      iVar8 = 0x1f;
      iVar12 = 0xd;
    }
    local_a0 = (g_INT_006141b8 + -4) - iVar12;
    iVar4 = local_84 / 2;
    iVar13 = 0x4de25e;
    local_20 = (float)iVar8;
    dVar11 = round((double)((float)iVar8 - (float)iVar8 * local_908));
    local_a0 = (int)ROUND(dVar11);
    engine_alphabit_cpp_CAlphaBitmap_render_FUN_0040dab0
              (&CAlphaBitmap_01d02e1c,iStack_a4,local_a0 + 4,0,local_a0,iVar12 + -1,iVar8,iVar13);
    engine_alphabit_cpp_CAlphaBitmap_display_FUN_0040d900(&CAlphaBitmap_01d02e30,iStack_a4,4,iVar4);
  }
  dVar11 = (double)this_ptr->message_display_timer;
  if (0.0 < dVar11) {
    local_80 = 0xffff;
    if (dVar11 < 1.0) {
      dVar11 = round(dVar11 * 65535);
      local_84 = (int)ROUND(dVar11);
    }
    engine_3d_c_setRenderAlpha_FUN_00406da0(local_80);
    local_30 = g_SmallEditorFont;
    iVar8 = g_InventoryHeight;
    if (g_INT_006141bc < 0x180) {
      iVar8 = g_InventoryHeight / 2;
      local_30 = g_MicroFont;
    }
    pCVar6 = (CBitFont *)
             engine_font_cpp_CBitFont_wrapTextToLines_FUN_004ab2b0
                       (local_30,this_ptr->message_text,&g_CHAR_01cef7b0,10,0x100,
                        (g_INT_006141b8 - iVar8) + -4);
    local_38 = pCVar6;
    local_40 = engine_font_cpp_CBitFont_getCharHeight_FUN_004ab560(local_30,0x58);
    iVar8 = (g_INT_006141bc + -4) - local_40 * (int)pCVar6;
    if (((g_MicroFont != local_30) || (g_UseOSFonts == 0)) && (iVar12 = 0, 0 < (int)local_38)) {
      local_2c = &g_CHAR_01cef7b0;
      do {
        engine_font_cpp_CBitFont_drawText_FUN_004a8df0(local_30,local_2c,4,iVar8,0xf8,0);
        iVar12 = iVar12 + 1;
        local_2c = local_2c + 0x100;
        iVar8 = iVar8 + local_40;
      } while (iVar12 < (int)local_38);
    }
  }
  iVar8 = CAlphaBitmap_01d02ed0.width;
  if (this_ptr->show_compass != 0) {
    iVar12 = g_INT_006141bc + -2;
    iVar4 = iVar12 - CAlphaBitmap_01d02ed0.height;
    engine_alphabit_cpp_CAlphaBitmap_display_FUN_0040d900(&CAlphaBitmap_01d02ed0,2,iVar4,0xffff);
    fVar2 = (float)0.5;
    local_1c = iVar12 + iVar4;
    g_INT_01c37788 = 0;
    local_188[0] = '\0';
    local_188[1] = '\0';
    local_188[2] = '\0';
    local_188[3] = '\0';
    local_184[0] = 0.0;
    local_70 = (float)iVar8 * fVar2;
    local_20 = (g_CHero_PTR_ARRAY_01cedee4[g_INT_01cedef4]->base).base.orient.vec.y -
               g_CDemonSetPtr->altitude_reference_y;
    local_74 = (float)(iVar8 + 4) * fVar2;
    local_184[1] = local_20;
    euler_angles = &local_b0;
    local_64 = (float)(iVar12 - iVar4) * fVar2;
    this_ptr_01 = (CMatrix3x3f *)(auStack_204 + 0x48);
    local_78 = (float)(iVar12 + iVar4) * fVar2;
    local_b0.x = 0.0;
    *(float *)((int)&local_b0 + (uint)bVar10 * -8 + 4) = local_184[(uint)bVar10 * -2];
    *(float *)((int)&local_b0 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8) =
         local_184[(uint)bVar10 * -2 + (uint)bVar10 * -2 + 1];
    core_dirmat_cpp_CMatrix3x3f_buildRotationMatrix_FUN_00449280(this_ptr_01,euler_angles);
    engine_matrix_c_invertTransformMatrix_FUN_004e8730();
    CStack_134.y = -local_64;
    CStack_134.z = 0.0;
    CStack_134.x = -local_70;
    local_20 = CStack_134.y;
    core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_00449530
              ((CMatrix3x3f *)(auStack_204 + 0x48),&CStack_134,&local_d4);
    local_164 = local_d4.x;
    (&local_160)[(uint)bVar10 * -2] = *(float *)((int)&local_d4 + (uint)bVar10 * -8 + 4);
    *(uint *)(local_15c + (uint)bVar10 * -8 + (uint)bVar10 * -8) =
         *(uint *)((int)&local_d4 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8);
    if (&fStack_110 != &local_164) {
      fStack_110 = local_164;
      local_10c = local_160;
      local_108[0] = local_15c[0];
      local_108[1] = local_15c[1];
      local_108[2] = local_15c[2];
      local_108[3] = local_15c[3];
    }
    core_inv_cpp_screenToWorldPoint_FUN_004d9ff0
              (local_74 + fStack_110,local_78 + local_10c,&CStack_ec);
    local_128.x = CStack_ec.x;
    *(uint *)((int)&local_128 + (uint)bVar10 * -8 + 4) =
         *(uint *)((int)&CStack_ec + (uint)bVar10 * -8 + 4);
    *(uint *)((int)&local_128 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8) =
         *(uint *)((int)&CStack_ec + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8);
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr->projected_vertex,&local_128);
    CStack_e0.y = -local_64;
    CStack_e0.x = local_70;
    CStack_e0.z = 0.0;
    local_20 = CStack_e0.y;
    core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_00449530
              ((CMatrix3x3f *)(auStack_204 + 0x48),&CStack_e0,&local_158);
    local_bc = local_158.x;
    (&local_b8)[(uint)bVar10 * -2] = *(float *)((int)&local_158 + (uint)bVar10 * -8 + 4);
    *(uint *)(local_b4 + (uint)bVar10 * -8 + (uint)bVar10 * -8) =
         *(uint *)((int)&local_158 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8);
    if (&fStack_110 != &local_bc) {
      fStack_110 = local_bc;
      local_10c = local_b8;
      local_108[0] = local_b4[0];
      local_108[1] = local_b4[1];
      local_108[2] = local_b4[2];
      local_108[3] = local_b4[3];
    }
    core_inv_cpp_screenToWorldPoint_FUN_004d9ff0
              (local_74 + fStack_110,local_78 + local_10c,&CStack_f8);
    local_128.x = CStack_f8.x;
    *(uint *)((int)&local_128 + (uint)bVar10 * -8 + 4) =
         *(uint *)((int)&CStack_f8 + (uint)bVar10 * -8 + 4);
    *(uint *)((int)&local_128 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8) =
         *(uint *)((int)&CStack_f8 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8);
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[1].projected_vertex,&local_128);
    CStack_14c.x = local_70;
    CStack_14c.y = local_64;
    CStack_14c.z = 0.0;
    core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_00449530
              ((CMatrix3x3f *)(auStack_204 + 0x48),&CStack_14c,&CStack_11c);
    fStack_194 = CStack_11c.x;
    (&local_190)[(uint)bVar10 * -2] = *(float *)((int)&CStack_11c + (uint)bVar10 * -8 + 4);
    *(uint *)(local_18c + (uint)bVar10 * -8 + (uint)bVar10 * -8) =
         *(uint *)((int)&CStack_11c + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8);
    if (&fStack_110 != &fStack_194) {
      fStack_110 = fStack_194;
      local_10c = local_190;
      local_108[0] = local_18c[0];
      local_108[1] = local_18c[1];
      local_108[2] = local_18c[2];
      local_108[3] = local_18c[3];
    }
    core_inv_cpp_screenToWorldPoint_FUN_004d9ff0
              (local_74 + fStack_110,local_78 + local_10c,&local_104);
    local_128.x = local_104.x;
    *(uint *)((int)&local_128 + (uint)bVar10 * -8 + 4) =
         *(uint *)((int)&local_104 + (uint)bVar10 * -8 + 4);
    *(uint *)((int)&local_128 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8) =
         *(uint *)((int)&local_104 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8);
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[2].projected_vertex,&local_128);
    CStack_c8.y = local_64;
    CStack_c8.x = -local_70;
    CStack_c8.z = 0.0;
    core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_00449530
              ((CMatrix3x3f *)(auStack_204 + 0x48),&CStack_c8,&local_17c);
    fStack_170 = local_17c.x;
    (&local_16c)[(uint)bVar10 * -2] = *(float *)((int)&local_17c + (uint)bVar10 * -8 + 4);
    *(uint *)(local_168 + (uint)bVar10 * -8 + (uint)bVar10 * -8) =
         *(uint *)((int)&local_17c + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8);
    if (&fStack_110 != &fStack_170) {
      fStack_110 = fStack_170;
      local_10c = local_16c;
      local_108[0] = local_168[0];
      local_108[1] = local_168[1];
      local_108[2] = local_168[2];
      local_108[3] = local_168[3];
    }
    core_inv_cpp_screenToWorldPoint_FUN_004d9ff0
              (local_74 + fStack_110,local_78 + local_10c,&local_140);
    local_128.x = local_140.x;
    *(uint *)((int)&local_128 + (uint)bVar10 * -8 + 4) =
         *(uint *)((int)&local_140 + (uint)bVar10 * -8 + 4);
    *(uint *)((int)&local_128 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8) =
         *(uint *)((int)&local_140 + (uint)bVar10 * -8 + (uint)bVar10 * -8 + 8);
    engine_special_cpp_transformAndProjectPoint_FUN_0055d723
              (&g_CDemonRenderer_PTR_0060b280->vertex_buffer_ptr[3].projected_vertex,&local_128);
    auStack_204._4_4_ = 4;
    auStack_204._24_4_ = 0;
    auStack_204._28_4_ = 0;
    auStack_204._32_4_ = 0;
    auStack_204._36_4_ = 1;
    auStack_204._40_4_ = 0x1000000;
    auStack_204._44_4_ = 0;
    auStack_204._52_4_ = 0x1000000;
    auStack_204._56_4_ = 0x1000000;
    auStack_204._48_4_ = 2;
    auStack_204._68_4_ = 0x1000000;
    auStack_204._60_4_ = 3;
    auStack_204._64_4_ = 0;
    engine_drender_cpp_CDemonRenderer_setRenderingState_FUN_0046b880
              (g_CDemonRenderer_PTR_0060b280,0);
    engine_drender_cpp_CDemonRenderer_setPlaneCullingEnabled_FUN_0046b870
              (g_CDemonRenderer_PTR_0060b280,0);
    engine_drender_cpp_CDemonRenderer_setRenderAlpha_FUN_0046b8e0
              (g_CDemonRenderer_PTR_0060b280,0xffff);
    engine_drender_cpp_CDemonRenderer_captureTexture_FUN_0046ca00
              (g_CDemonRenderer_PTR_0060b280,&g_SMRGLTextureBasic_01d02ee4);
    engine_drender_cpp_CDemonRenderer_renderTexturedPoly_FUN_00469d00
              (g_CDemonRenderer_PTR_0060b280,(SMRGLPrimitivePoly *)auStack_204,0x23);
    engine_drender_cpp_CDemonRenderer_setPlaneCullingEnabled_FUN_0046b870
              (g_CDemonRenderer_PTR_0060b280,1);
  }
  g_INT_01c37788 = local_98;
  return;
}
