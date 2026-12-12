// Name: core_inv.cpp_CInventory_getActiveGasMask_FUN_004f9ed0
// Address: 004f9ed0
// Address Range: [[004f9ed0, 004f9eed]]
// Convention: __cdecl
// Signature: CGasMask * __cdecl core_inv_cpp_CInventory_getActiveGasMask_FUN_004f9ed0(CInventory *this_ptr)

#include "nocturne.h"

CGasMask * __cdecl core_inv_cpp_CInventory_getActiveGasMask_FUN_004f9ed0(CInventory *this_ptr)

{
  CGasMask *pCVar1;
  
  pCVar1 = this_ptr->gas_mask_ptr;
  if ((pCVar1 != (CGasMask *)0x0) && (pCVar1->carrier != (CDemonActor *)0x0)) {
    return pCVar1;
  }
  return (CGasMask *)0x0;
}
