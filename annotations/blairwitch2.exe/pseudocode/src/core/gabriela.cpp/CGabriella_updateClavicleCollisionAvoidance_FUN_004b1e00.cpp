// Name: core_gabriela.cpp_CGabriella_updateClavicleCollisionAvoidance_FUN_004b1e00
// Address: 004b1e00
// Address Range: [[004b1e00, 004b20c2]]
// Convention: __cdecl
// Signature: void __cdecl core_gabriela_cpp_CGabriella_updateClavicleCollisionAvoidance_FUN_004b1e00(CGabriella *this_ptr,float delta_time,int has_carried_objects)

#include "nocturne.h"

void __cdecl core_gabriela_cpp_CGabriella_updateClavicleCollisionAvoidance_FUN_004b1e00(CGabriella *this_ptr,float delta_time,int has_carried_objects)

{
  CDeformableModelInstance *this_ptr_00;
  CDemonActor *pCVar1;
  float fVar2;
  int iVar3;
  CBoundingBox3D *pCVar4;
  float *pfVar5;
  byte bVar6;
  float afStackY_1038 [988];
  CBoundingBox3D local_b0;
  float fStack_98;
  float fStack_94;
  float fStack_90;
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  CBoundingBox3D CStack_80;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float afStack_4c [4];
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_24;
  CVector3f local_20;
  
  bVar6 = 0;
  fVar2 = delta_time / 0.5f;
  this_ptr->left_clavicle_blend = this_ptr->left_clavicle_blend - fVar2;
  this_ptr->right_clavicle_blend = this_ptr->right_clavicle_blend - fVar2;
  if (this_ptr->left_clavicle_blend < 0.0) {
    this_ptr->left_clavicle_blend = 0.0;
  }
  if (this_ptr->right_clavicle_blend < 0.0) {
    this_ptr->right_clavicle_blend = 0.0;
  }
  if (has_carried_objects != 0) {
    core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30(g_CDemonSetPtr,(CDemonActor *)this_ptr);
    pCVar1 = (this_ptr->base).base.carry_hands[0].carry_actor;
    if (pCVar1 != (CDemonActor *)0x0) {
      core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30(g_CDemonSetPtr,pCVar1);
    }
    pCVar1 = (this_ptr->base).base.carry_hands[1].carry_actor;
    if (pCVar1 != (CDemonActor *)0x0) {
      core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30(g_CDemonSetPtr,pCVar1);
    }
    core_setcolid_cpp_CDemonSet_disableIgnore_FUN_00537e90(g_CDemonSetPtr);
    local_20.z = 0.0;
    local_20.y = 0.0;
    local_20.x = 0.0;
    pCVar1 = (this_ptr->base).base.carry_hands[0].carry_actor;
    if (pCVar1 == (CDemonActor *)0x0) {
      local_20.x = -0.5;
    }
    else {
      (*((pCVar1->vtable)._ub)->getBoundingBox)(pCVar1,&local_b0);
      pCVar4 = &local_b0;
      pfVar5 = &fStack_68;
      for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
        *pfVar5 = (pCVar4->min).x;
        pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
        pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
      }
      fStack_50 = fStack_5c - fStack_68;
      afStack_4c[0] = fStack_58 - fStack_64;
      afStack_4c[1] = fStack_54 - fStack_60;
      fStack_2c = fStack_5c - fStack_68;
      afStack_4c[(uint)bVar6 * -2 + 9] = afStack_4c[(uint)bVar6 * -2];
      afStack_4c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 10] =
           afStack_4c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
      local_20.x = -fStack_24;
    }
    core_gabriela_cpp_CGabriella_binarySearchClavicleBlend_FUN_004b20d0
              (this_ptr,delta_time,&this_ptr->left_clavicle_blend,g_GabriellaIndices[0x10],
               g_GabriellaIndices[1],&local_20);
    pCVar1 = (this_ptr->base).base.carry_hands[1].carry_actor;
    if (pCVar1 == (CDemonActor *)0x0) {
      local_20.x = 0.5;
    }
    else {
      (*((pCVar1->vtable)._ub)->getBoundingBox)(pCVar1,&CStack_80);
      pCVar4 = &CStack_80;
      pfVar5 = &fStack_98;
      for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
        *pfVar5 = (pCVar4->min).x;
        pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
        pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
      }
      fStack_38 = fStack_8c - fStack_98;
      fStack_34 = fStack_88 - fStack_94;
      fStack_30 = fStack_84 - fStack_90;
      afStack_4c[2] = fStack_8c - fStack_98;
      afStack_4c[(uint)bVar6 * -2 + 3] = afStack_4c[(uint)bVar6 * -2 + 6];
      afStack_4c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4] =
           afStack_4c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 7];
      local_20.x = fStack_3c;
    }
    core_gabriela_cpp_CGabriella_binarySearchClavicleBlend_FUN_004b20d0
              (this_ptr,delta_time,&this_ptr->right_clavicle_blend,g_GabriellaIndices[0x11],
               g_GabriellaIndices[2],&local_20);
    core_setcolid_cpp_CDemonSet_init_FUN_00537e00(g_CDemonSetPtr);
    return;
  }
  this_ptr_00 = &(this_ptr->base).base.model;
  core_skeleton_cpp_CDeformableModelInstance_blendMotion_FUN_00545a60
            (this_ptr_00,0,0.0,this_ptr->left_clavicle_blend,g_GabriellaIndices[1],
             core_skeleton_cpp_blendWeightCallback_FUN_00544cc0);
  core_skeleton_cpp_CDeformableModelInstance_blendMotion_FUN_00545a60
            (this_ptr_00,0,0.0,this_ptr->right_clavicle_blend,g_GabriellaIndices[2],
             core_skeleton_cpp_blendWeightCallback_FUN_00544cc0);
  return;
}
