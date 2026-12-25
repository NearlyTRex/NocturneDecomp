// Name: core_shovel.cpp_CShovel_fire_FUN_00562490
// Address: 00562490
// Address Range: [[00562490, 005624ab]]
// Convention: __cdecl
// Signature: int __cdecl core_shovel_cpp_CShovel_fire_FUN_00562490(CShovel *this_ptr)

#include "nocturne.h"

int __cdecl core_shovel_cpp_CShovel_fire_FUN_00562490(CShovel *this_ptr)

{
  engine_console_cpp_CConsole_printf_FUN_00445430
            (g_CConsolePtr,"Warning: called fire() for melee weapon %s\n",this_ptr);
  return 0;
}
