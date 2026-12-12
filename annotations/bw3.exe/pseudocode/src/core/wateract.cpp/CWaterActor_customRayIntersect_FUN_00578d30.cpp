// Name: core_wateract.cpp_CWaterActor_customRayIntersect_FUN_00578d30
// Address: 00578d30
// Address Range: [[00578d30, 00578fb3]]
// Convention: __cdecl
// Signature: float __cdecl core_wateract_cpp_CWaterActor_customRayIntersect_FUN_00578d30(CWaterActor *this_ptr,CVector3f *ray_origin,CVector3f *ray_direction,CVector3f *out_normal)

#include "nocturne.h"

float __cdecl core_wateract_cpp_CWaterActor_customRayIntersect_FUN_00578d30(CWaterActor *this_ptr,CVector3f *ray_origin,CVector3f *ray_direction,CVector3f *out_normal)

{
  float fVar1;
  int iVar2;
  SMRGLPrimitiveQuad *pSVar3;
  CBoundingBox3D *pCVar4;
  CBoundingBox3D *pCVar5;
  byte bVar6;
  float afStackY_1048 [982];
  CVector3f *ray_origin_00;
  CVector3f *ray_direction_00;
  CVector3f *out_normal_00;
  float fStack_d0;
  CDemonTriangle CStack_c8;
  CBoundingBox3D CStack_90;
  CBoundingBox3D CStack_78;
  CVector3f CStack_60;
  CVector3f CStack_54;
  CVector3f CStack_48;
  CVector3f CStack_3c;
  float fStack_30;
  float afStack_2c [2];
  int iStack_24;
  SWaterVertex *pSStack_1c;
  int iStack_18;
  float fStack_14;
  
  bVar6 = 0;
  out_normal_00 = (CVector3f *)0x0;
  ray_origin_00 = ray_origin;
  ray_direction_00 = ray_direction;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_90);
  pCVar4 = &CStack_90;
  pCVar5 = &CStack_78;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    (pCVar5->min).x = (pCVar4->min).x;
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar6 * -2 + 1) * 4);
    pCVar5 = (CBoundingBox3D *)((int)pCVar5 + ((uint)bVar6 * -2 + 1) * 4);
  }
  fStack_14 = core_box_cpp_CBoundingBox3D_doesRayIntersect_FUN_0041e220
                        (&CStack_78,ray_origin_00,ray_direction_00,out_normal_00);
  if ((0.0 <= fStack_14) && (fStack_14 <= 1.0)) {
    iStack_24 = this_ptr->primitive_count;
    pSVar3 = this_ptr->primitives;
    iStack_18 = 0;
    fStack_d0 = 2.0;
    if (0 < iStack_24) {
      pSStack_1c = this_ptr->vertices;
      do {
        core_dtri_cpp_CDemonTriangle_buildCollision_FUN_00478a50
                  (&CStack_c8,&pSStack_1c[pSVar3->vertices[0].vertex_index].local_position,
                   &pSStack_1c[pSVar3->vertices[1].vertex_index].local_position,
                   &pSStack_1c[pSVar3->vertices[2].vertex_index].local_position);
        fVar1 = core_dtri_cpp_rayTriangleIntersection_FUN_00478ac0
                          (&CStack_c8,ray_origin,ray_direction);
        fStack_14 = fVar1;
        if (((fVar1 < fStack_d0) && (0.0 <= fVar1)) && (fVar1 <= 1.0)) {
          fStack_30 = -CStack_c8.normal.x;
          afStack_2c[0] = -CStack_c8.normal.y;
          afStack_2c[1] = -CStack_c8.normal.z;
          CStack_60.x = -CStack_c8.normal.x;
          *(float *)((int)&CStack_60 + (uint)bVar6 * -8 + 4) = afStack_2c[(uint)bVar6 * -2];
          *(float *)((int)&CStack_60 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
               afStack_2c[(uint)bVar6 * -2 + (uint)bVar6 * -2 + 1];
          fStack_d0 = fVar1;
          if (&CStack_48 != &CStack_60) {
            CStack_48.x = CStack_60.x;
          }
        }
        iStack_18 = iStack_18 + 1;
        pSVar3 = pSVar3 + 1;
      } while (iStack_18 < iStack_24);
    }
    if (fStack_d0 < 1.0) {
      core_actor_cpp_CDemonActor_transformVector_FUN_00408b00(&this_ptr->base,&CStack_48,&CStack_3c)
      ;
      CStack_54.x = CStack_3c.x;
      *(uint *)((int)&CStack_54 + (uint)bVar6 * -8 + 4) =
           *(uint *)((int)&CStack_3c + (uint)bVar6 * -8 + 4);
      *(uint *)((int)&CStack_54 + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8) =
           *(uint *)((int)&CStack_3c + (uint)bVar6 * -8 + (uint)bVar6 * -8 + 8);
      if (&CStack_54 != out_normal) {
        out_normal->x = CStack_54.x;
        out_normal->y = CStack_54.y;
        out_normal->z = CStack_54.z;
      }
    }
    return fStack_d0;
  }
  return 2.0;
}
