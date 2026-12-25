// Name: core_game.cpp_CGame_freeCursorBitmaps_FUN_004dc180
// Address: 004dc180
// Address Range: [[004dc180, 004dc19f]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_CGame_freeCursorBitmaps_FUN_004dc180(CGame *this_ptr)

#include "nocturne.h"

void __cdecl core_game_cpp_CGame_freeCursorBitmaps_FUN_004dc180(CGame *this_ptr)

{
  CAlphaBitmap *this_ptr_00;
  
  this_ptr_00 = CAlphaBitmap_ARRAY_01cd0b44;
  do {
    engine_alphabit_cpp_CAlphaBitmap_free_FUN_0040d1c0(this_ptr_00);
    this_ptr_00 = this_ptr_00 + 1;
  } while (this_ptr_00 != (CAlphaBitmap *)g_INT_ARRAY_01cd0be4);
  return;
}
