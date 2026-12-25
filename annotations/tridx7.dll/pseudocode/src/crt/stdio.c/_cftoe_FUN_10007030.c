// Name: crt_stdio.c__cftoe_FUN_10007030
// Address: 10007030
// Address Range: [[10007030, 100070a6]]
// Convention: __cdecl
// Signature: char * __cdecl crt_stdio_c__cftoe_FUN_10007030(double *value,char *buf,int dec,int caps)

#include "nocturne.h"

char * __cdecl _cftoe(double *value,char *buf,int dec,int caps)

{
  size_t unaff_EDI;
  _strflt local_28;
  char local_18 [24];
  
  _fltout2((_CRT_DOUBLE)*value,&local_28,local_18,unaff_EDI);
  _fptostr
            (buf + (uint)(0 < dec) + (uint)(local_28.sign == 0x2d),dec + 1,&local_28);
  _cftoe2(buf,dec,caps,&local_28.sign,'\0');
  return buf;
}
