// Name: core_door.cpp_CDoor_renderBackground_FUN_00455e10
// Address: 00455e10
// Address Range: [[00455e10, 00455e81]]
// Convention: __cdecl
// Signature: void __cdecl core_door_cpp_CDoor_renderBackground_FUN_00455e10(CDoor *this_ptr,int layer_flag)

#include "nocturne.h"

void __cdecl core_door_cpp_CDoor_renderBackground_FUN_00455e10(CDoor *this_ptr,int layer_flag)

{
  CBoundingBox3D *this_ptr_00;
  int iVar1;
  CBoundingBox3D local_1c;
  
  if ((layer_flag != 0) && (1 < (int)this_ptr->one_shot)) {
    this_ptr->one_shot = ONE_SHOT_DONE_IN_BACKGROUND;
    core_actor_cpp_CDemonActor_setupRenderState_FUN_00409f20(&this_ptr->base);
    iVar1 = 0;
    this_ptr_00 = (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_1c);
    iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041ceb0(this_ptr_00,iVar1);
    if (iVar1 != 0) {
      core_dmodel_cpp_CKeyFramedModelInstance_prepareForRendering_FUN_004544d0
                (&this_ptr->model,0.0,-1);
    }
    core_actor_cpp_CDemonActor_restoreRenderState_FUN_00409f60(&this_ptr->base);
    return;
  }
  return;
}
