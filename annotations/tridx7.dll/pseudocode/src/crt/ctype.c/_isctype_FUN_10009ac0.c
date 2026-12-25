// Name: crt_ctype.c__isctype_FUN_10009ac0
// Address: 10009ac0
// Address Range: [[10009ac0, 10009b50]]
// Convention: __cdecl
// Signature: int __cdecl crt_ctype_c__isctype_FUN_10009ac0(int c,int type)

#include "nocturne.h"

int __cdecl _isctype(int c,int type)

{
  int cch_src;
  BOOL BVar1;
  byte bVar2;
  uint local_6;
  byte local_2;
  
  if (c + 1U < 0x101) {
    return (uint)*(ushort *)(PTR_DAT_10017480 + c * 2) & type;
  }
  bVar2 = (byte)((uint)c >> 8);
  if ((PTR_DAT_10017480[(uint)bVar2 * 2 + 1] & 0x80) == 0) {
    cch_src = 1;
    local_6._0_3_ = CONCAT12((char)c,(WORD)local_6);
    local_6 = (uint)(uint3)local_6;
  }
  else {
    cch_src = 2;
    local_6._0_3_ = CONCAT12(bVar2,(WORD)local_6);
    local_2 = 0;
    local_6 = CONCAT13((char)c,(uint3)local_6);
  }
  BVar1 = _crtGetStringTypeA
                    (1,(LPCSTR)((int)&local_6 + 2),cch_src,(LPWORD)&local_6,0,0);
  if (BVar1 == 0) {
    return 0;
  }
  return local_6 & 0xffff & type;
}
