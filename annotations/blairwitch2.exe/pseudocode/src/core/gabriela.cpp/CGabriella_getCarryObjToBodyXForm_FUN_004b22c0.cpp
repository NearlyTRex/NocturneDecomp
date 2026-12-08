// Name: core_gabriela.cpp_CGabriella_getCarryObjToBodyXForm_FUN_004b22c0
// Address: 004b22c0
// Address Range: [[004b22c0, 004b27e5]]
// Convention: __stack2_esi
// Signature: CMatrix3x4f * __stack2_esi core_gabriela_cpp_CGabriella_getCarryObjToBodyXForm_FUN_004b22c0(CGabriella *this_ptr,int hand_index,CMatrix3x4f *out_matrix)

#include "nocturne.h"

CMatrix3x4f * __stack2_esi core_gabriela_cpp_CGabriella_getCarryObjToBodyXForm_FUN_004b22c0(CGabriella *this_ptr,int hand_index,CMatrix3x4f *out_matrix)

{
  CDemonActor *actor_ptr;
  float fVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  CMatrix3x4f *pCVar4;
  float *pfVar5;
  CMatrix3x4f *pCVar6;
  byte bVar7;
  float afStackY_10a4 [940];
  CVector3f *in_stack_fffffe18;
  CMatrix3x4f CStack_1b8;
  CMatrix3x4f CStack_188;
  CMatrix3x4f CStack_158;
  CMatrix3x4f CStack_128;
  CBoundingBox3D CStack_f8;
  float fStack_e0;
  float fStack_dc;
  float fStack_d8;
  float fStack_d4;
  float fStack_d0;
  float fStack_cc;
  CVector3f CStack_c8;
  float fStack_bc;
  float afStack_b8 [2];
  CVector3f CStack_b0;
  CVector3f CStack_a4;
  float fStack_98;
  float afStack_94 [4];
  float fStack_84;
  CVector3f CStack_80;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  CVector3f CStack_50;
  CVector3f CStack_44;
  CVector3f CStack_38;
  float fStack_2c;
  float afStack_28 [2];
  CVector3f CStack_20;
  int iStack_14;
  CDemonActor *pCStack_10;
  
  bVar7 = 0;
  actor_ptr = (this_ptr->base).base.carry_hands[hand_index].carry_actor;
  iStack_14 = (this_ptr->base).base.carry_hands[hand_index].bone_index;
  CStack_c8.z = 0.0;
  CStack_c8.y = 0.0;
  CStack_c8.x = 0.0;
  CStack_b0.z = 0.0;
  CStack_b0.y = 0.0;
  CStack_b0.x = 0.0;
  pCStack_10 = core_actor_cpp_castToClassHash_FUN_0040c8f0
                         (actor_ptr,g_CLightActorClassInfo.name_hash);
  if (pCStack_10 == (CDemonActor *)0x0) goto LAB_004b233f;
  (*((actor_ptr->vtable)._ub)->getBoundingBox)(actor_ptr,&CStack_f8);
  pCVar3 = &CStack_f8;
  pfVar5 = &fStack_e0;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar5 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar7 * -2 + 1) * 4);
    pfVar5 = pfVar5 + (uint)bVar7 * -2 + 1;
  }
  fStack_5c = fStack_e0 + fStack_d4;
  fStack_58 = fStack_dc + fStack_d0;
  fStack_54 = fStack_d8 + fStack_cc;
  fStack_68 = fStack_e0 + fStack_d4;
  afStack_94[(uint)bVar7 * -2 + 0xc] = afStack_94[(uint)bVar7 * -2 + 0xf];
  afStack_94[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 0xd] =
       afStack_94[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 0x10];
  fStack_74 = fStack_68 * 0.5f;
  fStack_70 = fStack_64 * 0.5f;
  fStack_6c = fStack_60 * 0.5f;
  CStack_50.x = fStack_68 * 0.5f;
  afStack_94[(uint)bVar7 * -2 + 0x12] = afStack_94[(uint)bVar7 * -2 + 9];
  afStack_94[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 0x13] =
       afStack_94[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 10];
  if (&CStack_b0 != (CVector3f *)(afStack_94 + 0x11)) {
    CStack_b0.x = CStack_50.x;
    CStack_b0.y = CStack_50.y;
    CStack_b0.z = CStack_50.z;
  }
  fVar1 = pCStack_10[2].particle_systems[4].position.z;
  if (fVar1 == 2.8026e-45) {
    CStack_b0.y = fStack_d0;
    goto LAB_004b233f;
  }
  if (fVar1 != 1.4013e-45) {
    if (fVar1 == 4.2039e-45) {
      CStack_b0.y = fStack_d0;
    }
    else {
      g_CurrentFilename = "..\\core\\gabriela.cpp";
      g_CurrentLineNumber = 2372;
      core_main_c_displayErrorAndQuit_FUN_004e4500("Don't know how to carry light %s");
    }
    goto LAB_004b233f;
  }
  if (hand_index == 0) {
    core_xform_cpp_buildRotationY_FUN_005932c0(-1.5707964,&CStack_1b8);
    pCVar4 = &CStack_1b8;
LAB_004b2627:
    pCVar6 = &CStack_188;
    for (iVar2 = 0xc; iVar2 != 0; iVar2 = iVar2 + -1) {
      pCVar6->m[0].w = pCVar4->m[0].w;
      pCVar4 = (CMatrix3x4f *)((int)pCVar4 + ((uint)bVar7 * -2 + 1) * 4);
      pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar7 * -2 + 1) * 4);
    }
  }
  else {
    if (hand_index == 1) {
      core_xform_cpp_buildRotationY_FUN_005932c0(1.5707964,(CMatrix3x4f *)&stack0xfffffe18);
      pCVar4 = (CMatrix3x4f *)&stack0xfffffe18;
      goto LAB_004b2627;
    }
    core_xform_cpp_setIdentityMatrix3x4_FUN_005918a0(&CStack_188);
  }
  core_xform_cpp_multiplyMatrix3x4_FUN_005916b0
            (&CStack_188,
             (CMatrix3x4f *)
             (this_ptr->base).base.model.bone_transform.bone_model_matrices[iStack_14].m,&CStack_128
            );
  pCVar4 = &CStack_128;
  pCVar6 = &CStack_188;
  for (iVar2 = 0xc; iVar2 != 0; iVar2 = iVar2 + -1) {
    pCVar6->m[0].w = pCVar4->m[0].w;
    pCVar4 = (CMatrix3x4f *)((int)pCVar4 + ((uint)bVar7 * -2 + 1) * 4);
    pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar7 * -2 + 1) * 4);
  }
  core_xform_cpp_matrixToEulerAngles_FUN_00591de0(&CStack_188,in_stack_fffffe18);
  CStack_80.x = fStack_bc;
  afStack_94[(uint)bVar7 * -2 + 6] = afStack_b8[(uint)bVar7 * -2];
  afStack_94[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 7] =
       afStack_b8[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
  if (&CStack_c8 != (CVector3f *)(afStack_94 + 5)) {
    CStack_c8.x = CStack_80.x;
    CStack_c8.y = CStack_80.y;
    CStack_c8.z = CStack_80.z;
  }
  CStack_b0.z = fStack_cc * (float)0.29999999999999999 + fStack_d8 * (float)0.69999999999999996;
LAB_004b233f:
  if (hand_index == 0) {
    CStack_38.y = (float)hand_index;
    CStack_38.x = -0.4;
    CStack_38.z = (float)hand_index;
    if (&CStack_20 != &CStack_38) {
      CStack_20.y = (float)hand_index;
      CStack_20.z = (float)hand_index;
      CStack_20.x = -0.4;
    }
  }
  else if (hand_index == 1) {
    CStack_a4.y = 0.0;
    CStack_a4.z = 0.0;
    CStack_a4.x = 0.4;
    if (&CStack_20 != &CStack_a4) {
      CStack_20.x = 0.4;
      CStack_20.y = 0.0;
      CStack_20.z = 0.0;
    }
  }
  else {
    CStack_20.y = 0.0;
    CStack_20.x = 0.0;
    CStack_20.z = 0.0;
  }
  core_xform_cpp_transformVector3x4InPlace_FUN_005915b0
            (&CStack_20,
             (CMatrix3x4f *)
             (this_ptr->base).base.model.bone_transform.bone_model_matrices[iStack_14].m);
  core_xform_cpp_buildMatrixFromEulerAndPositionDirect_FUN_00591c10
            (&CStack_158,&CStack_20,&CStack_c8);
  core_xform_cpp_transformVector3x4_FUN_00591530(&CStack_b0,&CStack_158,&CStack_44);
  fStack_98 = CStack_44.x;
  afStack_94[(uint)bVar7 * -2] = *(float *)((int)&CStack_44 + (uint)bVar7 * -8 + 4);
  afStack_94[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
       *(float *)((int)&CStack_44 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
  fStack_2c = CStack_20.x - fStack_98;
  afStack_28[0] = CStack_20.y - afStack_94[0];
  afStack_28[1] = CStack_20.z - afStack_94[1];
  afStack_94[2] = CStack_20.x - fStack_98;
  afStack_94[(uint)bVar7 * -2 + 3] = afStack_28[(uint)bVar7 * -2];
  afStack_94[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4] =
       afStack_28[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
  CStack_158.m[0].z = CStack_158.m[0].z + afStack_94[2];
  CStack_158.m[1].z = CStack_158.m[1].z + afStack_94[3];
  CStack_158.m[2].z = CStack_158.m[2].z + fStack_84;
  pCVar4 = &CStack_158;
  pCVar6 = out_matrix;
  for (iVar2 = 0xc; iVar2 != 0; iVar2 = iVar2 + -1) {
    pCVar6->m[0].w = pCVar4->m[0].w;
    pCVar4 = (CMatrix3x4f *)((int)pCVar4 + ((uint)bVar7 * -2 + 1) * 4);
    pCVar6 = (CMatrix3x4f *)((int)pCVar6 + ((uint)bVar7 * -2 + 1) * 4);
  }
  return out_matrix;
}
