// Name: core_mattnntt.cpp_CMattanntote_dtor_FUN_00593ca0
// Address: 00593ca0
// Address Range: [[00593ca0, 00593d34]]
// Convention: __cdecl
// Signature: CMattanntote * __cdecl core_mattnntt_cpp_CMattanntote_dtor_FUN_00593ca0(CMattanntote *this_ptr,uint flags)

#include "nocturne.h"

CMattanntote * __cdecl core_mattnntt_cpp_CMattanntote_dtor_FUN_00593ca0(CMattanntote *this_ptr,uint flags)

{
  CFlame *pCVar1;
  CClothList *pCVar2;
  CDeformableModelInstance *pCVar3;
  CMattanntote *ptr;
  void *ptr_00;
  
  if ((flags & 4) != 0) {
    ptr_00 = __vec_delete(this_ptr,&g_CMattanntoteTypeInfo);
    free(ptr_00);
    return this_ptr;
  }
  pCVar1 = core_firestff_cpp_CFlame_arrdtor12_FUN_004a5930(this_ptr->flames,0);
  pCVar1 = core_armour_cpp_CFlame_arrdtor50_FUN_00410370
                     ((CFlame *)(pCVar1[-0x3a].base.create_event + 0x54),0);
  pCVar2 = core_cloth_cpp_CClothList_dtor_FUN_0043f900
                     ((CClothList *)((int)&pCVar1[-4].base.previous_transform_state.orientation + 4)
                      ,0);
  pCVar3 = core_skeleton_cpp_CDeformableModelInstance_dtor_FUN_0054bf80
                     ((CDeformableModelInstance *)(pCVar2[-0x1b].filenames[7] + 8),0);
  ptr = (CMattanntote *)
        core_actor_cpp_CDemonActor_dtor_FUN_00408770
                  ((CDemonActor *)(pCVar3[-1].part_data.texture_set_indices + 7),1);
  if ((flags & 2) == 0) {
    return ptr;
  }
  debugFreeChecked(ptr);
  return ptr;
}
