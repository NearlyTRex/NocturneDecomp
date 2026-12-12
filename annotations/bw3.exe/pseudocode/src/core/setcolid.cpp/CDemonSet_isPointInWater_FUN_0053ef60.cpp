// Name: core_setcolid.cpp_CDemonSet_isPointInWater_FUN_0053ef60
// Address: 0053ef60
// Address Range: [[0053ef60, 0053f0a3]]
// Convention: __cdecl
// Signature: int __cdecl core_setcolid_cpp_CDemonSet_isPointInWater_FUN_0053ef60(CDemonSet *this_ptr,CVector3f *point)

#include "nocturne.h"

int __cdecl core_setcolid_cpp_CDemonSet_isPointInWater_FUN_0053ef60(CDemonSet *this_ptr,CVector3f *point)

{
  CDemonActor *this_ptr_00;
  CDemonSet *pCVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_1014 [1004];
  CBoundingBox3D local_5c;
  float local_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float local_2c;
  float afStack_28 [2];
  CVector3f local_20;
  int local_14;
  
  bVar5 = 0;
  if ((ABS(g_CWaterPtr->water_level_y) == 0.0) || (g_CWaterPtr->water_level_y <= point->y)) {
    local_14 = 0;
    pCVar1 = this_ptr;
    if (0 < this_ptr->actor_count) {
      do {
        this_ptr_00 = core_actor_cpp_castToClassHash_FUN_0040c840
                                (pCVar1->actors[0],g_CWaterActorClassInfo.name_hash);
        if (this_ptr_00 != (CDemonActor *)0x0) {
          core_actor_cpp_CDemonActor_worldToLocalPoint_FUN_00408bf0(this_ptr_00,point,&local_20);
          local_2c = local_20.x;
          afStack_28[(uint)bVar5 * -2] = *(float *)((int)&local_20 + (uint)bVar5 * -8 + 4);
          afStack_28[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
               *(float *)((int)&local_20 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
          (*((this_ptr_00->vtable)._ub)->getBoundingBox)(this_ptr_00,&local_5c);
          pCVar3 = &local_5c;
          pfVar4 = &local_44;
          for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
            *pfVar4 = *(float *)pCVar3;
            pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
            pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
          }
          fStack_40 = fStack_40 + -10.0f;
          if ((((local_44 <= local_2c) && (fStack_40 <= afStack_28[0])) &&
              (fStack_3c <= afStack_28[1])) &&
             (((local_2c <= fStack_38 && (afStack_28[0] <= fStack_34)) &&
              (afStack_28[1] <= fStack_30)))) {
            return 1;
          }
        }
        local_14 = local_14 + 1;
        pCVar1 = (CDemonSet *)pCVar1->cameras;
      } while (local_14 < this_ptr->actor_count);
    }
    iVar2 = 0;
  }
  else {
    iVar2 = 1;
  }
  return iVar2;
}
