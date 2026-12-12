// Name: core_platfrm.cpp_CPlatform_isActorOnPlatform_FUN_0053ab00
// Address: 0053ab00
// Address Range: [[0053ab00, 0053ad4c]]
// Convention: __cdecl
// Signature: int __cdecl core_platfrm_cpp_CPlatform_isActorOnPlatform_FUN_0053ab00(CPlatform *this_ptr,CDemonActor *actor)

#include "nocturne.h"

int __cdecl core_platfrm_cpp_CPlatform_isActorOnPlatform_FUN_0053ab00(CPlatform *this_ptr,CDemonActor *actor)

{
  ECollisionType EVar1;
  float fVar2;
  CKeyFramedModel *pCVar3;
  float fVar4;
  int iVar5;
  float unaff_EBP;
  CBoundingBox3D *pCVar6;
  float *pfVar7;
  byte bVar8;
  uint auStackY_1030 [989];
  CVector3f *ray_origin;
  CVector3f *ray_direction;
  CVector3f *output_normal;
  SCollisionInfo local_a8;
  CBoundingBox3D CStack_78;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  CVector3f CStack_48;
  CVector3f CStack_3c;
  CVector3f CStack_30;
  CVector3f CStack_24;
  float fStack_18;
  float fStack_14;
  
  bVar8 = 0;
  if (actor != (CDemonActor *)0x0) {
    core_setcolid_cpp_SCollisionInfo_ctor_FUN_005593c0(&local_a8);
    local_a8.ray_query._0_8_ = (ulonglong)(uint)local_a8.ray_query.laser_type << 0x20;
    EVar1 = (*((actor->vtable)._ub)->getCollisionType)(actor,&local_a8);
    if (EVar1 == COLLISION_TYPE_CYLINDER) {
      fVar2 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60((this_ptr->base).orient.vec.x);
      fVar4 = (this_ptr->base).orient.vec.z;
      (this_ptr->base).orient.vec.x = fVar2;
      fVar2 = core_actor_cpp_normalizeAngleToPi_FUN_0040cd60(fVar4);
      fVar4 = (this_ptr->base).orient.vec.x;
      (this_ptr->base).orient.vec.z = fVar2;
      if ((ABS(fVar4) <= (float)0.01) &&
         (ABS((this_ptr->base).orient.vec.z) <= (float)0.01)) {
        (*((this_ptr->base).vtable._ub)->getBoundingBox)(&this_ptr->base,&CStack_78);
        pCVar6 = &CStack_78;
        pfVar7 = &fStack_60;
        for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
          *pfVar7 = (pCVar6->min).x;
          pCVar6 = (CBoundingBox3D *)((int)pCVar6 + ((uint)bVar8 * -2 + 1) * 4);
          pfVar7 = pfVar7 + (uint)bVar8 * -2 + 1;
        }
        core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bb0
                  (&this_ptr->base,&(actor->location).position,&CStack_48);
        fStack_18 = CStack_48.x;
        (&fStack_14)[(uint)bVar8 * -2] = *(float *)((int)&CStack_48 + (uint)bVar8 * -8 + 4);
        *(uint *)(&stack0xfffffff0 + (uint)bVar8 * -8 + (uint)bVar8 * -8) =
             *(uint *)((int)&CStack_48 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8);
        if ((((fStack_60 <= fStack_18 + (float)local_a8.keyframed_model) &&
             (fStack_18 - (float)local_a8.keyframed_model <= fStack_54)) &&
            (fStack_58 <= unaff_EBP + (float)local_a8.keyframed_model)) &&
           (((unaff_EBP - (float)local_a8.keyframed_model <= fStack_4c &&
             (fStack_5c <= fStack_14 + (float)local_a8.deformable_model)) &&
            (fStack_14 + local_a8.cylinder_radius <= fStack_50)))) {
          pCVar3 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_00468900
                             (&this_ptr->model);
          if (pCVar3->collision_triangle_list != (CDemonTriangle *)0x0) {
            output_normal = &CStack_3c;
            CStack_30.x = 0.0;
            ray_direction = &CStack_30;
            CStack_30.z = 0.0;
            ray_origin = &CStack_24;
            CStack_24.x = fStack_18;
            *(float *)((int)&CStack_24 + (uint)bVar8 * -8 + 4) = (&fStack_14)[(uint)bVar8 * -2];
            *(uint *)((int)&CStack_24 + (uint)bVar8 * -8 + (uint)bVar8 * -8 + 8) =
                 *(uint *)(&stack0xfffffff0 + (uint)bVar8 * -8 + (uint)bVar8 * -8);
            iVar5 = 0;
            CStack_24.y = (float)local_a8.deformable_model + -1.0f + CStack_24.y;
            CStack_30.y = 1.0;
            pCVar3 = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_00468900
                               (&this_ptr->model);
            fVar4 = core_dmodel_cpp_CKeyFramedModel_intersectRay_FUN_00467c00
                              (pCVar3,iVar5,ray_origin,ray_direction,output_normal);
            if (fVar4 < 0.0) {
              return 0;
            }
            if (1.0 < fVar4) {
              return 0;
            }
          }
          return 1;
        }
      }
    }
  }
  return 0;
}
