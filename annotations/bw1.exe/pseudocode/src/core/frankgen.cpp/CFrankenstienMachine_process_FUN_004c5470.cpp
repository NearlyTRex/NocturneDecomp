// Name: core_frankgen.cpp_CFrankenstienMachine_process_FUN_004c5470
// Address: 004c5470
// Address Range: [[004c5470, 004c5980]]
// Convention: __cdecl
// Signature: void __cdecl core_frankgen_cpp_CFrankenstienMachine_process_FUN_004c5470(CFrankenstienMachine *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_frankgen_cpp_CFrankenstienMachine_process_FUN_004c5470(CFrankenstienMachine *this_ptr,float delta_time)

{
  float fVar1;
  CFrankenstienMachine *pCVar2;
  int iVar3;
  int iVar4;
  CBoundingBox3D *pCVar5;
  float *pfVar6;
  byte bVar7;
  uint auStackY_1038 [981];
  CVector3f *wind_influence;
  CBoundingBox3D CStack_bc;
  CBoundingBox3D CStack_a4;
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  float fStack_80;
  float fStack_78;
  float fStack_74;
  float fStack_70;
  float fStack_6c;
  float fStack_68;
  float fStack_64;
  float fStack_60;
  CVector3f CStack_5c;
  CVector3f CStack_50;
  CVector3f CStack_44;
  CVector3f CStack_38;
  CVector3f CStack_2c;
  CVector3f CStack_20;
  float fStack_10;
  float fStack_c;
  float fStack_8;
  
  bVar7 = 0;
  g_FLOAT_01cc90b0 = this_ptr->master_frame;
  pCVar2 = (CFrankenstienMachine *)core_frankgen_cpp_findLeader_FUN_004c5e10();
  if (pCVar2 == this_ptr) {
    fVar1 = delta_time * 30.0f + this_ptr->master_frame;
    this_ptr->master_frame = fVar1;
    if (2300.0f <= fVar1) {
      this_ptr->master_frame = this_ptr->master_frame - 2300.0f;
    }
  }
  else {
    this_ptr->master_frame = pCVar2->master_frame;
  }
  if (this_ptr->master_frame < g_FLOAT_01cc90b0) {
    g_FLOAT_01cc90b0 = g_FLOAT_01cc90b0 - 2300.0f;
  }
  core_frankgen_cpp_CFrankenstienMachine_updateAnchorPosition_FUN_004c5c60(this_ptr);
  switch(this_ptr->which_part) {
  case 0:
    fVar1 = this_ptr->master_frame;
    if ((0x44ac8000 < (int)fVar1) && ((int)fVar1 < 0x44c58000)) {
      if ((int)fVar1 < 0x44b90000) {
        fStack_10 = (this_ptr->master_frame + -1380.0f) * (float)0.01 *
                    (float)30 + 20.0f;
      }
      else {
        fStack_10 = (1580.0f - this_ptr->master_frame) * (float)0.01 *
                    (float)50;
      }
      fStack_c = (float)core_frankgen_cpp_CFrankenstienMachine_accumulateParticles_FUN_004c5990
                                  (this_ptr,fStack_10,delta_time);
      fStack_8 = fStack_c;
      (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_a4);
      fVar1 = fStack_8;
      iVar4 = 0;
      pCVar5 = &CStack_a4;
      pfVar6 = &fStack_74;
      for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
        *pfVar6 = (pCVar5->min).x;
        pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
        pfVar6 = pfVar6 + (uint)bVar7 * -2 + 1;
      }
      if (0 < (int)fVar1) {
        do {
          CStack_20.x = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(fStack_74,fStack_68);
          fStack_8 = CStack_20.x;
          fStack_8 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(0.0,0.4);
          CStack_20.y = (1.0 - fStack_8) * fStack_70 + fStack_64 * fStack_8;
          CStack_20.z = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(fStack_6c,fStack_60);
          fStack_8 = CStack_20.z;
          core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                    (&this_ptr->base,&CStack_20,&CStack_38);
          CStack_2c.x = CStack_38.x;
          *(uint *)((int)&CStack_2c + (uint)bVar7 * -8 + 4) =
               *(uint *)((int)&CStack_38 + (uint)bVar7 * -8 + 4);
          *(uint *)((int)&CStack_2c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
               *(uint *)((int)&CStack_38 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
          if (&CStack_20 != &CStack_2c) {
            CStack_20.x = CStack_2c.x;
            CStack_20.y = CStack_2c.y;
            CStack_20.z = CStack_2c.z;
          }
          iVar3 = 0xffff;
          wind_influence = (CVector3f *)0x0;
          fStack_8 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(0.5,1.5);
          core_fire_cpp_CFireEffect_createSmokeParticle_FUN_004b5b30
                    (g_CFireEffectPtr,&CStack_20,fStack_8,wind_influence,iVar3);
          iVar4 = iVar4 + 1;
        } while (iVar4 < (int)fStack_c);
      }
    }
    if ((0x44e10000 < (int)this_ptr->master_frame) && ((int)this_ptr->master_frame < 0x44ed8000)) {
      (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_bc);
      pCVar5 = &CStack_bc;
      pfVar6 = &fStack_8c;
      for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
        *pfVar6 = (pCVar5->min).x;
        pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
        pfVar6 = pfVar6 + (uint)bVar7 * -2 + 1;
      }
      CStack_5c.x = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(fStack_8c,fStack_80);
      CStack_5c.y = fStack_88;
      fStack_8 = CStack_5c.x;
      CStack_5c.z = core_actor_cpp_getRandomFloatFromRange_FUN_0040cc00(fStack_84,fStack_78);
      fStack_8 = CStack_5c.z;
      core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40
                (&this_ptr->base,&CStack_5c,&CStack_50);
      CStack_44.x = CStack_50.x;
      *(uint *)((int)&CStack_44 + (uint)bVar7 * -8 + 4) =
           *(uint *)((int)&CStack_50 + (uint)bVar7 * -8 + 4);
      *(uint *)((int)&CStack_44 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
           *(uint *)((int)&CStack_50 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
      if (&CStack_5c != &CStack_44) {
        CStack_5c.x = CStack_44.x;
        CStack_5c.y = CStack_44.y;
        CStack_5c.z = CStack_44.z;
      }
      core_fire_cpp_CFireEffect_createSpark_FUN_004b59e0
                (g_CFireEffectPtr,&CStack_5c,(CVector3f *)0x0,0x4000,0x10000,0,0xffff);
    }
    core_frankgen_cpp_CFrankenstienMachine_playSfxAtFrame_FUN_004c59f0
              (this_ptr,1.0,"frankx-bed1.wav");
    core_frankgen_cpp_CFrankenstienMachine_playSfxAtFrame_FUN_004c59f0
              (this_ptr,475.0,"frankx-bed2.wav");
    core_frankgen_cpp_CFrankenstienMachine_playSfxAtFrame_FUN_004c59f0
              (this_ptr,809.0,"frankx-bed3.wav");
    core_frankgen_cpp_CFrankenstienMachine_playSfxAtFrame_FUN_004c59f0
              (this_ptr,1050.0,"frankx-bed4.wav");
    core_frankgen_cpp_CFrankenstienMachine_playSfxAtFrame_FUN_004c59f0
              (this_ptr,1380.0,"frankx-water-dip.wav");
    core_frankgen_cpp_CFrankenstienMachine_playSfxAtFrame_FUN_004c59f0
              (this_ptr,2040.0,"frankx-big-ramp-bed5.wav");
switchD_004c54dd_caseD_4:
    return;
  case 1:
    core_frankgen_cpp_CFrankenstienMachine_playSfxAtFrame_FUN_004c59f0
              (this_ptr,131.0,"frankx-crane1.wav");
    return;
  case 2:
    core_frankgen_cpp_CFrankenstienMachine_playSfxAtFrame_FUN_004c59f0
              (this_ptr,527.0,"frankx-crane2.wav");
    return;
  case 3:
    core_frankgen_cpp_CFrankenstienMachine_playSfxAtFrame_FUN_004c59f0
              (this_ptr,1089.0,"frankx-crane3.wav");
    return;
  case 4:
  case 7:
    goto switchD_004c54dd_caseD_4;
  case 5:
    core_frankgen_cpp_CFrankenstienMachine_playSfxAtFrame_FUN_004c59f0
              (this_ptr,864.0,"frankx-arm.wav");
    return;
  case 6:
    core_frankgen_cpp_CFrankenstienMachine_playSfxAtFrame_FUN_004c59f0
              (this_ptr,1702.0,"frankx-flap-up.wav");
    core_frankgen_cpp_CFrankenstienMachine_playSfxAtFrame_FUN_004c59f0
              (this_ptr,1881.0,"frankx-flap-down.wav");
    return;
  case 8:
    core_frankgen_cpp_CFrankenstienMachine_playSfxAtFrame_FUN_004c59f0
              (this_ptr,1950.0,"frankx-big-ramp.wav");
    return;
  default:
    g_CurrentFilename = "..\\core\\frankgen.cpp";
    g_CurrentLineNumber = 318;
    core_main_c_displayErrorAndQuit_FUN_005030e0("WTF!");
    return;
  }
}
