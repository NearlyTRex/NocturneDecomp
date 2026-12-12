// Name: core_weapon.cpp_CWeapon_ctor_FUN_0057ad70
// Address: 0057ad70
// Address Range: [[0057ad70, 0057aec5]]
// Convention: __cdecl
// Signature: CWeapon * __cdecl core_weapon_cpp_CWeapon_ctor_FUN_0057ad70(CWeapon *this_ptr)

#include "nocturne.h"

CWeapon * __cdecl core_weapon_cpp_CWeapon_ctor_FUN_0057ad70(CWeapon *this_ptr)

{
  CDemonActor *pCVar1;
  CKeyFramedModelInstance *pCVar2;
  CBox *pCVar3;
  
  pCVar1 = core_actor_cpp_CDemonActor_ctor_FUN_00408600(&this_ptr->base);
  pCVar2 = core_dmodel_cpp_CKeyFramedModelInstance_ctor_FUN_00462500
                     ((CKeyFramedModelInstance *)(pCVar1 + 1));
  pCVar3 = core_box_cpp_CBox_ctor_FUN_0041ad40((CBox *)(pCVar2[1].part_visibility_flags + 0xd));
  pCVar3[-1].extents.y = (float)&g_CWeaponVTable;
  pCVar3[1].position.x = 5.0;
  pCVar3[-1].is_valid = 0;
  pCVar3[-1].scrape_points[7].local_position.z = 0.0;
  pCVar3[-1].ground_height = 0.0;
  pCVar3[1].position.y = 2.8026e-44;
  pCVar3[1].position.z = 0.0;
  pCVar3[-1].linear_velocity_local.z = 1.4013e-45;
  pCVar3[-1].scrape_points[7].transformed_position.x = 0.0;
  pCVar3[-1].scrape_points[7].transformed_position.y = 0.0;
  pCVar3[-1].scrape_points[7].transformed_position.z = 0.0;
  pCVar3[-1].scrape_points[7].previous_position.x = 0.0;
  pCVar3[-1].scrape_points[7].previous_position.y = 200.0;
  pCVar3[-1].scrape_points[7].previous_position.z = 0.0;
  pCVar3[-1].scrape_points[7].raytrace_intersection = 1.4013e-45;
  pCVar3[-1].scrape_points[7].raytrace_normal.x = 3.57331e-43;
  pCVar3[-1].scrape_points[7].raytrace_normal.y = 0.0;
  pCVar3[-1].scrape_points[7].raytrace_normal.z = 0.0;
  core_dmodel_cpp_CKeyFramedModelInstance_setModelName_FUN_004625f0
            ((CKeyFramedModelInstance *)&pCVar3[-1].extents.z,"gat.kfm");
  pCVar3[1].rotation_matrix.m[0].y = 0.0;
  pCVar3[1].rotation_matrix.m[0].z = 0.0;
  pCVar3[1].orientation.x = 0.0;
  pCVar3[1].rotation_matrix.m[1].y = 1.4013e-45;
  pCVar3[1].rotation_matrix.m[1].x = 9.18355e-41;
  pCVar3[1].orientation.y = 0.0;
  pCVar3[1].rotation_matrix.m[0].x = 1.4013e-45;
  pCVar3[1].rotation_matrix.m[1].z = 0.0;
  pCVar3[1].orientation.z = 1.4013e-45;
  return (CWeapon *)&pCVar3[-2].scrape_points[4].raytrace_normal.y;
}
