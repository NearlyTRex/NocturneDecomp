// Name: core_gore.cpp_CBloodSplat_load_FUN_004cdb50
// Address: 004cdb50
// Address Range: [[004cdb50, 004cdbd5]]
// Convention: __cdecl
// Signature: int __cdecl core_gore_cpp_CBloodSplat_load_FUN_004cdb50(CBloodSplat *this_ptr,_FILE *file_handle)

#include "nocturne.h"

int __cdecl core_gore_cpp_CBloodSplat_load_FUN_004cdb50(CBloodSplat *this_ptr,_FILE *file_handle)

{
  int iVar1;
  
  _fscanf(file_handle,"%f,%f,%f,%d\n",&this_ptr->position,&(this_ptr->position).y,
             &(this_ptr->position).z,&this_ptr->area_id);
  _fscanf(file_handle,"%d,%d,%d\n",&this_ptr->is_wall_splat,&this_ptr->blood_type,this_ptr);
  _fscanf(file_handle,"%f,%f,%f\n",&this_ptr->rotation,&(this_ptr->rotation).z,
             &(this_ptr->rotation).y);
  iVar1 = _fscanf(file_handle,"%d,%d,%d,%d,%d,%d,%d\n",&this_ptr->texture_variant,
                     &this_ptr->position_fixed,&(this_ptr->position_fixed).y,
                     &(this_ptr->position_fixed).z,&this_ptr->normal_fixed,
                     &(this_ptr->normal_fixed).y,&(this_ptr->normal_fixed).z);
  return iVar1;
}
