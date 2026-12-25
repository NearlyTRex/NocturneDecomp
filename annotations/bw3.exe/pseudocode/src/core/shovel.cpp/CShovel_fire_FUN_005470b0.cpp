// Name: core_shovel.cpp_CShovel_fire_FUN_005470b0
// Address: 005470b0
// Address Range: [[005470b0, 005470cb]]
// Convention: __cdecl
// Signature: int __cdecl core_shovel_cpp_CShovel_fire_FUN_005470b0(CShovel *this_ptr)

#include "nocturne.h"

int __cdecl core_shovel_cpp_CShovel_fire_FUN_005470b0(CShovel *this_ptr)

{
  engine_console_cpp_CConsole_printf_FUN_00441ff0
            (g_CConsolePtr,"Warning: called fire() for melee weapon %s\n",this_ptr);
  return 0;
}
