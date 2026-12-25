// Name: core_doc.cpp_CDoc_tryDescendLadder_FUN_00458930
// Address: 00458930
// Address Range: [[00458930, 00458e7d]]
// Convention: __cdecl
// Signature: int __cdecl core_doc_cpp_CDoc_tryDescendLadder_FUN_00458930(CDoc *this_ptr)

#include "nocturne.h"

int __cdecl core_doc_cpp_CDoc_tryDescendLadder_FUN_00458930(CDoc *this_ptr)

{
  double dVar1;
  float fVar2;
  CLadder *this_ptr_00;
  int iVar3;
  CBoundingBox3D *pCVar4;
  float *pfVar5;
  byte bVar6;
  float10 fVar7;
  float afStackY_1108 [998];
  uint uStack_160;
  uint uStack_15c;
  CBoundingBox3D CStack_150;
  float fStack_138;
  float fStack_134;
  float fStack_130;
  float fStack_12c;
  float fStack_128;
  float fStack_124;
  float fStack_120;
  float afStack_11c [2];
  CVector3f CStack_114;
  float fStack_108;
  float afStack_104 [2];
  CVector3f CStack_fc;
  CVector3f CStack_f0;
  CVector3f CStack_e4;
  float fStack_d8;
  float afStack_d4 [4];
  float fStack_c4;
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  CVector3f CStack_b4;
  CVector3f CStack_a8;
  float fStack_9c;
  float afStack_98 [4];
  float fStack_88;
  CVector3f CStack_84;
  CVector3f CStack_78;
  CVector3f CStack_6c;
  float fStack_60;
  float afStack_5c [4];
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  CVector3f *pCStack_28;
  float fStack_24;
  int iStack_20;
  int iStack_1c;
  CLadder *pCStack_18;
  float fStack_14;
  
  bVar6 = 0;
  this_ptr->ladder_to_descend = (CLadder *)0x0;
  fStack_14 = core_charactr_cpp_CCharacter_getLayerActionBlendWeight_FUN_0042a5a0
                        ((CCharacter *)this_ptr,0);
  if ((float)0.98999999999999999 <= fStack_14) {
    if (((this_ptr->base).base.carry_hands[0].carry_actor == (CDemonActor *)0x0) &&
       ((this_ptr->base).base.carry_hands[1].carry_actor == (CDemonActor *)0x0)) {
      pCStack_28 = &(this_ptr->base).base.base.location.position;
      iStack_1c = 0;
      for (iStack_20 = 0; iStack_20 < g_CDemonSetPtr->actor_count; iStack_20 = iStack_20 + 1) {
        this_ptr_00 = (CLadder *)
                      core_actor_cpp_castToClassHash_FUN_0040c8f0
                                (*(CDemonActor **)((int)g_CDemonSetPtr->actors + iStack_1c),
                                 g_CLadderClassInfo.name_hash);
        pCStack_18 = this_ptr_00;
        if ((this_ptr_00 != (CLadder *)0x0) &&
           (ABS((this_ptr->base).base.base.location.position.y -
                ((this_ptr_00->base).location.position.y + (this_ptr_00->ladder_size).y)) <=
            (float)2)) {
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                    ((CDemonActor *)this_ptr_00,pCStack_28,&CStack_114);
          CStack_f0.x = CStack_114.x;
          *(uint *)((int)&CStack_f0 + (uint)bVar6 * -8 + 4) =
               *(uint *)((int)&CStack_114 + (uint)bVar6 * -8 + 4);
          *(uint *)((int)&CStack_f0 + ((uint)bVar6 * -2 + (uint)bVar6 * -2) * 4 + 8) =
               *(uint *)((int)&CStack_114 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
          if ((ABS(CStack_f0.z) <= (float)4) && (CStack_f0.z <= 0.0)) {
            (*((this_ptr_00->base).vtable._ub)->getBoundingBox)
                      ((CDemonActor *)this_ptr_00,&CStack_150);
            pCVar4 = &CStack_150;
            pfVar5 = &fStack_138;
            for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
              *pfVar5 = (pCVar4->min).x;
              pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
              pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
            }
            if (fStack_12c < CStack_f0.x) {
              if (fStack_12c + 1.0 < CStack_f0.x) goto LAB_004589bb;
              CStack_f0.x = fStack_12c;
            }
            if (CStack_f0.x < fStack_138) {
              if (CStack_f0.x < fStack_138 + (float)-1) goto LAB_004589bb;
              CStack_f0.x = fStack_138;
            }
            fStack_9c = fStack_138 + fStack_12c;
            afStack_98[0] = fStack_134 + fStack_128;
            afStack_98[1] = fStack_130 + fStack_124;
            afStack_d4[2] = fStack_138 + fStack_12c;
            afStack_d4[(uint)bVar6 * -2 + 3] = afStack_98[(uint)bVar6 * -2];
            afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4] =
                 afStack_98[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
            fStack_108 = afStack_d4[2] * 0.5f;
            afStack_104[0] = afStack_d4[3] * 0.5f;
            afStack_104[1] = fStack_c4 * 0.5f;
            fStack_120 = afStack_d4[2] * 0.5f;
            afStack_11c[(uint)bVar6 * -2] = afStack_104[(uint)bVar6 * -2];
            afStack_11c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
                 afStack_104[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
            CStack_f0.z = afStack_11c[1];
            core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
                      (&pCStack_18->base,&CStack_f0,&CStack_a8);
            CStack_84.x = CStack_a8.x;
            afStack_98[(uint)bVar6 * -2 + 6] = *(float *)((int)&CStack_a8 + (uint)bVar6 * -8 + 4);
            afStack_98[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 7] =
                 *(float *)((int)&CStack_a8 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
            if (&CStack_f0 != (CVector3f *)(afStack_98 + 5)) {
              CStack_f0.x = CStack_84.x;
              CStack_f0.y = CStack_84.y;
              CStack_f0.z = CStack_84.z;
            }
            CStack_f0.y = CStack_f0.y + (pCStack_18->ladder_size).y;
            fStack_38 = (this_ptr->base).base.base.orient_matrix.m[0].z;
            fStack_34 = (this_ptr->base).base.base.orient_matrix.m[1].z;
            fStack_3c = (this_ptr->base).base.base.orient_matrix.m[2].z;
            fStack_30 = (pCStack_18->base).orient_matrix.m[0].z;
            fStack_2c = (pCStack_18->base).orient_matrix.m[1].z;
            fStack_24 = (pCStack_18->base).orient_matrix.m[2].z;
            fVar7 = (float10)fcos((float10)0.261799387791667);
            fVar2 = ABS(fStack_3c * fStack_24 + fStack_38 * fStack_30 + fStack_34 * fStack_2c);
            dVar1 = (double)fVar2;
            if (fVar7 <= (float10)fVar2) {
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408de0
                        ((CDemonActor *)this_ptr,&(pCStack_18->base).location.position,&CStack_78);
              fStack_d8 = CStack_78.x;
              afStack_d4[(uint)bVar6 * -2] = *(float *)((int)&CStack_78 + (uint)bVar6 * -8 + 4);
              afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
                   *(float *)((int)&CStack_78 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
              if (0.0 < afStack_d4[1]) {
                uStack_15c = (uint)((ulonglong)dVar1 >> 0x20);
                uStack_160 = SUB84(__BITCAST_UINT64(dVar1),0);
                engine_console_cpp_CConsole_printf_FUN_00436710
                          (g_CConsolePtr,"Ladder dot : %f\n",uStack_160,uStack_15c);
                this_ptr->ladder_to_descend = pCStack_18;
                core_motion_cpp_CMotionController_setDesiredState_FUN_00503620
                          (&(this_ptr->base).base.model.base,0x2d,1);
                (this_ptr->base).player_input.action_state.fire = 0;
                CStack_e4.y = (pCStack_18->ladder_size).y;
                CStack_e4.x = 0.0;
                CStack_e4.z = -1.5;
                core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
                          (&pCStack_18->base,&CStack_e4,&CStack_b4);
                fStack_c0 = CStack_b4.x;
                afStack_d4[(uint)bVar6 * -2 + 6] =
                     *(float *)((int)&CStack_b4 + (uint)bVar6 * -8 + 4);
                afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 7] =
                     *(float *)((int)&CStack_b4 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
                afStack_5c[2] = fStack_c0 - (this_ptr->base).base.base.location.position.x;
                afStack_5c[3] = fStack_bc - (this_ptr->base).base.base.location.position.y;
                fStack_4c = fStack_b8 - (this_ptr->base).base.base.location.position.z;
                afStack_98[2] = afStack_5c[2];
                afStack_98[(uint)bVar6 * -2 + 3] = afStack_5c[(uint)bVar6 * -2 + 3];
                afStack_98[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4] =
                     afStack_5c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 4];
                if (&this_ptr->ladder_offset != (CVector3f *)(afStack_98 + 2)) {
                  (this_ptr->ladder_offset).x = afStack_98[2];
                  (this_ptr->ladder_offset).y = afStack_98[3];
                  (this_ptr->ladder_offset).z = fStack_88;
                }
                fStack_48 = CStack_f0.x - (this_ptr->base).base.base.location.position.x;
                fStack_44 = CStack_f0.y - (this_ptr->base).base.base.location.position.y;
                fStack_40 = CStack_f0.z - (this_ptr->base).base.base.location.position.z;
                CStack_fc.x = fStack_48;
                *(float *)((int)&CStack_fc + (uint)bVar6 * -8 + 4) =
                     afStack_5c[(uint)bVar6 * -2 + 6];
                *(float *)((int)&CStack_fc + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
                     afStack_5c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 7];
                core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005838f0
                          (&CStack_fc,&CStack_6c);
                fStack_60 = CStack_6c.x;
                afStack_5c[(uint)bVar6 * -2] = *(float *)((int)&CStack_6c + (uint)bVar6 * -8 + 4);
                afStack_5c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
                     *(float *)((int)&CStack_6c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
                this_ptr->ladder_blend_time = 1.0;
                this_ptr->ladder_facing_angle = afStack_5c[0];
                return 1;
              }
            }
          }
        }
LAB_004589bb:
        iStack_1c = iStack_1c + 4;
      }
    }
  }
  return 0;
}
