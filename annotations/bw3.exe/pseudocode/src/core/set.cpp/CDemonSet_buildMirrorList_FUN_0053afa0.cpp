// Name: core_set.cpp_CDemonSet_buildMirrorList_FUN_0053afa0
// Address: 0053afa0
// Address Range: [[0053afa0, 0053b0b3]]
// Convention: __cdecl
// Signature: void __cdecl core_set_cpp_CDemonSet_buildMirrorList_FUN_0053afa0(CDemonSet *this_ptr)

#include "nocturne.h"

void __cdecl core_set_cpp_CDemonSet_buildMirrorList_FUN_0053afa0(CDemonSet *this_ptr)

{
  CGlass *this_ptr_00;
  int iVar1;
  CBoundingBox3D *pCVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int skip_shadow_test;
  CBoundingBox3D local_48;
  CBoundingBox3D local_30;
  CDemonSet *local_18;
  int local_14;
  
  bVar4 = 0;
  this_ptr->mirror_glass_actor_count = 0;
  local_14 = 0;
  if (0 < this_ptr->actor_count) {
    local_18 = this_ptr;
    do {
      this_ptr_00 = (CGlass *)
                    core_actor_cpp_castToClassHash_FUN_0040c840
                              (local_18->actors[0],g_CGlassClassInfo.name_hash);
      if ((this_ptr_00 != (CGlass *)0x0) && (this_ptr_00->mirror_flag != 0)) {
        core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0((CDemonActor *)this_ptr_00);
        skip_shadow_test = 0;
        (*((this_ptr_00->base).vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr_00,&local_30);
        pCVar2 = &local_30;
        pCVar3 = &local_48;
        for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
          *(float *)pCVar3 = (pCVar2->min).x;
          pCVar2 = (CBoundingBox3D *)((int)pCVar2 + ((uint)bVar4 * -2 + 1) * 4);
          pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
        }
        iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&local_48,skip_shadow_test);
        if (iVar1 != 0) {
          this_ptr->mirror_glass_actors[this_ptr->mirror_glass_actor_count] = this_ptr_00;
          iVar1 = this_ptr->mirror_glass_actor_count + 1;
          this_ptr->mirror_glass_actor_count = iVar1;
          if (99 < iVar1) {
            g_CurrentFilename = "..\\core\\set.cpp";
            g_CurrentLineNumber = 4842;
            core_main_c_displayErrorAndQuit_FUN_004e4330("CDemonSet::buildMirrorList - Too many mirrors");
          }
        }
        engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046d080(g_CDemonRenderer_PTR_005f2afc);
      }
      local_18 = (CDemonSet *)local_18->cameras;
      local_14 = local_14 + 1;
    } while (local_14 < this_ptr->actor_count);
  }
  return;
}
