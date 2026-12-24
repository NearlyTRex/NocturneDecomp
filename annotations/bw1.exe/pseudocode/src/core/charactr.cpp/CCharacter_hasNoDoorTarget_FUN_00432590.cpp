// Name: core_charactr.cpp_CCharacter_hasNoDoorTarget_FUN_00432590
// Address: 00432590
// Address Range: [[00432590, 004325a3]]
// Convention: __cdecl
// Signature: int __cdecl core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590(CCharacter *this_ptr)

#include "nocturne.h"

int __cdecl core_charactr_cpp_CCharacter_hasNoDoorTarget_FUN_00432590(CCharacter *this_ptr)

{
  return (uint)(this_ptr->door_target == (CDoor *)0x0);
}
