// Name: core_charactr.cpp_CCharacter_needsPhysicsUpdate_FUN_0042e120
// Address: 0042e120
// Address Range: [[0042e120, 0042e15b]]
// Convention: __cdecl
// Signature: int __cdecl core_charactr_cpp_CCharacter_needsPhysicsUpdate_FUN_0042e120(CCharacter *this_ptr)

#include "nocturne.h"

int __cdecl core_charactr_cpp_CCharacter_needsPhysicsUpdate_FUN_0042e120(CCharacter *this_ptr)

{
  int iVar1;
  
  if ((((this_ptr->base).standing_platform == (CPlatform *)0x0) &&
      ((this_ptr->base).location.position.y == this_ptr->closest_distance_threshold)) &&
     (this_ptr->is_on_ground != 0)) {
    iVar1 = (*((this_ptr->base).vtable._ub)->isInMotion)(&this_ptr->base);
    if (iVar1 == 0) {
      return 0;
    }
  }
  return 1;
}
