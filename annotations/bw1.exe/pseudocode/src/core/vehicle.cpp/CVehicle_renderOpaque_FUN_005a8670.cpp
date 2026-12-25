// Name: core_vehicle.cpp_CVehicle_renderOpaque_FUN_005a8670
// Address: 005a8670
// Address Range: [[005a8670, 005a899d]]
// Convention: __cdecl
// Signature: int __cdecl core_vehicle_cpp_CVehicle_renderOpaque_FUN_005a8670(CVehicle *this_ptr)

#include "nocturne.h"

int __cdecl core_vehicle_cpp_CVehicle_renderOpaque_FUN_005a8670(CVehicle *this_ptr)

{
  int iVar1;
  CKeyFramedModelInstance *this_ptr_00;
  CVector3f *pCVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  CBoundingBox3D *pCVar5;
  CVector3f *pCVar6;
  byte bVar7;
  int in_stack_0000000c;
  uint auStackY_1048 [990];
  float fov;
  int skip_shadow_test;
  float falloff;
  CBoundingBox3D CStack_a8;
  CBoundingBox3D CStack_90;
  CBoundingBox3D CStack_78;
  CVector3f CStack_60;
  CVector3f CStack_54;
  CVector3f CStack_48;
  CVector3f CStack_3c;
  CVector3f CStack_30;
  CVector3f CStack_24;
  int iStack_18;
  CVector3f *pCStack_14;
  
  bVar7 = 0;
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087b0(&this_ptr->base);
  skip_shadow_test = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_90);
  pCVar3 = &CStack_90;
  pfVar4 = (float *)&stack0xffffff40;
  for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
    *pfVar4 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar7 * -2 + 1) * 4);
    pfVar4 = pfVar4 + (uint)bVar7 * -2 + 1;
  }
  iStack_18 = core_box_cpp_CBoundingBox3D_isVisible_FUN_004207b0
                        ((CBoundingBox3D *)&stack0xffffff40,skip_shadow_test);
  this_ptr->is_visible = iStack_18;
  if (iStack_18 != 0) {
    iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00483e60
                      (g_CDemonRenderer_PTR_00612560);
    if ((iVar1 == 0) || (g_CGamePtr->goggles_active != 0)) {
      core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004688a0
                (&this_ptr->model,0.0,-1);
      iVar1 = 0;
      if (0 < this_ptr->tire_count) {
        this_ptr_00 = &this_ptr->tires[0].model;
        pCVar2 = &this_ptr->tires[0].spin_angle;
        pCStack_14 = &this_ptr->tires[0].runtime_rotation;
        pCVar6 = &this_ptr->tires[0].runtime_position;
        do {
          engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_00483850
                    (g_CDemonRenderer_PTR_00612560,pCStack_14,pCVar6);
          engine_drender_cpp_CDemonRenderer_applyScaledTransform_FUN_00483850
                    (g_CDemonRenderer_PTR_00612560,pCVar2,(CVector3f *)0x0);
          core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004688a0
                    (this_ptr_00,0.0,-1);
          engine_drender_cpp_CDemonRenderer_matrixPop_FUN_004839a0(g_CDemonRenderer_PTR_00612560);
          iVar1 = iVar1 + 1;
          pCVar6 = (CVector3f *)&pCVar6[0x24].y;
          engine_drender_cpp_CDemonRenderer_matrixPop_FUN_004839a0(g_CDemonRenderer_PTR_00612560);
          pCVar2 = (CVector3f *)&pCVar2[0x24].y;
          this_ptr_00 = (CKeyFramedModelInstance *)(this_ptr_00[1].part_visibility_flags + 0xe);
        } while (iVar1 < *(int *)(in_stack_0000000c + 0x938));
      }
    }
    else {
      (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_78);
      pCVar3 = &CStack_78;
      pCVar5 = &CStack_a8;
      for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
        (pCVar5->min).x = (pCVar3->min).x;
        pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar7 * -2 + 1) * 4);
        pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar7 * -2 + 1) * 4);
      }
      core_box_cpp_CBoundingBox3D_render_FUN_00421670(&CStack_a8);
    }
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_004087f0(&this_ptr->base);
  if ((this_ptr->is_visible != 0) &&
     (iVar1 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_00483e60
                        (g_CDemonRenderer_PTR_00612560), iVar1 == 0)) {
    CStack_48.z = 6.0;
    CStack_30.z = 6.0;
    CStack_48.x = 1.14;
    CStack_48.y = -0.164;
    CStack_30.x = -1.14;
    CStack_30.y = -0.164;
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40(&this_ptr->base,&CStack_48,&CStack_24)
    ;
    falloff = 10.0;
    fov = 56.0;
    pCVar6 = (CVector3f *)&(this_ptr->base).orient;
    pCVar2 = &CStack_3c;
    CStack_3c.x = CStack_24.x;
    *(uint *)((int)&CStack_3c + (uint)bVar7 * -8 + 4) =
         *(uint *)((int)&CStack_24 + (uint)bVar7 * -8 + 4);
    *(uint *)((int)&CStack_3c + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
         *(uint *)((int)&CStack_24 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
    core_dlight_cpp_renderConeLightGeometry_FUN_00465890(pCVar2,pCVar6,fov,falloff);
    core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408b40(&this_ptr->base,&CStack_30,&CStack_54)
    ;
    CStack_60.x = CStack_54.x;
    *(uint *)((int)&CStack_60 + (uint)bVar7 * -8 + 4) =
         *(uint *)((int)&CStack_54 + (uint)bVar7 * -8 + 4);
    *(uint *)((int)&CStack_60 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8) =
         *(uint *)((int)&CStack_54 + (uint)bVar7 * -8 + (uint)bVar7 * -8 + 8);
    if (&CStack_3c != &CStack_60) {
      CStack_3c.x = CStack_60.x;
      CStack_3c.y = CStack_60.y;
      CStack_3c.z = CStack_60.z;
    }
    core_dlight_cpp_renderConeLightGeometry_FUN_00465890
              (&CStack_3c,&(this_ptr->base).orient.vec,56.0,10.0);
    return iStack_18;
  }
  return iStack_18;
}
