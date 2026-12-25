// Name: core_boxactor.cpp_CLightActor_setupLightModel_FUN_004208d0
// Address: 004208d0
// Address Range: [[004208d0, 00420d0a]]
// Convention: __cdecl
// Signature: void __cdecl core_boxactor_cpp_CLightActor_setupLightModel_FUN_004208d0(CLightActor *this_ptr)

#include "nocturne.h"

void __cdecl core_boxactor_cpp_CLightActor_setupLightModel_FUN_004208d0(CLightActor *this_ptr)

{
  CKeyFramedModelInstance *this_ptr_00;
  ELightActorType EVar1;
  float fVar2;
  int iVar3;
  CBoundingBox3D *pCVar4;
  float *pfVar5;
  CDemonFilter *this_ptr_01;
  byte bVar6;
  float afStackY_10c0 [979];
  char acStack_160 [40];
  CBoundingBox3D CStack_138;
  float fStack_120;
  float fStack_11c;
  float fStack_118;
  float fStack_114;
  float fStack_110;
  float fStack_10c;
  CBoundingBox3D CStack_108;
  float fStack_f0;
  float fStack_ec;
  float fStack_e8;
  float fStack_e4;
  float fStack_e0;
  float fStack_dc;
  float fStack_d8;
  float afStack_d4 [4];
  float fStack_c4;
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  float fStack_90;
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  float fStack_78;
  float fStack_74;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  CDemonLight *pCStack_18;
  UOrientationVector *pUStack_14;
  
  bVar6 = 0;
  EVar1 = this_ptr->light_actor_type;
  if (EVar1 != LIGHT_TYPE_CUSTOM) {
    pCStack_18 = &this_ptr->light;
    pUStack_14 = &this_ptr->light_orient;
    this_ptr_00 = &(this_ptr->base).model;
    if (EVar1 < LIGHT_TYPE_LANTERN) {
      core_dmodel_cpp_CKeyFramedModelInstance_setModelName_FUN_004625f0
                (this_ptr_00,"flashlit.kfm");
      core_dmodel_cpp_CKeyFramedModelInstance_preCache_FUN_00462580(this_ptr_00);
      (*((this_ptr->base).base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_138);
      fVar2 = 0.5f;
      pCVar4 = &CStack_138;
      pfVar5 = &fStack_f0;
      for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
        *pfVar5 = (pCVar4->min).x;
        pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
        pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
      }
      fStack_a8 = fStack_f0 + fStack_e4;
      fStack_a4 = fStack_ec + fStack_e0;
      fStack_a0 = fStack_e8 + fStack_dc;
      fStack_90 = fStack_f0 + fStack_e4;
      afStack_d4[(uint)bVar6 * -2 + 0x12] = afStack_d4[(uint)bVar6 * -2 + 0xc];
      afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x13] =
           afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0xd];
      fStack_54 = fStack_90 * 0.5f;
      fStack_50 = fStack_8c * 0.5f;
      fStack_4c = fStack_88 * 0.5f;
      fStack_84 = fStack_90 * 0.5f;
      afStack_d4[(uint)bVar6 * -2 + 0x15] = afStack_d4[(uint)bVar6 * -2 + 0x21];
      afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x16] =
           afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x22];
      (this_ptr->blight_pos).x = fStack_84;
      fStack_6c = fStack_a8;
      fStack_68 = fStack_a4;
      fStack_64 = fStack_a0;
      afStack_d4[2] = fStack_a8;
      afStack_d4[(uint)bVar6 * -2 + 3] = afStack_d4[(uint)bVar6 * -2 + 0x1b];
      afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4] =
           afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x1c];
      fStack_30 = afStack_d4[2] * fVar2;
      fStack_2c = afStack_d4[3] * fVar2;
      fStack_28 = fStack_c4 * fVar2;
      fStack_9c = afStack_d4[2] * fVar2;
      afStack_d4[(uint)bVar6 * -2 + 0xf] = afStack_d4[(uint)bVar6 * -2 + 0x2a];
      afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x10] =
           afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x2b];
      fVar2 = (float)0.10000000000000001;
      (this_ptr->blight_pos).y = fStack_98;
      (this_ptr->blight_pos).z = fStack_dc + fVar2;
      (pUStack_14->vec).z = 0.0;
      (pUStack_14->vec).y = (pUStack_14->vec).z;
      (pUStack_14->vec).x = (pUStack_14->vec).y;
      (this_ptr->light).light_enabled_flag = 0;
      (pCStack_18->base).base.focal_length = 56.0;
      (this_ptr->light).base.max_distance = 32.0;
      (this_ptr->base).pickup_type = BOX_PICKUP_CARRY;
      return;
    }
    if (EVar1 == LIGHT_TYPE_LANTERN) {
      core_dmodel_cpp_CKeyFramedModelInstance_setModelName_FUN_004625f0
                (this_ptr_00,"lantern.kfm");
      core_dmodel_cpp_CKeyFramedModelInstance_preCache_FUN_00462580(this_ptr_00);
      (*((this_ptr->base).base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_108);
      fVar2 = 0.5f;
      pCVar4 = &CStack_108;
      pfVar5 = &fStack_120;
      for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
        *pfVar5 = (pCVar4->min).x;
        pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
        pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
      }
      fStack_48 = fStack_120 + fStack_114;
      fStack_44 = fStack_11c + fStack_110;
      fStack_40 = fStack_118 + fStack_10c;
      fStack_60 = fStack_120 + fStack_114;
      afStack_d4[(uint)bVar6 * -2 + 0x1e] = afStack_d4[(uint)bVar6 * -2 + 0x24];
      afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x1f] =
           afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x25];
      fStack_3c = fStack_60 * 0.5f;
      fStack_38 = fStack_5c * 0.5f;
      fStack_34 = fStack_58 * 0.5f;
      fStack_24 = fStack_60 * 0.5f;
      afStack_d4[(uint)bVar6 * -2 + 0x2d] = afStack_d4[(uint)bVar6 * -2 + 0x27];
      afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x2e] =
           afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x28];
      (this_ptr->blight_pos).x = fStack_24;
      fStack_c0 = fStack_48;
      fStack_bc = fStack_44;
      fStack_b8 = fStack_40;
      fStack_b4 = fStack_48;
      afStack_d4[(uint)bVar6 * -2 + 9] = afStack_d4[(uint)bVar6 * -2 + 6];
      afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 10] =
           afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 7];
      fStack_d8 = fStack_b4 * fVar2;
      afStack_d4[0] = fStack_b0 * fVar2;
      afStack_d4[1] = fStack_ac * fVar2;
      fStack_78 = fStack_b4 * fVar2;
      afStack_d4[(uint)bVar6 * -2 + 0x18] = afStack_d4[(uint)bVar6 * -2];
      afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 0x19] =
           afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
      (this_ptr->blight_pos).y = fStack_74;
      (this_ptr->blight_pos).z = fStack_10c;
      (pUStack_14->vec).z = 0.0;
      (pUStack_14->vec).y = (pUStack_14->vec).z;
      (pUStack_14->vec).x = (pUStack_14->vec).y;
      (this_ptr->light_orient).vec.x = 0.2617994;
      (this_ptr->light).light_enabled_flag = 0;
      (this_ptr->light).volumetric_enabled = 1;
      (pCStack_18->base).base.focal_length = 90.0;
      (this_ptr->light).base.max_distance = 48.0;
      iVar3 = g_INT_007e1778;
      (this_ptr->base).pickup_type = BOX_PICKUP_INVENTORY;
      if (iVar3 == 0) {
        this_ptr_01 = g_LightActorFilters;
        iVar3 = 0;
        do {
          _sprintf(acStack_160,"lantern%d.raw",iVar3);
          iVar3 = iVar3 + 1;
          core_dfilter_cpp_CDemonFilter_load_FUN_00459980(this_ptr_01,acStack_160);
          this_ptr_01 = this_ptr_01 + 1;
        } while (iVar3 < 8);
        g_INT_007e1778 = 1;
      }
      core_dlight_cpp_CDemonLight_applyFilter_FUN_0045db40
                (&this_ptr->light,g_LightActorFilters,0,0,0);
      return;
    }
  }
  return;
}
