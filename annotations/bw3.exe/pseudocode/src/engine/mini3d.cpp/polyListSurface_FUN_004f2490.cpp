// Name: engine_mini3d.cpp_polyListSurface_FUN_004f2490
// Address: 004f2490
// Address Range: [[004f2490, 004f2603]]
// Convention: __cdecl
// Signature: int __cdecl engine_mini3d_cpp_polyListSurface_FUN_004f2490(float *vertices,int vertex_count,ushort *indices,int triangle_count)

#include "nocturne.h"

int __cdecl engine_mini3d_cpp_polyListSurface_FUN_004f2490(float *vertices,int vertex_count,ushort *indices,int triangle_count)

{
  float fVar1;
  float extraout_EAX;
  int extraout_EAX_00;
  float *pfVar2;
  int iVar3;
  uint local_14;
  
  g_RenderedTriangleCount = g_RenderedTriangleCount + triangle_count;
  g_INT_01d76c34 = g_INT_01d76c34 + vertex_count;
  engine_mini3d_cpp_allocVertexList_FUN_004ede40();
  if (10000 < vertex_count) {
    g_CurrentFilename = "..\\engine\\mini3d.cpp";
    g_CurrentLineNumber = 4830;
    core_main_c_displayErrorAndQuit_FUN_004e4330("CMini3D::polyList - Too many verticies : %d",vertex_count);
  }
  iVar3 = 0;
  local_14 = 0;
  fVar1 = (float)g_INT_01d7a694;
  if (g_INT_01d7a694 == 1) {
    pfVar2 = g_FLOAT_PTR_01d76f64;
    if (0 < vertex_count) {
      do {
        iVar3 = iVar3 + 1;
        engine_mini3d_cpp_transformVertexSurface_FUN_004eeb40((CVector3f *)vertices,pfVar2);
        fVar1 = pfVar2[4];
        pfVar2 = pfVar2 + 8;
        local_14 = local_14 | (uint)fVar1;
        vertices = &((CVector3f *)((int)vertices + 0x18))->z;
      } while (iVar3 < vertex_count);
    }
  }
  else {
    pfVar2 = g_FLOAT_PTR_01d76f64;
    if (0 < vertex_count) {
      do {
        iVar3 = iVar3 + 1;
        engine_mini3d_cpp_transformVertexOrtho_FUN_004eec50((CVector3f *)vertices,pfVar2);
        pfVar2 = pfVar2 + 8;
        vertices = &((CVector3f *)((int)vertices + 0x18))->z;
        fVar1 = extraout_EAX;
      } while (iVar3 < vertex_count);
    }
  }
  if (local_14 == 0) {
    iVar3 = 0;
    if (0 < triangle_count) {
      do {
        engine_mini3d_cpp_fillSurfaceTriangle_FUN_004f27a0
                  (g_FLOAT_PTR_01d76f64 + (uint)*indices * 8,
                   g_FLOAT_PTR_01d76f64 + (uint)indices[1] * 8,
                   g_FLOAT_PTR_01d76f64 + (uint)indices[2] * 8);
        iVar3 = iVar3 + 1;
        indices = indices + 3;
        fVar1 = (float)triangle_count;
      } while (iVar3 < triangle_count);
    }
  }
  else {
    iVar3 = 0;
    if (0 < triangle_count) {
      do {
        engine_mini3d_cpp_drawSurfaceTriangle_FUN_004f2a10
                  (g_FLOAT_PTR_01d76f64 + (uint)*indices * 8,
                   g_FLOAT_PTR_01d76f64 + (uint)indices[1] * 8,
                   g_FLOAT_PTR_01d76f64 + (uint)indices[2] * 8);
        iVar3 = iVar3 + 1;
        indices = indices + 3;
      } while (iVar3 < triangle_count);
      return extraout_EAX_00;
    }
  }
  return (int)fVar1;
}
