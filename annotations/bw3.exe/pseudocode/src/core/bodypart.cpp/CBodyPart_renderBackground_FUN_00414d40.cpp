// Name: core_bodypart.cpp_CBodyPart_renderBackground_FUN_00414d40
// Address: 00414d40
// Address Range: [[00414d40, 00414e89]]
// Convention: __cdecl
// Signature: void __cdecl core_bodypart_cpp_CBodyPart_renderBackground_FUN_00414d40(CBodyPart *this_ptr,int layer_flag)

#include "nocturne.h"

void __cdecl core_bodypart_cpp_CBodyPart_renderBackground_FUN_00414d40(CBodyPart *this_ptr,int layer_flag)

{
  CConsole *this_ptr_00;
  int iVar1;
  uint *puVar2;
  CBoundingBox3D *pCVar3;
  byte bVar4;
  int iVar5;
  CBoundingBox3D CStack_34;
  uint auStack_1c [5];
  
  bVar4 = 0;
  if (this_ptr->render_disabled == 0) {
    if (this_ptr->render_in_background == 0) {
      if ((((layer_flag != 0) && (this_ptr->carried_by_actor == (CDemonActor *)0x0)) &&
          ((this_ptr->physics_box).is_valid == 0)) &&
         (iVar1 = (*((this_ptr->base).vtable._ub)->getAllowedMeleeAttackTypes)(&this_ptr->base),
         this_ptr_00 = g_CConsolePtr, iVar1 == 0)) {
        this_ptr->render_in_background = 1;
        engine_console_cpp_CConsole_printf_FUN_00441ff0
                  (this_ptr_00,"%s going into background\n",this_ptr);
      }
      if (this_ptr->render_in_background == 0) {
        return;
      }
    }
    if ((this_ptr->render_in_background != 1) || ((this_ptr->physics_box).is_valid == 0)) {
      this_ptr->render_in_background = 2;
      core_actor_cpp_CDemonActor_setupRenderState_FUN_004087f0(&this_ptr->base);
      iVar5 = 0;
      g_CDemonSetPtr->disable_directional_lighting = this_ptr->dont_use_normals;
      (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,(CBoundingBox3D *)auStack_1c)
      ;
      puVar2 = auStack_1c;
      pCVar3 = &CStack_34;
      for (iVar1 = 6; iVar1 != 0; iVar1 = iVar1 + -1) {
        *(uint *)pCVar3 = *puVar2;
        puVar2 = puVar2 + (uint)bVar4 * -2 + 1;
        pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar4 * -2 + 1) * 4);
      }
      iVar1 = core_box_cpp_CBoundingBox3D_isVisible_FUN_0041daf0(&CStack_34,iVar5);
      if ((iVar1 != 0) &&
         ((this_ptr->transparent_geometry_flag == 0 ||
          (iVar5 = engine_drender_cpp_CDemonRenderer_isShadowPass_FUN_0046d540
                             (g_CDemonRenderer_PTR_005f2afc), iVar5 != 0)))) {
        core_bodypart_cpp_CBodyPart_renderGeometry_FUN_00414a60(this_ptr,-1);
      }
      engine_drender_cpp_CDemonRenderer_matrixPop_FUN_0046d080(g_CDemonRenderer_PTR_005f2afc);
      g_CDemonSetPtr->disable_directional_lighting = 0;
      this_ptr->is_visible = iVar1;
    }
  }
  return;
}
