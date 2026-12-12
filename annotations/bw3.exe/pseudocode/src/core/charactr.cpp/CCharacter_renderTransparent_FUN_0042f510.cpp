// Name: core_charactr.cpp_CCharacter_renderTransparent_FUN_0042f510
// Address: 0042f510
// Address Range: [[0042f510, 0042f6ef]]
// Convention: __cdecl
// Signature: int __cdecl core_charactr_cpp_CCharacter_renderTransparent_FUN_0042f510(CCharacter *this_ptr)

#include "nocturne.h"

int __cdecl core_charactr_cpp_CCharacter_renderTransparent_FUN_0042f510(CCharacter *this_ptr)

{
  bool bVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  CBoundingBox3D *pCVar4;
  byte bVar5;
  float10 fVar6;
  float10 fVar7;
  int skip_shadow_test;
  CBoundingBox3D local_74;
  CBoundingBox3D local_5c;
  CVector3f local_44;
  CVector3f local_38;
  float local_2c;
  float local_28;
  float local_24;
  float local_18;
  float local_14;
  
  bVar5 = 0;
  if ((g_BYTE_007e2b30 & 1) == 0) {
    g_BYTE_007e2b30 = g_BYTE_007e2b30 | 1;
  }
  bVar1 = false;
  if ((this_ptr->is_spectral != 0) && (this_ptr->smoke_occluded == 0)) {
    fVar6 = (float10)g_FLOAT_007e2cb0 + (float10)0.5f;
    g_FLOAT_007e2cb0 = (float)fVar6;
    fVar7 = (float10)fsin(fVar6);
    fVar6 = (float10)fcos(fVar6);
    local_44.y = 3.0;
    local_14 = (float)fVar7;
    local_18 = (float)fVar6;
    local_38.x = local_14 + (this_ptr->base).location.position.x;
    local_38.z = local_18 + (this_ptr->base).location.position.z;
    local_38.y = (this_ptr->base).location.position.y + 3.0f;
    local_44.x = local_14;
    local_44.z = local_18;
    if (&local_44 != &local_38) {
      local_44.x = local_38.x;
      local_44.y = local_38.y;
      local_44.z = local_38.z;
    }
    local_2c = local_38.x;
    local_28 = local_38.y;
    local_24 = local_38.z;
    core_dglobe_cpp_CDemonGlobe_setPosition_FUN_0045aae0(&g_CDemonGlobe_007e2af0,&local_44);
    g_CDemonGlobe_007e2af0.intensity_multiplier = 45000;
    g_CDemonGlobe_007e2af0.intensity.bytes[0] = '+';
    core_dglobe_cpp_CDemonGlobe_precomputeAttenuation_FUN_0045ab30(&g_CDemonGlobe_007e2af0,3.0);
    g_CDemonGlobe_007e2af0.corona_mode = 0;
    bVar1 = true;
    core_set_cpp_CDemonSet_addCoronaGlobe_FUN_005372f0(g_CDemonSetPtr,&g_CDemonGlobe_007e2af0);
  }
  core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0(&this_ptr->base);
  skip_shadow_test = 0;
  (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&local_74);
  pCVar3 = &local_74;
  pCVar4 = &local_5c;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    (pCVar4->min).x = *(float *)pCVar3;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pCVar4 = (CBoundingBox3D *)((int)pCVar4 + ((uint)bVar5 * -2 + 1) * 4);
  }
  iVar2 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&local_5c,skip_shadow_test);
  if (iVar2 != 0) {
    this_ptr->was_rendered_opaque = 1;
    core_charactr_cpp_CCharacter_renderCharacter_FUN_0042d8e0(this_ptr);
  }
  core_actor_cpp_CDemonActor_restoreRenderState_FUN_00408830(&this_ptr->base);
  if (bVar1) {
    core_set_cpp_CDemonSet_removeCoronaGlobe_FUN_00537320(g_CDemonSetPtr,&g_CDemonGlobe_007e2af0);
  }
  if ((0 < this_ptr->fire_count) && (this_ptr->was_rendered_opaque != 0)) {
    core_charactr_cpp_CCharacter_renderFlames_FUN_0042f6f0(this_ptr);
    return this_ptr->was_rendered_opaque;
  }
  return this_ptr->was_rendered_opaque;
}
