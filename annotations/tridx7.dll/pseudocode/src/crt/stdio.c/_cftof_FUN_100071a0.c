// Name: crt_stdio.c__cftof_FUN_100071a0
// Address: 100071a0
// Address Range: [[100071a0, 10007207]]
// Convention: __cdecl
// Signature: char * __cdecl crt_stdio_c__cftof_FUN_100071a0(double *value,char *buf,int dec)

#include "nocturne.h"

char * __cdecl _cftof(double *value,char *buf,int dec)

{
  size_t unaff_EDI;
  _strflt local_28;
  char local_18 [24];
  
  _fltout2((_CRT_DOUBLE)*value,&local_28,local_18,unaff_EDI);
  _fptostr(buf + (local_28.sign == 0x2d),local_28.decpt + dec,&local_28);
  _cftof2(buf,dec,&local_28.sign,'\0');
  return buf;
}
