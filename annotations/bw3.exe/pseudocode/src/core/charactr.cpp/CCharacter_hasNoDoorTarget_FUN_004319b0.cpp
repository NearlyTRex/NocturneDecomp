// Name: core_charactr.cpp_CCharacter_hasNoDoorTarget_FUN_004319b0
// Address: 004319b0
// Address Range: [[004319b0, 004319c3]]
// Convention: __cdecl
// Signature: int __cdecl core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_004319b0(CCharacter *this_ptr)

#include "nocturne.h"

int __cdecl core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_004319b0(CCharacter *this_ptr)

{
  return (uint)(this_ptr->door_target == (CDoor *)0x0);
}
