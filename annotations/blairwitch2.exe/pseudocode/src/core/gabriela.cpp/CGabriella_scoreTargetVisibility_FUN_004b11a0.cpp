// Name: core_gabriela.cpp_CGabriella_scoreTargetVisibility_FUN_004b11a0
// Address: 004b11a0
// Address Range: [[004b11a0, 004b1528]]
// Convention: __cdecl
// Signature: float __cdecl core_gabriela_cpp_CGabriella_scoreTargetVisibility_FUN_004b11a0(CGabriella *this_ptr,CDemonActor *target_actor,int use_wider_fov)

#include "nocturne.h"

float __cdecl core_gabriela_cpp_CGabriella_scoreTargetVisibility_FUN_004b11a0(CGabriella *this_ptr,CDemonActor *target_actor,int use_wider_fov)

{
  CCharacter *this_ptr_00;
  int iVar1;
  EDeathState EVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_1090 [967];
  CDemonSet *this_ptr_01;
  CVector3f *input_local_point;
  double local_15c;
  float fStack_154;
  CVector3f aCStack_150 [10];
  float fStack_d8;
  float fStack_d4;
  float fStack_d0;
  float fStack_cc;
  float fStack_c8;
  float fStack_c4;
  CBoundingBox3D CStack_c0;
  CVector3f CStack_a8;
  CVector3f CStack_9c;
  float fStack_90;
  float afStack_8c [4];
  float fStack_7c;
  float fStack_78;
  float fStack_74;
  float fStack_70;
  CVector3f CStack_6c;
  CVector3f CStack_60;
  float fStack_54;
  float afStack_50 [4];
  float fStack_40;
  CVector3f CStack_3c;
  float fStack_30;
  float afStack_2c [2];
  CVector3f CStack_24;
  float fStack_18;
  float fStack_14;
  
  bVar5 = 0;
  this_ptr_00 = (CCharacter *)
                core_actor_cpp_castToClassHash_FUN_0040c8f0
                          (target_actor,g_CEnemyClassInfo.name_hash);
  __arrinit(&local_15c,10,&g_CVectorTypeInfo);
  iVar1 = (*((target_actor->vtable)._ub)->getTargetPoints)(target_actor,(CVector3f *)&local_15c);
  if ((iVar1 != 0) &&
     ((this_ptr_00 == (CCharacter *)0x0 ||
      (EVar2 = (*(((this_ptr_00->base).vtable._uc)->_uc).getDeathState)(this_ptr_00), (int)EVar2 < 1
      )))) {
    core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
              ((CDemonActor *)this_ptr,&(target_actor->location).position,&CStack_24);
    CStack_9c.x = CStack_24.x;
    *(uint *)((int)&CStack_9c + (uint)bVar5 * -8 + 4) =
         *(uint *)((int)&CStack_24 + (uint)bVar5 * -8 + 4);
    *(uint *)((int)&CStack_9c + ((uint)bVar5 * -2 + (uint)bVar5 * -2) * 4 + 8) =
         *(uint *)((int)&CStack_24 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
    if (0.0 < CStack_9c.z) {
      fStack_154 = SQRT(CStack_9c.z * CStack_9c.z +
                        CStack_9c.x * CStack_9c.x + CStack_9c.y * CStack_9c.y);
      fStack_14 = fStack_154;
      core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005838f0(&CStack_9c,&CStack_60);
      fStack_54 = CStack_60.x;
      afStack_50[(uint)bVar5 * -2] = *(float *)((int)&CStack_60 + (uint)bVar5 * -8 + 4);
      afStack_50[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
           *(float *)((int)&CStack_60 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
      if (use_wider_fov == 0) {
        if ((float)30 < fStack_154) {
          return -1.0;
        }
        local_15c = (double)afStack_50[0];
        if (afStack_50[0] < (float)-0.78149070982587099) {
          return -1.0;
        }
        if (1.56298141965174 < local_15c) {
          return -1.0;
        }
      }
      else {
        if ((float)35 < fStack_154) {
          return -1.0;
        }
        if (afStack_50[0] < -0.7853982f) {
          return -1.0;
        }
        if (0x3fc90fdb < (int)afStack_50[0]) {
          return -1.0;
        }
      }
      (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_c0)
      ;
      pCVar3 = &CStack_c0;
      pfVar4 = &fStack_d8;
      for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
        *pfVar4 = (pCVar3->min).x;
        pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
        pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
      }
      fStack_78 = fStack_d8 + fStack_cc;
      fStack_74 = fStack_d4 + fStack_c8;
      fStack_70 = fStack_d0 + fStack_c4;
      afStack_8c[2] = fStack_d8 + fStack_cc;
      afStack_8c[(uint)bVar5 * -2 + 3] = afStack_8c[(uint)bVar5 * -2 + 6];
      afStack_8c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
           afStack_8c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 7];
      input_local_point = aCStack_150;
      fStack_30 = afStack_8c[2] * 0.5f;
      afStack_2c[0] = afStack_8c[3] * 0.5f;
      afStack_2c[1] = fStack_7c * 0.5f;
      afStack_50[2] = afStack_8c[2] * 0.5f;
      afStack_50[(uint)bVar5 * -2 + 3] = afStack_2c[(uint)bVar5 * -2];
      afStack_50[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4] =
           afStack_2c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
      fStack_90 = (this_ptr->base).base.base.location.position.x + afStack_50[2];
      afStack_8c[0] = (this_ptr->base).base.base.location.position.y + afStack_50[3];
      afStack_8c[1] = (this_ptr->base).base.base.location.position.z + fStack_40;
      CStack_a8.x = fStack_90;
      *(float *)((int)&CStack_a8 + (uint)bVar5 * -8 + 4) = afStack_8c[(uint)bVar5 * -2];
      *(float *)((int)&CStack_a8 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
           afStack_8c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
                (target_actor,input_local_point,&CStack_3c);
      iVar1 = 1;
      CStack_6c.x = CStack_3c.x;
      *(uint *)((int)&CStack_6c + (uint)bVar5 * -8 + 4) =
           *(uint *)((int)&CStack_3c + (uint)bVar5 * -8 + 4);
      this_ptr_01 = g_CDemonSetPtr;
      *(uint *)((int)&CStack_6c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
           *(uint *)((int)&CStack_3c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
      core_setcolid_cpp_CDemonSet_setRayType_FUN_00537eb0(this_ptr_01,iVar1);
      core_setcolid_cpp_CDemonSet_ignore_FUN_00537e30(g_CDemonSetPtr,(CDemonActor *)this_ptr);
      fStack_18 = core_setcolid_cpp_CDemonSet_raycast_FUN_00535ee0
                            (g_CDemonSetPtr,&CStack_a8,&CStack_6c);
      core_setcolid_cpp_CDemonSet_init_FUN_00537e00(g_CDemonSetPtr);
      if ((fStack_18 <= 1.0) && (target_actor == g_CDemonSetPtr->collision_actor)) {
        return fStack_14;
      }
    }
  }
  return -1.0;
}
