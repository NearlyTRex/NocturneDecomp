// Name: core_pendulum.cpp_CPendulum_testCollisionWithActor_FUN_00514f40
// Address: 00514f40
// Address Range: [[00514f40, 005155da]]
// Convention: __cdecl
// Signature: void __cdecl core_pendulum_cpp_CPendulum_testCollisionWithActor_FUN_00514f40(CPendulum *this_ptr,CDemonActor *actor,CDemonActor *left_hand_actor,CDemonActor *right_hand_actor)

#include "nocturne.h"

void __cdecl core_pendulum_cpp_CPendulum_testCollisionWithActor_FUN_00514f40(CPendulum *this_ptr,CDemonActor *actor,CDemonActor *left_hand_actor,CDemonActor *right_hand_actor)

{
  EDeathState EVar1;
  ECollisionType EVar2;
  CKeyFramedModel *pCVar3;
  int iVar4;
  CBoundingBox3D *pCVar5;
  float *pfVar6;
  byte bVar7;
  float afStackY_10dc [3];
  CMatrix3x3f *apCStackY_10d0 [2];
  float afStackY_10c8 [31];
  CMatrix3x3f *apCStackY_104c [2];
  float afStackY_1044 [926];
  CVector3f *input;
  CDeformableModelInstance *pCStack_1a8;
  CDeformableModelInstance *pCStack_1a4;
  CKeyFramedModelInstance *pCStack_1a0;
  float fStack_194;
  float fStack_190;
  float fStack_18c;
  float fStack_188;
  float fStack_184;
  float fStack_180;
  CBoundingBox3D CStack_16c;
  float fStack_154;
  float fStack_150;
  CBoundingBox3D CStack_14c;
  float fStack_124;
  float fStack_120;
  CBoundingBox3D CStack_11c;
  float fStack_f4;
  float afStack_f0 [4];
  CMatrix3x3f *pCStack_e0;
  float afStack_dc [2];
  CMatrix3x3f *pCStack_d4;
  float afStack_d0 [2];
  CVector3f CStack_c8;
  float fStack_bc;
  float fStack_b8;
  float fStack_b4;
  float fStack_b0;
  float fStack_ac;
  float fStack_a8;
  CVector3f aCStack_a4 [2];
  float fStack_88;
  float afStack_84 [4];
  float fStack_74;
  byte auStack_70 [12];
  float afStack_64 [2];
  CMatrix3x3f *pCStack_5c;
  float afStack_58 [4];
  float fStack_48;
  CVector3f CStack_44;
  CVector3f CStack_38;
  float fStack_2c;
  CVector3f CStack_28;
  int iStack_1c;
  float fStack_18;
  CLocation *pCStack_14;
  CVector3i *pCVar8;
  
  bVar7 = 0;
  core_setcolid_cpp_SCollisionInfo_ctor_FUN_00537fa0((SCollisionInfo *)&stack0xfffffe38);
  if ((((left_hand_actor == (CDemonActor *)0x0) ||
       (EVar1 = (*(((left_hand_actor->vtable)._uc)->_uc).getDeathState)
                          ((CCharacter *)left_hand_actor), EVar1 == DEATH_STATE_ALIVE)) &&
      ((right_hand_actor == (CDemonActor *)0x0 ||
       (EVar1 = (*(((right_hand_actor->vtable)._uc)->_uc).getDeathState)
                          ((CCharacter *)right_hand_actor), EVar1 == DEATH_STATE_ALIVE)))) &&
     (EVar2 = (*((actor->vtable)._ub)->getCollisionType)(actor,(SCollisionInfo *)&stack0xfffffe3c),
     EVar2 == COLLISION_TYPE_CYLINDER)) {
    (*((actor->vtable)._ub)->getBoundingBox)(actor,&CStack_11c);
    pCVar5 = &CStack_11c;
    pfVar6 = &fStack_194;
    for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
      *pfVar6 = (pCVar5->min).x;
      pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
      pfVar6 = pfVar6 + (uint)bVar7 * -2 + 1;
    }
    fStack_bc = fStack_194 + fStack_188;
    fStack_b8 = fStack_190 + fStack_184;
    fStack_b4 = fStack_18c + fStack_180;
    afStack_58[2] = fStack_194 + fStack_188;
    afStack_58[(uint)bVar7 * -2 + 3] = afStack_d0[(uint)bVar7 * -2 + 6];
    afStack_58[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4] =
         afStack_d0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 7];
    fStack_2c = afStack_58[2] * 0.5f;
    CStack_28.x = afStack_58[3] * 0.5f;
    CStack_28.y = fStack_48 * 0.5f;
    afStack_f0[1] = afStack_58[2] * 0.5f;
    afStack_f0[(uint)bVar7 * -2 + 2] = *(float *)((int)&CStack_28 + (uint)bVar7 * -8);
    afStack_f0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 3] =
         *(float *)((int)&CStack_28 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 4);
    pCStack_5c = (CMatrix3x3f *)((actor->location).position.x + afStack_f0[1]);
    afStack_58[0] = (actor->location).position.y + afStack_f0[2];
    afStack_58[1] = (actor->location).position.z + afStack_f0[3];
    pCStack_e0 = pCStack_5c;
    afStack_dc[(uint)bVar7 * -2] = afStack_58[(uint)bVar7 * -2];
    afStack_dc[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
         afStack_58[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
    fStack_b0 = (float)pCStack_e0 - (this_ptr->base).location.position.x;
    fStack_ac = afStack_dc[0] - (this_ptr->base).location.position.y;
    input = &CStack_44;
    fStack_a8 = afStack_dc[1] - (this_ptr->base).location.position.z;
    CStack_44.x = fStack_b0;
    *(float *)((int)&CStack_44 + (uint)bVar7 * -8 + 4) = afStack_d0[(uint)bVar7 * -2 + 9];
    *(float *)((int)&CStack_44 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
         afStack_d0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 10];
    core_dirmat_cpp_CMatrix3x3f_transformVectorTranspose_FUN_004495a0
              (&(this_ptr->base).orient_matrix,input,(CVector3f *)(auStack_70 + 8));
    pCStack_d4 = (CMatrix3x3f *)auStack_70._8_4_;
    afStack_d0[(uint)bVar7 * -2] = afStack_64[(uint)bVar7 * -2];
    afStack_d0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1] =
         afStack_64[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
    if (&pCStack_e0 != &pCStack_d4) {
      pCStack_e0 = pCStack_d4;
      afStack_dc[0] = afStack_d0[0];
      afStack_dc[1] = afStack_d0[1];
    }
    (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_14c);
    pCVar5 = &CStack_14c;
    pfVar6 = &CStack_16c.min.z;
    for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
      *pfVar6 = (pCVar5->min).x;
      pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
      pfVar6 = pfVar6 + (uint)bVar7 * -2 + 1;
    }
    if (((((CStack_16c.min.z <= (float)pCStack_e0) && (CStack_16c.max.x <= afStack_dc[0])) &&
         (CStack_16c.max.y <= afStack_dc[1])) &&
        (((float)pCStack_e0 <= CStack_16c.max.z && (afStack_dc[0] <= fStack_154)))) &&
       (afStack_dc[1] <= fStack_150)) {
      pCVar3 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_0044fd20(&this_ptr->model);
      fStack_18 = (float)pCStack_1a0 * (float)pCStack_1a0;
      iStack_1c = pCVar3->vertex_count;
      pCVar8 = pCVar3->vertex_list;
      iVar4 = 0;
      if (0 < iStack_1c) {
        pCStack_14 = &(this_ptr->base).location;
        CStack_28.z = (float)&(this_ptr->base).orient_matrix;
        while( true ) {
          CStack_38.x = (float)pCVar8->x * 0.00390625f;
          CStack_38.y = (float)pCVar8->y * 0.00390625f;
          CStack_38.z = (float)pCVar8->z * 0.00390625f;
          core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_00449530
                    ((CMatrix3x3f *)CStack_28.z,&CStack_38,aCStack_a4);
          CStack_c8.x = aCStack_a4[0].x;
          afStack_d0[(uint)bVar7 * -2 + 3] = *(float *)((int)aCStack_a4 + (uint)bVar7 * -8 + 4);
          afStack_d0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4] =
               *(float *)((int)aCStack_a4 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
          if (&CStack_38 != (CVector3f *)(afStack_d0 + 2)) {
            CStack_38.x = CStack_c8.x;
            CStack_38.y = CStack_c8.y;
            CStack_38.z = CStack_c8.z;
          }
          CStack_38.x = (CStack_38.x + (pCStack_14->position).x) - (actor->location).position.x;
          CStack_38.y = (CStack_38.y + (pCStack_14->position).y) - (actor->location).position.y;
          CStack_38.z = (CStack_38.z + (pCStack_14->position).z) - (actor->location).position.z;
          if ((((float)pCStack_1a8 <= CStack_38.y) && (CStack_38.y <= (float)pCStack_1a4 + 1.0)) &&
             (CStack_38.x * CStack_38.x + CStack_38.z * CStack_38.z <= fStack_18)) break;
          iVar4 = iVar4 + 1;
          pCVar8 = pCVar8 + 1;
          if (iStack_1c <= iVar4) {
            return;
          }
        }
        if (left_hand_actor != (CDemonActor *)0x0) {
          (*(((left_hand_actor->vtable)._uc)->_uc).kill)
                    ((CCharacter *)left_hand_actor,7,(CVector3f *)0x0,-1.0);
        }
        if (right_hand_actor != (CDemonActor *)0x0) {
          (*(((right_hand_actor->vtable)._uc)->_uc).kill)
                    ((CCharacter *)right_hand_actor,7,(CVector3f *)0x0,-1.0);
        }
        (*((actor->vtable)._ub)->getBoundingBox)(actor,&CStack_16c);
        pCVar5 = &CStack_16c;
        pfVar6 = &fStack_124;
        for (iVar4 = 6; iVar4 != 0; iVar4 = iVar4 + -1) {
          *pfVar6 = (pCVar5->min).x;
          pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
          pfVar6 = pfVar6 + (uint)bVar7 * -2 + 1;
        }
        afStack_84[2] = fStack_124 + CStack_11c.min.y;
        afStack_84[3] = fStack_120 + CStack_11c.min.z;
        fStack_74 = CStack_11c.min.x + CStack_11c.max.x;
        afStack_64[0] = fStack_124 + CStack_11c.min.y;
        afStack_64[(uint)bVar7 * -2 + 1] = afStack_84[(uint)bVar7 * -2 + 3];
        (&pCStack_5c)[(uint)bVar7 * -2 + (uint)bVar7 * -2] =
             (CMatrix3x3f *)afStack_84[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 4];
        fStack_88 = afStack_64[0] * 0.5f;
        afStack_84[0] = afStack_64[1] * 0.5f;
        afStack_84[1] = (float)pCStack_5c * 0.5f;
        afStack_f0[2] = afStack_64[0] * 0.5f;
        afStack_f0[(uint)bVar7 * -2 + 3] = afStack_84[(uint)bVar7 * -2];
        (&pCStack_e0)[(uint)bVar7 * -2 + (uint)bVar7 * -2] =
             (CMatrix3x3f *)afStack_84[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
        fStack_f4 = (actor->location).position.x + afStack_f0[2];
        afStack_f0[0] = (actor->location).position.y + afStack_f0[3];
        afStack_f0[1] = (actor->location).position.z + (float)pCStack_e0;
        auStack_70._0_4_ = fStack_f4;
        afStack_84[(uint)bVar7 * -2 + 6] = afStack_f0[(uint)bVar7 * -2];
        *(float *)(auStack_70 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
             afStack_f0[(uint)bVar7 * -2 + (uint)bVar7 * -2 + 1];
        if (&CStack_28 != (CVector3f *)(afStack_84 + 5)) {
          CStack_28.x = (float)auStack_70._0_4_;
          CStack_28.y = (float)auStack_70._4_4_;
          CStack_28.z = (float)auStack_70._8_4_;
        }
        core_gore_cpp_CGore_spawnBloodBurst_FUN_004c9850
                  (g_CGorePtr,&CStack_28,(CVector3f *)0x0,200,BLOOD_TYPE_RED);
        return;
      }
    }
  }
  return;
}
