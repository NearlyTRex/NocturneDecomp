// Name: core_frankgen.cpp_CFrankenstienMachine_renderOpaque_FUN_004aca90
// Address: 004aca90
// Address Range: [[004aca90, 004acc1b]]
// Convention: __cdecl
// Signature: int __cdecl core_frankgen_cpp_CFrankenstienMachine_renderOpaque_FUN_004aca90(CFrankenstienMachine *this_ptr)

#include "nocturne.h"

int __cdecl core_frankgen_cpp_CFrankenstienMachine_renderOpaque_FUN_004aca90(CFrankenstienMachine *this_ptr)

{
  float fVar1;
  CDemonActor *pCVar2;
  int iVar3;
  CBoundingBox3D *pCVar4;
  CBoundingBox3D *pCVar5;
  byte bVar6;
  float10 fVar7;
  int skip_shadow_test;
  float fStack_50;
  CBoundingBox3D CStack_4c;
  CBoundingBox3D CStack_34;
  double dStack_1c;
  
  bVar6 = 0;
  if (g_CDemonMission_PTR_00618170->is_in_editor != 0) {
    pCVar2 = core_frankgen_cpp_findLeader_FUN_004ace60();
    this_ptr->master_frame = *(float *)(pCVar2[1].actor_name + 4);
    core_frankgen_cpp_CFrankenstienMachine_updateAnchorPosition_FUN_004accb0(this_ptr);
  }
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004089d0(&this_ptr->base);
  skip_shadow_test = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_4c);
  pCVar4 = &CStack_4c;
  pCVar5 = &CStack_34;
  for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
    (pCVar5->min).x = (pCVar4->min).x;
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
    pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar6 * -2 + 1) * 4);
  }
  iVar3 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041a840(&CStack_34,skip_shadow_test);
  if (iVar3 != 0) {
    core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_0044fcc0
              (&this_ptr->bed_model,this_ptr->part_frame,-1);
    if ((this_ptr->body_model).model_name[0] != '\0') {
      fVar1 = this_ptr->master_frame;
      if ((int)fVar1 < 0x4400c000) {
        fStack_50 = 201.0;
      }
      else if ((int)fVar1 < 0x44e10000) {
        fStack_50 = 0.0;
      }
      else if ((int)fVar1 < 0x44ed8000) {
        fStack_50 = this_ptr->master_frame + -1800.0f;
      }
      else if ((int)fVar1 < 0x44fa0000) {
        fStack_50 = 100.0;
      }
      else {
        fVar1 = (this_ptr->master_frame + -2000.0f) * (float)3;
        dStack_1c = floor((double)(fVar1 * 0.005f));
        fVar7 = (float10)fVar1 - (float10)dStack_1c * (float10)200;
        fStack_50 = (float)fVar7;
        if ((float10)100.0f < fVar7) {
          fStack_50 = 200.0f - fStack_50;
        }
        fStack_50 = fStack_50 + 99.0f;
      }
      core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_0044fcc0
                (&this_ptr->body_model,fStack_50,-1);
      core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10(&this_ptr->base);
      return iVar3;
    }
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408a10(&this_ptr->base);
  return iVar3;
}
