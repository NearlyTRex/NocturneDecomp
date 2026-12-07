// Name: core_xform.cpp_transformVector3x3_FUN_005f4eb0
// Address: 005f4eb0
// Address Range: [[005f4eb0, 005f4f04]]
// Convention: __cdecl
// Signature: CVector3f * __cdecl core_xform_cpp_transformVector3x3_FUN_005f4eb0(CMatrix3x4f *matrix,CVector3f *output_vector,CVector3f *input_vector)

#include "nocturne.h"

CVector3f * __cdecl core_xform_cpp_transformVector3x3_FUN_005f4eb0(CMatrix3x4f *matrix,CVector3f *output_vector,CVector3f *input_vector)

{
  output_vector->x =
       input_vector->z * matrix->m[0].y +
       input_vector->x * matrix->m[0].w + input_vector->y * matrix->m[0].x;
  output_vector->y =
       input_vector->z * matrix->m[1].y +
       input_vector->x * matrix->m[1].w + input_vector->y * matrix->m[1].x;
  output_vector->z =
       input_vector->z * matrix->m[2].y +
       input_vector->x * matrix->m[2].w + input_vector->y * matrix->m[2].x;
  return output_vector;
}
