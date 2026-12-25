// Name: core_gore.cpp_CBloodSplat_save_FUN_004cdbe0
// Address: 004cdbe0
// Address Range: [[004cdbe0, 004cdc89]]
// Convention: __cdecl
// Signature: int __cdecl core_gore_cpp_CBloodSplat_save_FUN_004cdbe0(CBloodSplat *this_ptr,_FILE *file_handle)

#include "nocturne.h"

int __cdecl core_gore_cpp_CBloodSplat_save_FUN_004cdbe0(CBloodSplat *this_ptr,_FILE *file_handle)

{
  double dVar1;
  double dVar2;
  double dVar3;
  int iVar4;
  
  dVar1 = (double)(this_ptr->position).z;
  dVar2 = (double)(this_ptr->position).y;
  dVar3 = (double)(this_ptr->position).x;
  _fprintf(file_handle,"%f,%f,%f,%d\n",SUB84(__BITCAST_UINT64(dVar3),0),(int)((ulonglong)dVar3 >> 0x20),
             SUB84(__BITCAST_UINT64(dVar2),0),(int)((ulonglong)dVar2 >> 0x20),SUB84(__BITCAST_UINT64(dVar1),0),
             (int)((ulonglong)dVar1 >> 0x20),this_ptr->area_id);
  _fprintf(file_handle,"%d,%d,%d\n",this_ptr->is_wall_splat,this_ptr->blood_type,
             this_ptr->expired);
  dVar1 = (double)(this_ptr->rotation).y;
  dVar2 = (double)(this_ptr->rotation).z;
  dVar3 = (double)(this_ptr->rotation).x;
  _fprintf(file_handle,"%f,%f,%f\n",SUB84(__BITCAST_UINT64(dVar3),0),(int)((ulonglong)dVar3 >> 0x20),
             SUB84(__BITCAST_UINT64(dVar2),0),(int)((ulonglong)dVar2 >> 0x20),SUB84(__BITCAST_UINT64(dVar1),0),
             (int)((ulonglong)dVar1 >> 0x20));
  iVar4 = _fprintf(file_handle,"%d,%d,%d,%d,%d,%d,%d\n",this_ptr->texture_variant,
                     (this_ptr->position_fixed).x,(this_ptr->position_fixed).y,
                     (this_ptr->position_fixed).z,(this_ptr->normal_fixed).x,
                     (this_ptr->normal_fixed).y,(this_ptr->normal_fixed).z);
  return iVar4;
}
