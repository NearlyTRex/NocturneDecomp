// Name: core_charactr.cpp_CCharacter_hasNoDoorTarget_FUN_00428af0
// Address: 00428af0
// Address Range: [[00428af0, 00428b03]]
// Convention: __cdecl
// Signature: int __cdecl core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00428af0(CCharacter *this_ptr)

#include "nocturne.h"

int __cdecl core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00428af0(CCharacter *this_ptr)

{
  return (uint)(this_ptr->door_target == (CDoor *)0x0);
}
