// Name: crt_locale.c__crtGetStringTypeA_FUN_1000bfc0
// Address: 1000bfc0
// Address Range: [[1000bfc0, 1000c0e2]]
// Convention: __cdecl
// Signature: BOOL __cdecl crt_locale_c__crtGetStringTypeA_FUN_1000bfc0(DWORD dw_info_type,LPCSTR lp_src_str,int cch_src,LPWORD lp_char_type,int code_page,LCID lcid)

#include "nocturne.h"

BOOL __cdecl _crtGetStringTypeA(DWORD dw_info_type,LPCSTR lp_src_str,int cch_src,LPWORD lp_char_type,int code_page,LCID lcid)

{
  BOOL BVar1;
  size_t size;
  int cchSrc;
  int iVar2;
  LPCWSTR lpWideCharStr;
  WORD local_2;
  
  iVar2 = DAT_10017910;
  if (DAT_10017910 == 0) {
    BVar1 = GetStringTypeA(0,1,"",1,&local_2);
    if (BVar1 == 0) {
      BVar1 = GetStringTypeW(1,L"",1,&local_2);
      if (BVar1 == 0) {
        return 0;
      }
      iVar2 = 1;
    }
    else {
      iVar2 = 2;
    }
  }
  DAT_10017910 = iVar2;
  if (iVar2 != 2) {
    if (iVar2 == 1) {
      BVar1 = 0;
      lpWideCharStr = (LPCWSTR)0x0;
      if (code_page == 0) {
        code_page = DAT_10017770;
      }
      size = MultiByteToWideChar(code_page,9,lp_src_str,cch_src,(LPWSTR)0x0,0);
      iVar2 = BVar1;
      if (((size != 0) &&
          (lpWideCharStr = calloc(2,size), lpWideCharStr != (LPCWSTR)0x0))
         && (cchSrc = MultiByteToWideChar(code_page,1,lp_src_str,cch_src,lpWideCharStr,size),
            cchSrc != 0)) {
        iVar2 = GetStringTypeW(dw_info_type,lpWideCharStr,cchSrc,lp_char_type);
      }
      free(lpWideCharStr);
    }
    return iVar2;
  }
  if (lcid == 0) {
    lcid = DAT_10017760;
  }
  BVar1 = GetStringTypeA(lcid,dw_info_type,lp_src_str,cch_src,lp_char_type);
  return BVar1;
}
