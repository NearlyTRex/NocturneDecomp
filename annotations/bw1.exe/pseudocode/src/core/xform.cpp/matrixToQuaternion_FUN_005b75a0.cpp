// Name: core_xform.cpp_matrixToQuaternion_FUN_005b75a0
// Address: 005b75a0
// Address Range: [[005b75a0, 005b7749]]
// Convention: __stack_esi
// Signature: CQuaternion4f * __stack_esi core_xform_cpp_matrixToQuaternion_FUN_005b75a0(CMatrix3x4f *matrix_in,CQuaternion4f *quat_out)

#include "nocturne.h"

CQuaternion4f * __stack_esi core_xform_cpp_matrixToQuaternion_FUN_005b75a0(CMatrix3x4f *matrix_in,CQuaternion4f *quat_out)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float local_30;
  float local_2c;
  
  fVar1 = matrix_in->m[0].w + matrix_in->m[1].x;
  fVar2 = fVar1 + matrix_in->m[2].y;
  if (0.0 < fVar2) {
    local_30 = SQRT(fVar2 + 1.0);
    fVar1 = 0.5f / local_30;
    local_30 = local_30 * 0.5f;
    local_2c = (matrix_in->m[2].x - matrix_in->m[1].y) * fVar1;
    fVar2 = (matrix_in->m[0].y - matrix_in->m[2].w) * fVar1;
    fVar1 = (matrix_in->m[1].w - matrix_in->m[0].x) * fVar1;
LAB_005b762a:
    quat_out->w = local_30;
    quat_out->x = local_2c;
    quat_out->y = fVar2;
    quat_out->z = fVar1;
    return quat_out;
  }
  if (matrix_in->m[0].w <= matrix_in->m[1].x) {
    if (matrix_in->m[2].y < matrix_in->m[1].x) {
      fVar5 = SQRT((matrix_in->m[1].x - (matrix_in->m[2].y + matrix_in->m[0].w)) + 1.0);
      fVar6 = 0.5f / fVar5;
      fVar5 = fVar5 * 0.5f;
      fVar1 = matrix_in->m[0].x;
      fVar2 = matrix_in->m[2].x;
      fVar3 = matrix_in->m[1].y;
      fVar4 = matrix_in->m[1].w;
      quat_out->w = (matrix_in->m[0].y - matrix_in->m[2].w) * fVar6;
      quat_out->x = (fVar1 + fVar4) * fVar6;
      quat_out->y = fVar5;
      quat_out->z = (fVar2 + fVar3) * fVar6;
      return quat_out;
    }
  }
  else if (matrix_in->m[2].y < matrix_in->m[0].w) {
    local_2c = SQRT((matrix_in->m[0].w - (matrix_in->m[1].x + matrix_in->m[2].y)) + 1.0);
    fVar1 = 0.5f / local_2c;
    local_2c = local_2c * 0.5f;
    local_30 = (matrix_in->m[2].x - matrix_in->m[1].y) * fVar1;
    fVar2 = (matrix_in->m[1].w + matrix_in->m[0].x) * fVar1;
    fVar1 = (matrix_in->m[2].w + matrix_in->m[0].y) * fVar1;
    goto LAB_005b762a;
  }
  fVar5 = SQRT((matrix_in->m[2].y - fVar1) + 1.0);
  fVar6 = 0.5f / fVar5;
  fVar5 = fVar5 * 0.5f;
  fVar1 = matrix_in->m[1].y;
  fVar2 = matrix_in->m[0].y;
  fVar3 = matrix_in->m[2].w;
  fVar4 = matrix_in->m[2].x;
  quat_out->w = (matrix_in->m[1].w - matrix_in->m[0].x) * fVar6;
  quat_out->x = (fVar2 + fVar3) * fVar6;
  quat_out->y = (fVar1 + fVar4) * fVar6;
  quat_out->z = fVar5;
  return quat_out;
}
