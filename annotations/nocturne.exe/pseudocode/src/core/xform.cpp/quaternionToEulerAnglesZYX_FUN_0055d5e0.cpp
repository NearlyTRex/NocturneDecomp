// Name: core_xform.cpp_quaternionToEulerAnglesZYX_FUN_0055d5e0
// Address: 0055d5e0
// Address Range: [[0055d5e0, 0055d60e]]
// Convention: __cdecl
// Signature: CVector3f * __cdecl core_xform_cpp_quaternionToEulerAnglesZYX_FUN_0055d5e0(CVector3f *euler_out,CQuaternion4f *quat_in)

#include "nocturne.h"

CVector3f * __cdecl core_xform_cpp_quaternionToEulerAnglesZYX_FUN_0055d5e0(CVector3f *euler_out,CQuaternion4f *quat_in)

{
  CMatrix3x4f CStack_34;
  
  core_xform_cpp_quaternionToMatrix3x3_FUN_0055cd70(&CStack_34,quat_in);
  core_xform_cpp_matrixToEulerAnglesZYX_FUN_0055b6c0(&CStack_34,euler_out);
  return euler_out;
}
