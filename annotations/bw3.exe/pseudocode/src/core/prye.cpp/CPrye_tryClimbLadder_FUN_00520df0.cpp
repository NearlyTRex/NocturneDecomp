// Name: core_prye.cpp_CPrye_tryClimbLadder_FUN_00520df0
// Address: 00520df0
// Address Range: [[00520df0, 0052132b]]
// Convention: __cdecl
// Signature: int __cdecl core_prye_cpp_CPrye_tryClimbLadder_FUN_00520df0(CPrye *this_ptr)

#include "nocturne.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int __cdecl core_prye_cpp_CPrye_tryClimbLadder_FUN_00520df0(CPrye *this_ptr)

{
  CConsole *this_ptr_00;
  CLadder *this_ptr_01;
  int iVar1;
  CBoundingBox3D *pCVar2;
  float *pfVar3;
  byte bVar4;
  float10 fVar5;
  float afStackY_1108 [1001];
  CBoundingBox3D CStack_150;
  float fStack_138;
  float fStack_134;
  float fStack_130;
  float fStack_12c;
  float fStack_128;
  float fStack_124;
  CVector3f CStack_120;
  float fStack_114;
  float afStack_110 [2];
  CVector3f CStack_108;
  float fStack_fc;
  float fStack_f8;
  float fStack_f4;
  CVector3f CStack_f0;
  CVector3f CStack_e4;
  float fStack_d8;
  float afStack_d4 [4];
  float fStack_c4;
  float fStack_c0;
  float fStack_bc;
  CVector3f CStack_b4;
  float fStack_a8;
  float afStack_a4 [2];
  CVector3f CStack_9c;
  float fStack_90;
  float afStack_8c [2];
  CVector3f CStack_84;
  CVector3f CStack_78;
  CVector3f CStack_6c;
  float fStack_60;
  float afStack_5c [4];
  float fStack_4c;
  float fStack_48;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  CVector3f *pCStack_24;
  int iStack_20;
  int iStack_1c;
  CLadder *pCStack_18;
  float fStack_14;
  
  bVar4 = 0;
  (this_ptr->base).ladder_to_climb = (CLadder *)0x0;
  fStack_14 = core_charactr_cpp_CCharacter_getLayerActionBlendWeight_FUN_00433a60
                        ((CCharacter *)this_ptr,0);
  if ((float)0.98999999999999999 <= fStack_14) {
    if (((this_ptr->base).base.carry_hands[0].carry_actor == (CDemonActor *)0x0) &&
       ((this_ptr->base).base.carry_hands[1].carry_actor == (CDemonActor *)0x0)) {
      pCStack_24 = &(this_ptr->base).base.base.location.position;
      iStack_20 = 0;
      for (iStack_1c = 0; iStack_1c < g_CDemonSetPtr->actor_count; iStack_1c = iStack_1c + 1) {
        this_ptr_01 = (CLadder *)
                      core_actor_cpp_castToClassHash_FUN_0040c840
                                (*(CDemonActor **)((int)g_CDemonSetPtr->actors + iStack_20),
                                 g_CLadderClassInfo.name_hash);
        pCStack_18 = this_ptr_01;
        if ((this_ptr_01 != (CLadder *)0x0) &&
           (ABS((this_ptr->base).base.base.location.position.y -
                (this_ptr_01->base).location.position.y) <= (float)2)) {
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                    ((CDemonActor *)this_ptr_01,pCStack_24,&CStack_f0);
          CStack_6c.x = CStack_f0.x;
          *(uint *)((int)&CStack_6c + (uint)bVar4 * -8 + 4) =
               *(uint *)((int)&CStack_f0 + (uint)bVar4 * -8 + 4);
          *(uint *)((int)&CStack_6c + ((uint)bVar4 * -2 + (uint)bVar4 * -2) * 4 + 8) =
               *(uint *)((int)&CStack_f0 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
          if ((ABS(CStack_6c.z) <= (float)4) && (0.0 <= CStack_6c.z)) {
            (*((this_ptr_01->base).vtable._ub)->getBoundingBox)
                      ((CDemonActor *)this_ptr_01,&CStack_150);
            pCVar2 = &CStack_150;
            pfVar3 = &fStack_138;
            for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
              *pfVar3 = (pCVar2->min).x;
              pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
              pfVar3 = pfVar3 + (uint)bVar4 * -2 + 1;
            }
            if (fStack_12c < CStack_6c.x) {
              if (fStack_12c + 1.0 < CStack_6c.x) goto LAB_00520e7b;
              CStack_6c.x = fStack_12c;
            }
            if (CStack_6c.x < fStack_138) {
              if (CStack_6c.x < fStack_138 + (float)-1) goto LAB_00520e7b;
              CStack_6c.x = fStack_138;
            }
            fStack_fc = fStack_138 + fStack_12c;
            fStack_f8 = fStack_134 + fStack_128;
            fStack_f4 = fStack_130 + fStack_124;
            fStack_90 = fStack_138 + fStack_12c;
            afStack_8c[(uint)bVar4 * -2] = afStack_110[(uint)bVar4 * -2 + 6];
            afStack_8c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
                 afStack_110[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 7];
            afStack_5c[2] = fStack_90 * 0.5f;
            afStack_5c[3] = afStack_8c[0] * 0.5f;
            fStack_4c = afStack_8c[1] * 0.5f;
            fStack_48 = fStack_90 * 0.5f;
            afStack_5c[(uint)bVar4 * -2 + 6] = afStack_5c[(uint)bVar4 * -2 + 3];
            afStack_5c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 7] =
                 afStack_5c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4];
            CStack_6c.z = fStack_40;
            core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                      (&pCStack_18->base,&CStack_6c,&CStack_78);
            CStack_108.x = CStack_78.x;
            afStack_110[(uint)bVar4 * -2 + 3] = *(float *)((int)&CStack_78 + (uint)bVar4 * -8 + 4);
            afStack_110[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4] =
                 *(float *)((int)&CStack_78 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
            if (&CStack_6c != (CVector3f *)(afStack_110 + 2)) {
              CStack_6c.x = CStack_108.x;
              CStack_6c.y = CStack_108.y;
              CStack_6c.z = CStack_108.z;
            }
            fStack_2c = (this_ptr->base).base.base.orient_matrix.m[0].z;
            fStack_34 = (this_ptr->base).base.base.orient_matrix.m[1].z;
            fStack_3c = (this_ptr->base).base.base.orient_matrix.m[2].z;
            fStack_28 = (pCStack_18->base).orient_matrix.m[0].z;
            fStack_38 = (pCStack_18->base).orient_matrix.m[1].z;
            fStack_30 = (pCStack_18->base).orient_matrix.m[2].z;
            fVar5 = (float10)fcos((float10)_DAT_005cd53f);
            if (fVar5 <= ABS((float10)fStack_3c * (float10)fStack_30 +
                             (float10)fStack_2c * (float10)fStack_28 +
                             (float10)fStack_34 * (float10)fStack_38)) {
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0
                        ((CDemonActor *)this_ptr,&(pCStack_18->base).location.position,&CStack_b4);
              fStack_a8 = CStack_b4.x;
              afStack_a4[(uint)bVar4 * -2] = *(float *)((int)&CStack_b4 + (uint)bVar4 * -8 + 4);
              afStack_a4[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
                   *(float *)((int)&CStack_b4 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
              if (0.0 < afStack_a4[1]) {
                (this_ptr->base).ladder_to_climb = pCStack_18;
                core_motion_cpp_CMotionController_setDesiredState_FUN_004fc0d0
                          (&(this_ptr->base).base.model.base,0x37,1);
                (this_ptr->base).player_input.action_state.fire = 0;
                CStack_84.x = 0.0;
                CStack_84.z = 2.0;
                CStack_84.y = 0.0;
                core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b80
                          (&pCStack_18->base,&CStack_84,&CStack_e4);
                fStack_60 = CStack_e4.x;
                afStack_5c[(uint)bVar4 * -2] = *(float *)((int)&CStack_e4 + (uint)bVar4 * -8 + 4);
                afStack_5c[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1] =
                     *(float *)((int)&CStack_e4 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
                fStack_d8 = fStack_60 - (this_ptr->base).base.base.location.position.x;
                afStack_d4[0] = afStack_5c[0] - (this_ptr->base).base.base.location.position.y;
                afStack_d4[1] = afStack_5c[1] - (this_ptr->base).base.base.location.position.z;
                afStack_d4[2] = fStack_d8;
                afStack_d4[(uint)bVar4 * -2 + 3] = afStack_d4[(uint)bVar4 * -2];
                afStack_d4[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 4] =
                     afStack_d4[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
                if (&this_ptr->ladder_offset != (CVector3f *)(afStack_d4 + 2)) {
                  (this_ptr->ladder_offset).x = afStack_d4[2];
                  (this_ptr->ladder_offset).y = afStack_d4[3];
                  (this_ptr->ladder_offset).z = fStack_c4;
                }
                fStack_114 = CStack_6c.x - (this_ptr->base).base.base.location.position.x;
                afStack_110[0] = CStack_6c.y - (this_ptr->base).base.base.location.position.y;
                afStack_110[1] = CStack_6c.z - (this_ptr->base).base.base.location.position.z;
                CStack_120.x = fStack_114;
                *(float *)((int)&CStack_120 + (uint)bVar4 * -8 + 4) = afStack_110[(uint)bVar4 * -2];
                *(float *)((int)&CStack_120 + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8) =
                     afStack_110[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 1];
                core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_00576250
                          (&CStack_120,&CStack_9c);
                fStack_c0 = CStack_9c.x;
                afStack_d4[(uint)bVar4 * -2 + 6] =
                     *(float *)((int)&CStack_9c + (uint)bVar4 * -8 + 4);
                afStack_d4[(uint)bVar4 * -2 + (uint)bVar4 * -2 + 7] =
                     *(float *)((int)&CStack_9c + (uint)bVar4 * -8 + (uint)bVar4 * -8 + 8);
                this_ptr->ladder_facing_angle = fStack_bc;
                this_ptr_00 = g_CConsolePtr;
                this_ptr->ladder_blend_time = 1.0;
                engine_console_cpp_CConsole_printf_FUN_00441ff0
                          (this_ptr_00,"Climbing ladder %s\n",pCStack_18);
                return 1;
              }
            }
          }
        }
LAB_00520e7b:
        iStack_20 = iStack_20 + 4;
      }
    }
  }
  return 0;
}
