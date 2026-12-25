// Name: core_stranger.cpp_CStranger_tryDescendLadder_FUN_0058d3c0
// Address: 0058d3c0
// Address Range: [[0058d3c0, 0058d90d]]
// Convention: __cdecl
// Signature: int __cdecl core_stranger_cpp_CStranger_tryDescendLadder_FUN_0058d3c0(CStranger *this_ptr)

#include "nocturne.h"

int __cdecl core_stranger_cpp_CStranger_tryDescendLadder_FUN_0058d3c0(CStranger *this_ptr)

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
  CBoundingBox3D local_150;
  float local_138;
  float fStack_134;
  float fStack_130;
  float fStack_12c;
  float fStack_128;
  float fStack_124;
  float fStack_120;
  float afStack_11c [2];
  CVector3f local_114;
  float fStack_108;
  float afStack_104 [2];
  CVector3f CStack_fc;
  CVector3f local_f0;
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
  CVector3f *local_28;
  float fStack_24;
  int local_20;
  int local_1c;
  CLadder *local_18;
  float local_14;
  
  bVar6 = 0;
  this_ptr->ladder_to_descend = (CLadder *)0x0;
  local_14 = core_charactr_cpp_CCharacter_getLayerActionBlendWeight_FUN_00434590
                       ((CCharacter *)this_ptr,0);
  if ((float)0.98999999999999999 <= local_14) {
    if (((this_ptr->base).base.carry_hands[0].carry_actor == (CDemonActor *)0x0) &&
       ((this_ptr->base).base.carry_hands[1].carry_actor == (CDemonActor *)0x0)) {
      local_28 = &(this_ptr->base).base.base.location.position;
      local_1c = 0;
      for (local_20 = 0; local_20 < g_CDemonSetPtr->actor_count; local_20 = local_20 + 1) {
        this_ptr_00 = (CLadder *)
                      core_actor_cpp_castToClassHash_FUN_0040c600
                                (*(CDemonActor **)((int)g_CDemonSetPtr->actors + local_1c),
                                 g_CLadderClassInfo.name_hash);
        local_18 = this_ptr_00;
        if ((this_ptr_00 != (CLadder *)0x0) &&
           (ABS((this_ptr->base).base.base.location.position.y -
                ((this_ptr_00->base).location.position.y + (this_ptr_00->ladder_size).y)) <=
            (float)2)) {
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                    ((CDemonActor *)this_ptr_00,local_28,&local_114);
          local_f0.x = local_114.x;
          *(uint *)((int)&local_f0 + (uint)bVar6 * -8 + 4) =
               *(uint *)((int)&local_114 + (uint)bVar6 * -8 + 4);
          *(uint *)((int)&local_f0 + ((uint)bVar6 * -2 + (uint)bVar6 * -2) * 4 + 8) =
               *(uint *)((int)&local_114 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
          if ((ABS(local_f0.z) <= (float)4) && (local_f0.z <= 0.0)) {
            (*((this_ptr_00->base).vtable._ub)->getBoundingBox)
                      ((CDemonActor *)this_ptr_00,&local_150);
            pCVar4 = &local_150;
            pfVar5 = &local_138;
            for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
              *pfVar5 = (pCVar4->min).x;
              pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
              pfVar5 = pfVar5 + (uint)bVar6 * -2 + 1;
            }
            if (fStack_12c < local_f0.x) {
              if (fStack_12c + 1.0 < local_f0.x) goto LAB_0058d44b;
              local_f0.x = fStack_12c;
            }
            if (local_f0.x < local_138) {
              if (local_f0.x < local_138 + (float)-1) goto LAB_0058d44b;
              local_f0.x = local_138;
            }
            fStack_9c = local_138 + fStack_12c;
            afStack_98[0] = fStack_134 + fStack_128;
            afStack_98[1] = fStack_130 + fStack_124;
            afStack_d4[2] = local_138 + fStack_12c;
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
            local_f0.z = afStack_11c[1];
            core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                      (&local_18->base,&local_f0,&CStack_a8);
            CStack_84.x = CStack_a8.x;
            afStack_98[(uint)bVar6 * -2 + 6] = *(float *)((int)&CStack_a8 + (uint)bVar6 * -8 + 4);
            afStack_98[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 7] =
                 *(float *)((int)&CStack_a8 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
            if (&local_f0 != (CVector3f *)(afStack_98 + 5)) {
              local_f0.x = CStack_84.x;
              local_f0.y = CStack_84.y;
              local_f0.z = CStack_84.z;
            }
            local_f0.y = local_f0.y + (local_18->ladder_size).y;
            fStack_38 = (this_ptr->base).base.base.orient_matrix.m[0].z;
            fStack_34 = (this_ptr->base).base.base.orient_matrix.m[1].z;
            fStack_3c = (this_ptr->base).base.base.orient_matrix.m[2].z;
            fStack_30 = (local_18->base).orient_matrix.m[0].z;
            fStack_2c = (local_18->base).orient_matrix.m[1].z;
            fStack_24 = (local_18->base).orient_matrix.m[2].z;
            fVar7 = (float10)fcos((float10)0.261799387791667);
            fVar2 = ABS(fStack_3c * fStack_24 + fStack_38 * fStack_30 + fStack_34 * fStack_2c);
            dVar1 = (double)fVar2;
            if (fVar7 <= (float10)fVar2) {
              core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                        ((CDemonActor *)this_ptr,&(local_18->base).location.position,&CStack_78);
              fStack_d8 = CStack_78.x;
              afStack_d4[(uint)bVar6 * -2] = *(float *)((int)&CStack_78 + (uint)bVar6 * -8 + 4);
              afStack_d4[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1] =
                   *(float *)((int)&CStack_78 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
              if (0.0 < afStack_d4[1]) {
                uStack_15c = (uint)((ulonglong)dVar1 >> 0x20);
                uStack_160 = SUB84(__BITCAST_UINT64(dVar1),0);
                engine_console_cpp_CConsole_printf_FUN_00445430
                          (g_CConsolePtr,"Ladder dot : %f\n",uStack_160,uStack_15c);
                this_ptr->ladder_to_descend = local_18;
                core_motion_cpp_CMotionController_setDesiredState_FUN_005247c0
                          (&(this_ptr->base).base.model.base,0x38,1);
                (this_ptr->base).player_input.action_state.fire = 0;
                CStack_e4.y = (local_18->ladder_size).y;
                CStack_e4.x = 0.0;
                CStack_e4.z = -1.5;
                core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                          (&local_18->base,&CStack_e4,&CStack_b4);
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
                fStack_48 = local_f0.x - (this_ptr->base).base.base.location.position.x;
                fStack_44 = local_f0.y - (this_ptr->base).base.base.location.position.y;
                fStack_40 = local_f0.z - (this_ptr->base).base.base.location.position.z;
                CStack_fc.x = fStack_48;
                *(float *)((int)&CStack_fc + (uint)bVar6 * -8 + 4) =
                     afStack_5c[(uint)bVar6 * -2 + 6];
                *(float *)((int)&CStack_fc + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
                     afStack_5c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 7];
                core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005a7520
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
LAB_0058d44b:
        local_1c = local_1c + 4;
      }
    }
  }
  return 0;
}
