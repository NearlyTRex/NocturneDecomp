// Name: core_game.cpp_CGame_freeCursorBitmaps_FUN_004c49f0
// Address: 004c49f0
// Address Range: [[004c49f0, 004c4a0f]]
// Convention: __cdecl
// Signature: void __cdecl core_game_cpp_CGame_freeCursorBitmaps_FUN_004c49f0(CGame *this_ptr)

#include "nocturne.h"

void __cdecl core_game_cpp_CGame_freeCursorBitmaps_FUN_004c49f0(CGame *this_ptr)

{
  CAlphaBitmap *this_ptr_00;
  
  this_ptr_00 = CAlphaBitmap_ARRAY_01d22b4c;
  do {
    engine_alphabit_cpp_CAlphaBitmap_free_FUN_0040d400(this_ptr_00);
    this_ptr_00 = this_ptr_00 + 1;
  } while (this_ptr_00 != (CAlphaBitmap *)g_INT_ARRAY_01d22bec);
  return;
}
