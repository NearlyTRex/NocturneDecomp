// Name: core_bodypart.cpp_CBodyPart_ctor_FUN_004156e0
// Address: 004156e0
// Address Range: [[004156e0, 004157f6]]
// Convention: __cdecl
// Signature: CBodyPart * __cdecl core_bodypart_cpp_CBodyPart_ctor_FUN_004156e0(CBodyPart *this_ptr)

#include "nocturne.h"

CBodyPart * __cdecl core_bodypart_cpp_CBodyPart_ctor_FUN_004156e0(CBodyPart *this_ptr)

{
  CDemonActor *pCVar1;
  void *pvVar2;
  CBox *pCVar3;
  
  pCVar1 = core_actor_cpp_CDemonActor_ctor_FUN_00408790(&this_ptr->base);
  pvVar2 = __arrinit
                     (&pCVar1[1].previous_transform_state.orientation,3,&g_SBodyPartModelTypeInfo);
  pvVar2 = __arrinit
                     ((void *)((int)pvVar2 + 0x4c0),2,&g_SBodyPartFireTypeInfo);
  pCVar3 = core_box_cpp_CBox_ctor_FUN_005b1bc0((CBox *)((int)pvVar2 + 0x834));
  pCVar3[-7].is_valid = (int)&g_CBodyPartVTable;
  pCVar3[1].position.x = 0.0;
  pCVar3[-6].rotation_matrix.m[0].x = 0.0;
  pCVar3[-6].rotation_matrix.m[0].y = 0.0;
  pCVar3[-6].rotation_matrix.m[0].z = 0.0;
  pCVar3[-6].rotation_matrix.m[1].x = 0.0;
  pCVar3[-6].rotation_matrix.m[1].y = 0.0;
  pCVar3[-6].rotation_matrix.m[1].z = 0.0;
  pCVar3[-6].rotation_matrix.m[2].x = 0.0;
  pCVar3[-7].ground_height = 0.0;
  pCVar3[-6].scrape_points[2].transformed_position.y = 0.0;
  pCVar3[-6].scrape_points[2].transformed_position.x =
       pCVar3[-6].scrape_points[2].transformed_position.y;
  pCVar3[-6].scrape_points[2].local_position.z = pCVar3[-6].scrape_points[2].transformed_position.x;
  pCVar3[-4].scrape_points[2].previous_position.y = 0.0;
  pCVar3[-6].scrape_points[2].transformed_position.z = 0.0;
  pCVar3[-1].scrape_points[7].raytrace_normal.y = 5.0;
  pCVar3[-1].scrape_points[7].raytrace_normal.x = 0.0;
  pCVar3[-1].scrape_points[7].raytrace_normal.z = 9.18341e-41;
  pCVar3[1].position.y = 0.0;
  pCVar3[-1].is_valid = 0;
  pCVar3[-1].ground_height = 0.0;
  return (CBodyPart *)&pCVar3[-8].scrape_points[6].transformed_position.z;
}
