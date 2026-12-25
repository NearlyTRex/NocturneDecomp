// Name: core_shovel.cpp_CShovel_fire_FUN_0053fea0
// Address: 0053fea0
// Address Range: [[0053fea0, 0053febb]]
// Convention: __cdecl
// Signature: int __cdecl core_shovel_cpp_CShovel_fire_FUN_0053fea0(CShovel *this_ptr)

#include "nocturne.h"

int __cdecl core_shovel_cpp_CShovel_fire_FUN_0053fea0(CShovel *this_ptr)

{
  engine_console_cpp_CConsole_printf_FUN_00436710
            (g_CConsolePtr,"Warning: called fire() for melee weapon %s\n",this_ptr);
  return 0;
}
