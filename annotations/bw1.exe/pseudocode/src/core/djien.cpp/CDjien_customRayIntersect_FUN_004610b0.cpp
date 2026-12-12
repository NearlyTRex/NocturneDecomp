// Name: core_djien.cpp_CDjien_customRayIntersect_FUN_004610b0
// Address: 004610b0
// Address Range: [[004610b0, 004613a7]]
// Convention: __cdecl
// Signature: float __cdecl core_djien_cpp_CDjien_customRayIntersect_FUN_004610b0(CDjien *this_ptr,CVector3f *ray_origin,CVector3f *ray_direction,CVector3f *out_normal)

#include "nocturne.h"

float __cdecl core_djien_cpp_CDjien_customRayIntersect_FUN_004610b0(CDjien *this_ptr,CVector3f *ray_origin,CVector3f *ray_direction,CVector3f *out_normal)

{
  float fVar1;
  float fVar2;
  int iVar3;
  int iVar4;
  CVector3f *pCVar5;
  CBoundingBox3D *pCVar6;
  float *pfVar7;
  CBoundingBox3D *pCVar8;
  byte bVar9;
  float afStackY_1044 [959];
  CVector3f *ray_direction_00;
  CVector3f *out_normal_00;
  CVector3f aCStack_12c [10];
  float afStack_b4 [10];
  CBoundingBox3D CStack_8c;
  CBoundingBox3D CStack_74;
  float fStack_5c;
  float afStack_58 [4];
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_34;
  float fStack_2c;
  int iStack_28;
  float fStack_24;
  float fStack_20;
  int iStack_1c;
  float fStack_18;
  
  bVar9 = 0;
  out_normal_00 = (CVector3f *)0x0;
  pCVar5 = ray_origin;
  ray_direction_00 = ray_direction;
  (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&CStack_8c);
  pCVar6 = &CStack_8c;
  pCVar8 = &CStack_74;
  for (iVar3 = 6; iVar3 != 0; iVar3 = iVar3 + -1) {
    (pCVar8->min).x = (pCVar6->min).x;
    pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar9 * -2 + 1) * 4);
    pCVar8 = (CBoundingBox3D *)((int)pCVar8 + ((uint)bVar9 * -2 + 1) * 4);
  }
  fStack_18 = core_box_cpp_CBoundingBox3D_doesRayIntersect_FUN_00420ee0
                        (&CStack_74,pCVar5,ray_direction_00,out_normal_00);
  if ((0.0 <= fStack_18) && (fStack_18 <= 1.0)) {
    __arrinit(aCStack_12c,10,&g_CVectorTypeInfo);
    iVar3 = core_djien_cpp_CDjien_getSackTargetPoints_FUN_004615b0
                      (this_ptr,aCStack_12c,(int *)afStack_b4);
    iStack_28 = -1;
    pfVar7 = (float *)((int)ray_direction + (uint)bVar9 * -8 + 4);
    fStack_5c = ray_direction->x;
    afStack_58[(uint)bVar9 * -2] = *pfVar7;
    afStack_58[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] = pfVar7[(uint)bVar9 * -2 + 1];
    iStack_1c = iVar3;
    fStack_2c = 1e+06;
    fStack_34 = SQRT(afStack_58[1] * afStack_58[1] +
                     fStack_5c * fStack_5c + afStack_58[0] * afStack_58[0]);
    if (fStack_34 <= 0.0) {
      afStack_58[0] = 0.0;
      fStack_5c = 0.0;
      afStack_58[1] = 0.0;
    }
    else {
      fStack_34 = 1.0 / fStack_34;
      fStack_5c = fStack_5c * fStack_34;
      afStack_58[0] = afStack_58[0] * fStack_34;
      afStack_58[1] = afStack_58[1] * fStack_34;
    }
    iVar4 = 0;
    if (0 < iVar3) {
      pCVar5 = aCStack_12c;
      do {
        fStack_44 = pCVar5->x - ray_origin->x;
        fStack_40 = pCVar5->y - ray_origin->y;
        fStack_3c = pCVar5->z - ray_origin->z;
        afStack_58[2] = fStack_44;
        afStack_58[(uint)bVar9 * -2 + 3] = afStack_58[(uint)bVar9 * -2 + 6];
        afStack_58[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 4] =
             afStack_58[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 7];
        fStack_24 = afStack_58[3] * afStack_58[3];
        fStack_20 = fStack_48 * fStack_48;
        fVar1 = fStack_48 * afStack_58[1] +
                afStack_58[2] * fStack_5c + afStack_58[3] * afStack_58[0];
        fVar2 = afStack_58[2] * afStack_58[2] + afStack_58[3] * afStack_58[3] +
                fStack_48 * fStack_48;
        if (0.0 < 4.0f - (fVar2 - fVar1 * fVar1)) {
          iStack_28 = iVar4;
          fStack_2c = SQRT(fVar2);
        }
        iVar4 = iVar4 + 1;
        pCVar5 = pCVar5 + 1;
      } while (iVar4 < iStack_1c);
    }
    if (iStack_28 != -1) {
      out_normal[1].x = afStack_b4[iStack_28];
      out_normal->z = 0.0;
      out_normal->y = out_normal->z;
      out_normal->x = out_normal->y;
      return fStack_2c /
             SQRT(ray_direction->z * ray_direction->z +
                  ray_direction->x * ray_direction->x + ray_direction->y * ray_direction->y);
    }
  }
  return 2.0;
}
