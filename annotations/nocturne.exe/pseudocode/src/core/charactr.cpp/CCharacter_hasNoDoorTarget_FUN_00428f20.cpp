// Name: core_charactr.cpp_CCharacter_hasNoDoorTarget_FUN_00428f20
// Address: 00428f20
// Address Range: [[00428f20, 00428f33]]
// Convention: __cdecl
// Signature: int __cdecl core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00428f20(CCharacter *this_ptr)

#include "nocturne.h"

int __cdecl core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00428f20(CCharacter *this_ptr)

{
  return (uint)(this_ptr->door_target == (CDoor *)0x0);
}
