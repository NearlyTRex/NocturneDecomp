// Name: core_bugs.cpp_CBugs_setSwarmTarget_FUN_00423cd0
// Address: 00423cd0
// Address Range: [[00423cd0, 00423fac]]
// Convention: __cdecl
// Signature: void __cdecl core_bugs_cpp_CBugs_setSwarmTarget_FUN_00423cd0(CBugs *this_ptr,CDemonActor *target)

#include "nocturne.h"

/* WARNING: Type propagation algorithm not settling */

void __cdecl core_bugs_cpp_CBugs_setSwarmTarget_FUN_00423cd0(CBugs *this_ptr,CDemonActor *target)

{
  CDeformableModelInstance *this_ptr_00;
  CVector3i *pCVar1;
  uint uVar2;
  uint class_name_hash;
  CDemonActor *pCVar3;
  CDeformableModel *pCVar4;
  int iVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  CBugs *pCVar10;
  
  class_name_hash = g_CHeroClassInfo.name_hash;
  this_ptr->deformable_model_ptr = (CDeformableModelInstance *)0x0;
  this_ptr->swarm_target = (CDemonActor *)0x0;
  pCVar3 = core_actor_cpp_castToClassHash_FUN_0040c840(target,class_name_hash);
  if (pCVar3 != (CDemonActor *)0x0) {
    this_ptr->deformable_model_ptr = (CDeformableModelInstance *)(pCVar3 + 1);
  }
  pCVar3 = (CEnemy *)core_actor_cpp_castToClassHash_FUN_0040c840(target,g_CEnemyClassInfo.name_hash);
  if ((pCVar3 != (CDemonActor *)0x0) && ((char)pCVar3[0x1b].runtime_state != '\0')) {
    this_ptr->deformable_model_ptr = (CDeformableModelInstance *)(pCVar3 + 1);
  }
  if (this_ptr->deformable_model_ptr != (CDeformableModelInstance *)0x0) {
    this_ptr->state = BUGS_STATE_ATTACK;
    this_ptr->swarm_target = target;
    iVar5 = this_ptr->swarm_target->process_order;
    this_ptr_00 = this_ptr->deformable_model_ptr;
    this_ptr->lod_index = 0;
    (this_ptr->base).base.base.process_order = iVar5 + 1;
    core_skeleton_cpp_CDeformableModelInstance_getModelPtr_FUN_0054ea40(this_ptr_00);
    do {
      pCVar4 = core_skeleton_cpp_CDeformableModelInstance_getModelPtr_FUN_0054ea40
                         (this_ptr->deformable_model_ptr);
      iVar5 = this_ptr->lod_index;
      if (pCVar4->vertex_count[iVar5] < 0x353) {
        engine_console_cpp_CConsole_printf_FUN_00441ff0
                  (g_CConsolePtr,"%s swarming on %s at LOD %d\n",this_ptr,target,iVar5);
        pCVar4 = core_skeleton_cpp_CDeformableModelInstance_getModelPtr_FUN_0054ea40
                           (this_ptr->deformable_model_ptr);
        core_bugs_cpp_CBugs_initializeSwarmGraph_FUN_00421b00
                  (this_ptr,pCVar4->tri_count[this_ptr->lod_index],
                   pCVar4->tri_data_ptr[this_ptr->lod_index]);
        core_skeleton_cpp_CDeformableModelInstance_skinVerticesForLOD_FUN_0054e420
                  (this_ptr->deformable_model_ptr,this_ptr->lod_index);
        iVar5 = 0;
        pCVar1 = this_ptr->deformable_model_ptr->skinned_vertices_buffer;
        if (0 < this_ptr->swarm_vertex_count) {
          iVar8 = 0;
          do {
            *(int *)((int)g_BugsSortedVertexIndices + iVar8) = iVar5;
            iVar5 = iVar5 + 1;
            iVar8 = iVar8 + 4;
          } while (iVar5 < this_ptr->swarm_vertex_count);
        }
        for (iVar5 = this_ptr->swarm_vertex_count + -2; -1 < iVar5; iVar5 = iVar5 + -1) {
          if (-1 < iVar5) {
            iVar8 = 0;
            do {
              if (pCVar1[*(int *)((int)g_BugsSortedVertexIndices + iVar8 + 4)].y <
                  pCVar1[*(int *)((int)g_BugsSortedVertexIndices + iVar8)].y) {
                puVar7 = (uint *)((int)g_BugsSortedVertexIndices + iVar8 + 4);
                uVar2 = *(uint *)((int)g_BugsSortedVertexIndices + iVar8);
                *(uint *)((int)g_BugsSortedVertexIndices + iVar8) = *puVar7;
                *puVar7 = uVar2;
              }
              iVar8 = iVar8 + 4;
            } while (iVar8 <= iVar5 * 4);
          }
        }
        iVar5 = pCVar1[g_BugsSortedVertexIndices[0]].y;
        iVar9 = 0;
        iVar8 = 0;
        pCVar10 = this_ptr;
        if (this_ptr->count < 1) {
          return;
        }
        do {
          pCVar10->bugs[0].current_vertex = -1;
          pCVar10->bugs[0].dest_vertex = g_BugsSortedVertexIndices[iVar9];
          iVar6 = core_actor_cpp_getRandomInt_FUN_0040cea0
                            (0,(int)(CONCAT44(this_ptr->swarm_vertex_count >> 0x1f,
                                              this_ptr->swarm_vertex_count) / 0xf));
          pCVar10->bugs[0].downward_bias = iVar6;
          iVar9 = iVar9 + 1;
          if ((this_ptr->swarm_vertex_count <= iVar9) ||
             (iVar5 + 0x2a < pCVar1[g_BugsSortedVertexIndices[iVar9]].y)) {
            iVar9 = 0;
          }
          iVar8 = iVar8 + 1;
          pCVar10 = (CBugs *)&(pCVar10->base).base.base.orient_matrix.m[0].y;
        } while (iVar8 < this_ptr->count);
        return;
      }
      this_ptr->lod_index = iVar5 + 1;
      pCVar4 = core_skeleton_cpp_CDeformableModelInstance_getModelPtr_FUN_0054ea40
                         (this_ptr->deformable_model_ptr);
    } while (this_ptr->lod_index < pCVar4->num_lods);
    this_ptr->deformable_model_ptr = (CDeformableModelInstance *)0x0;
  }
  return;
}
