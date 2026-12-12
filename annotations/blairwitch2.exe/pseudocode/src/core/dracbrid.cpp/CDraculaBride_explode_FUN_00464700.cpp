// Name: core_dracbrid.cpp_CDraculaBride_explode_FUN_00464700
// Address: 00464700
// Address Range: [[00464700, 004649f9]]
// Convention: __cdecl
// Signature: void __cdecl core_dracbrid_cpp_CDraculaBride_explode_FUN_00464700(CDraculaBride *this_ptr,CVector3f *direction,float spread_angle,int render_in_background)

#include "nocturne.h"

void __cdecl core_dracbrid_cpp_CDraculaBride_explode_FUN_00464700(CDraculaBride *this_ptr,CVector3f *direction,float spread_angle,int render_in_background)

{
  CDeformableModel *pCVar1;
  int iVar2;
  CBoundingBox3D *pCVar3;
  float *pfVar4;
  byte bVar5;
  float afStackY_1094 [990];
  CVector3f *pCVar6;
  float min_value;
  float max_value;
  float local_108;
  CMatrix3x3f local_104;
  CBoundingBox3D local_dc;
  float local_c4;
  float fStack_c0;
  float fStack_bc;
  float fStack_b8;
  float fStack_b4;
  float fStack_b0;
  CVector3f CStack_ac;
  CVector3f CStack_a0;
  CVector3f local_94;
  CVector3f local_88;
  CVector3f CStack_7c;
  float fStack_70;
  float afStack_6c [2];
  CVector3f local_64;
  CVector3f local_58;
  float fStack_4c;
  float afStack_48 [4];
  float fStack_38;
  CVector3f local_34;
  float local_28;
  float local_24;
  int local_20;
  int local_1c;
  float local_18;
  
  bVar5 = 0;
  local_108 = spread_angle;
  if ((this_ptr->base).base.model.model_name[0] != '\0') {
    pCVar1 = core_skeleton_cpp_CDeformableModelInstance_getModelPtr_FUN_00547810
                       (&(this_ptr->base).base.model);
    local_20 = pCVar1->num_parts;
    if (1 < local_20) {
      if (local_108 < 0.0) {
        local_108 = 20.0;
      }
      local_1c = 0;
      if (0 < local_20) {
        do {
          pCVar6 = direction;
          if ((direction != (CVector3f *)0x0) && (0.0 < local_108)) {
            core_vecdir_cpp_convertDirectionVectorToEulerAngles_FUN_005838f0(direction,&local_94);
            min_value = -local_108;
            local_24 = min_value;
            local_58.x = local_94.x;
            *(uint *)((int)&local_58 + (uint)bVar5 * -8 + 4) =
                 *(uint *)((int)&local_94 + (uint)bVar5 * -8 + 4);
            max_value = local_108;
            *(uint *)((int)&local_58 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
                 *(uint *)((int)&local_94 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
            local_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cf60(min_value,max_value);
            local_58.y = local_18 + local_58.y;
            local_18 = core_actor_cpp_getRandomFloatFromRange_FUN_0040cf60(local_24,local_108);
            local_58.x = local_18 + local_58.x;
            core_dirmat_cpp_CMatrix3x3f_buildRotationMatrix_FUN_00449280(&local_104,&local_58);
            local_64.z = SQRT(direction->z * direction->z +
                              direction->x * direction->x + direction->y * direction->y);
            local_64.x = 0.0;
            local_64.y = 0.0;
            local_28 = local_64.z;
            core_dirmat_cpp_CMatrix3x3f_transformVector_FUN_00449530(&local_104,&local_64,&local_34)
            ;
            local_88.x = local_34.x;
            *(uint *)((int)&local_88 + (uint)bVar5 * -8 + 4) =
                 *(uint *)((int)&local_34 + (uint)bVar5 * -8 + 4);
            *(uint *)((int)&local_88 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
                 *(uint *)((int)&local_34 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
            pCVar6 = &local_88;
          }
          core_dracbrid_cpp_CDraculaBride_dismemberPart_FUN_00464a00
                    (this_ptr,local_1c,pCVar6,render_in_background);
          local_1c = local_1c + 1;
        } while (local_1c < local_20);
      }
    }
  }
  (*((this_ptr->base).base.base.vtable._ub)->getBoundingBox)((CDemonActor *)this_ptr,&local_dc);
  pCVar3 = &local_dc;
  pfVar4 = &local_c4;
  for (iVar2 = 6; iVar2 != 0; iVar2 = iVar2 + -1) {
    *pfVar4 = (pCVar3->min).x;
    pCVar3 = (CBoundingBox3D *)((int)pCVar3 + ((uint)bVar5 * -2 + 1) * 4);
    pfVar4 = pfVar4 + (uint)bVar5 * -2 + 1;
  }
  afStack_48[2] = local_c4 + fStack_b8;
  afStack_48[3] = fStack_c0 + fStack_b4;
  fStack_38 = fStack_bc + fStack_b0;
  fStack_70 = local_c4 + fStack_b8;
  afStack_6c[(uint)bVar5 * -2] = afStack_48[(uint)bVar5 * -2 + 3];
  afStack_6c[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1] =
       afStack_48[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 4];
  pCVar6 = &CStack_7c;
  fStack_4c = fStack_70 * 0.5f;
  afStack_48[0] = afStack_6c[0] * 0.5f;
  afStack_48[1] = afStack_6c[1] * 0.5f;
  CStack_7c.x = fStack_70 * 0.5f;
  *(float *)((int)&CStack_7c + (uint)bVar5 * -8 + 4) = afStack_48[(uint)bVar5 * -2];
  *(float *)((int)&CStack_7c + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
       afStack_48[(uint)bVar5 * -2 + (uint)bVar5 * -2 + 1];
  core_actor_cpp_CDemonActor_localToWorldPoint_FUN_00408d70
            ((CDemonActor *)this_ptr,pCVar6,&CStack_ac);
  CStack_a0.x = CStack_ac.x;
  *(uint *)((int)&CStack_a0 + (uint)bVar5 * -8 + 4) =
       *(uint *)((int)&CStack_ac + (uint)bVar5 * -8 + 4);
  *(uint *)((int)&CStack_a0 + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8) =
       *(uint *)((int)&CStack_ac + (uint)bVar5 * -8 + (uint)bVar5 * -8 + 8);
  if ((this_ptr->base).base.is_fully_burned == 0) {
    core_gore_cpp_CGore_spawnBloodBurst_FUN_004c9850
              (g_CGorePtr,&CStack_a0,direction,100,(this_ptr->base).base.blood_type);
    return;
  }
  (this_ptr->base).base.fire_count = 0;
  return;
}
