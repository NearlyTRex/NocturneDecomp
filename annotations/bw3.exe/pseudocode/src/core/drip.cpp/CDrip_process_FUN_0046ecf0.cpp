// Name: core_drip.cpp_CDrip_process_FUN_0046ecf0
// Address: 0046ecf0
// Address Range: [[0046ecf0, 0046f13a]]
// Convention: __cdecl
// Signature: void __cdecl core_drip_cpp_CDrip_process_FUN_0046ecf0(CDrip *this_ptr,float delta_time)

#include "nocturne.h"

void __cdecl core_drip_cpp_CDrip_process_FUN_0046ecf0(CDrip *this_ptr,float delta_time)

{
  CLocation *position;
  CDemonActor_vtable *pCVar1;
  int iVar2;
  float fVar3;
  float fVar4;
  CKeyFramedModel *model_ptr;
  int iVar5;
  uint *puVar6;
  uint *puVar7;
  int iVar8;
  byte bVar9;
  float10 fVar10;
  float10 fVar11;
  float10 fVar12;
  float10 fVar13;
  float afStackY_1054 [986];
  byte auStack_d0 [56];
  CDrip *pCStack_98;
  uint uStack_84;
  float fStack_80;
  float fStack_74;
  CVector3f CStack_6c;
  float fStack_60;
  float afStack_5c [2];
  CVector3f CStack_54;
  CVector3f CStack_40;
  CVector3f aCStack_34 [2];
  CLocation *pCStack_18;
  float fStack_14;
  
  bVar9 = 0;
  if (this_ptr->is_ground_cached == 0) {
    CStack_54.x = (this_ptr->home_pos).x;
    CStack_54.z = (this_ptr->home_pos).z;
    CStack_54.y = (this_ptr->home_pos).y + -5000.0f;
    core_dtrace_cpp_CDemonRaytrace_rayIntersection_FUN_00473bc0
              (&g_CDemonRaytraceInstance,&this_ptr->home_pos,&CStack_54,&CStack_6c);
    fStack_60 = CStack_6c.x;
    afStack_5c[(uint)bVar9 * -2] = *(float *)((int)&CStack_6c + (uint)bVar9 * -8 + 4);
    afStack_5c[(uint)bVar9 * -2 + (uint)bVar9 * -2 + 1] =
         *(float *)((int)&CStack_6c + (uint)bVar9 * -8 + (uint)bVar9 * -8 + 8);
    this_ptr->is_ground_cached = 1;
    this_ptr->ground_y = afStack_5c[0];
  }
  if (ABS(this_ptr->drip_timer) == 0.0) {
    fVar3 = (this_ptr->vel).y - delta_time * (float)32;
    (this_ptr->vel).y = fVar3;
    pCVar1 = (this_ptr->base).vtable._ub;
    (this_ptr->base).location.position.y = fVar3 * delta_time + (this_ptr->base).location.position.y
    ;
    (*pCVar1->getBoundingBox)(&this_ptr->base,(CBoundingBox3D *)(auStack_d0 + 0x34));
    puVar6 = (uint *)(auStack_d0 + 0x34);
    puVar7 = &uStack_84;
    for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar7 = *puVar6;
      puVar6 = puVar6 + (uint)bVar9 * -2 + 1;
      puVar7 = puVar7 + (uint)bVar9 * -2 + 1;
    }
    if ((this_ptr->base).location.position.y <
        this_ptr->ground_y - (fStack_74 - fStack_80) * (float)0.84999999999999998) {
      if (this_ptr->is_visible != 0) {
        core_set_cpp_CDemonSet_initCameraShake_FUN_0053b440(g_CDemonSetPtr,100.0,0.0,0.0,1.0);
        (*((this_ptr->base).vtable._ub)->playSound)(&this_ptr->base,this_ptr->hit_sound);
      }
      iVar5 = this_ptr->no_rock_flag;
      (this_ptr->base).location.position.y = this_ptr->ground_y;
      if (iVar5 == 0) {
        position = &(this_ptr->base).location;
        iVar5 = 0;
        do {
          aCStack_34[0].x = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-0.5,0.5);
          aCStack_34[0].y = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-0.5,0.5);
          aCStack_34[0].z = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(-0.5,0.5);
          aCStack_34[0].x = aCStack_34[0].x + (position->position).x;
          aCStack_34[0].y = aCStack_34[0].y + (this_ptr->base).location.position.y;
          aCStack_34[0].z = aCStack_34[0].z + (this_ptr->base).location.position.z;
          core_fire_cpp_CFireEffect_createSmokeParticle_FUN_004a2560
                    (g_CFireEffect_PTR_005fc5a0,aCStack_34,0.5,(CVector3f *)0x0,0x4000);
          fVar3 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.7853982,1.5707964);
          fVar4 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.0,6.2831855);
          fVar10 = (float10)fcos((float10)fVar4);
          fVar11 = (float10)fcos((float10)fVar3);
          fVar12 = (float10)fsin((float10)fVar4);
          fVar13 = (float10)fsin((float10)fVar3);
          fStack_14 = (float)fVar11;
          CStack_40.y = (float)(fVar13 * (float10)20.0f);
          CStack_40.x = (float)(fVar10 * (float10)20.0f * (float10)fStack_14);
          CStack_40.z = (float)(fVar12 * (float10)20.0f * (float10)fStack_14);
          model_ptr = core_dmodel_cpp_CKeyFramedModelInstance_getModelPtr_FUN_004625a0
                                (&g_StalactiteRockModelInstance);
          iVar5 = iVar5 + 1;
          core_fire_cpp_CFireEffect_createRock_FUN_004a28e0
                    (g_CFireEffect_PTR_005fc5a0,&position->position,&CStack_40,model_ptr);
        } while (iVar5 < 10);
      }
      (this_ptr->base).location.position.y = (this_ptr->home_pos).y;
      fVar3 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.0,1.0);
      (this_ptr->base).location.position.x = fVar3 * this_ptr->drip_radius + (this_ptr->home_pos).x;
      fVar3 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40(0.0,1.0);
      (this_ptr->base).location.position.z = fVar3 * this_ptr->drip_radius + (this_ptr->home_pos).z;
      (this_ptr->vel).z = 0.0;
      (this_ptr->vel).y = (this_ptr->vel).z;
      (this_ptr->vel).x = (this_ptr->vel).y;
      fVar3 = core_actor_cpp_getRandomFloatFromRange_FUN_0040ce40
                        (this_ptr->min_auto_drip_time,this_ptr->max_auto_drip_time);
      this_ptr->drip_timer = fVar3;
    }
    pCStack_18 = &(this_ptr->base).location;
    iVar5 = 0;
    iVar8 = 0;
    while( true ) {
      if (g_CDemonSetPtr->character_count <= iVar5) break;
      iVar2 = *(int *)((int)g_CDemonSetPtr->characters + iVar8);
      core_charactr_cpp_SDamageInfo_ctor_FUN_0042abb0((SDamageInfo *)auStack_d0);
      auStack_d0._4_4_ = this_ptr->damage;
      auStack_d0._52_4_ = this_ptr;
      pCStack_98 = this_ptr;
      iVar8 = iVar8 + 4;
      iVar5 = iVar5 + 1;
      (**(code **)(*(int *)(iVar2 + 0x154) + 0x100))(iVar2,pCStack_18,0x3f800000,auStack_d0);
    }
  }
  else if ((this_ptr->auto_drop != 0) &&
          (fVar3 = this_ptr->drip_timer - delta_time, this_ptr->drip_timer = fVar3, fVar3 < 0.0)) {
    this_ptr->drip_timer = 0.0;
    return;
  }
  return;
}
