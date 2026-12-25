// Name: core_skeleton.cpp_CSkeleton_loadStream_FUN_00563090
// Address: 00563090
// Address Range: [[00563090, 005634e7]]
// Convention: __cdecl
// Signature: void __cdecl core_skeleton_cpp_CSkeleton_loadStream_FUN_00563090(CSkeleton *this_ptr,_FILE *file_handle)

#include "nocturne.h"

void __cdecl core_skeleton_cpp_CSkeleton_loadStream_FUN_00563090(CSkeleton *this_ptr,_FILE *file_handle)

{
  int iVar1;
  SIZE_T SVar2;
  int iVar3;
  int iVar4;
  CQuaternion4f *pCVar5;
  int *piVar6;
  float *pfVar7;
  float *pfVar8;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  float *local_14;
  
  core_skeleton_cpp_CSkeleton_free_FUN_00562f70(this_ptr,1);
  local_24 = -1;
  do {
    iVar1 = _fgetc(file_handle);
    if (iVar1 < 0) break;
  } while (iVar1 != 10);
  _fscanf(file_handle,"%d\n",&local_24);
  if (local_24 < 1) {
    g_CurrentFilename = "..\\core\\skeleton.cpp";
    g_CurrentLineNumber = 281;
    core_main_c_displayErrorAndQuit_FUN_005030e0("Invalid skeleton version");
  }
  if (local_24 < 2) {
    g_CurrentFilename = "..\\core\\skeleton.cpp";
    g_CurrentLineNumber = 282;
    core_main_c_displayErrorAndQuit_FUN_005030e0("Old skeleton version %d not supported",local_24);
  }
  if (g_INT_00623224 < local_24) {
    g_CurrentFilename = "..\\core\\skeleton.cpp";
    g_CurrentLineNumber = 283;
    core_main_c_displayErrorAndQuit_FUN_005030e0
              ("Skeleton version %d is newer than .EXE, which can only process up to version %d",local_24,g_INT_00623224);
  }
  do {
    iVar1 = _fgetc(file_handle);
    if (iVar1 < 0) break;
  } while (iVar1 != 10);
  _fscanf(file_handle,"%d,%d\n",&local_20,&local_1c);
  core_skeleton_cpp_CSkeleton_allocMemory_FUN_00562e60(this_ptr,local_20,local_1c);
  do {
    iVar1 = _fgetc(file_handle);
    if (iVar1 < 0) break;
  } while (iVar1 != 10);
  iVar1 = 0;
  if (0 < this_ptr->bone_count) {
    piVar6 = &this_ptr->bone_list[0].parent_index;
    do {
      _fscanf(file_handle,"\"%[^\"]\",%d\n",this_ptr->bone_list + iVar1,piVar6);
      iVar1 = iVar1 + 1;
      piVar6 = piVar6 + 9;
    } while (iVar1 < this_ptr->bone_count);
  }
  do {
    iVar1 = _fgetc(file_handle);
    if (iVar1 < 0) break;
  } while (iVar1 != 10);
  if (local_24 < 4) {
    local_18 = 0;
    pCVar5 = this_ptr->bone_angle_frames;
    if (0 < this_ptr->frame_count) {
      do {
        iVar1 = 0;
        if (0 < this_ptr->bone_count) {
          pfVar8 = &pCVar5->x;
          local_14 = &pCVar5->y;
          pfVar7 = &pCVar5->z;
          do {
            iVar1 = iVar1 + 1;
            _fscanf(file_handle,"%f,%f,%f,%f\n",pCVar5,pfVar8,local_14,pfVar7);
            pfVar8 = pfVar8 + 4;
            pCVar5 = pCVar5 + 1;
            local_14 = local_14 + 4;
            pfVar7 = pfVar7 + 4;
          } while (iVar1 < this_ptr->bone_count);
        }
        local_18 = local_18 + 1;
      } while (local_18 < this_ptr->frame_count);
    }
  }
  else {
    SVar2 = _fread(this_ptr->bone_angle_frames,
                       this_ptr->frame_count * this_ptr->bone_count * 0x10,1,file_handle);
    if (SVar2 != 1) {
      g_CurrentFilename = "..\\core\\skeleton.cpp";
      g_CurrentLineNumber = 311;
      core_main_c_displayErrorAndQuit_FUN_005030e0("Skeleton file corrupt");
    }
    do {
      iVar1 = _fgetc(file_handle);
      if (iVar1 < 0) break;
    } while (iVar1 != 10);
  }
  do {
    iVar1 = _fgetc(file_handle);
    if (iVar1 < 0) break;
  } while (iVar1 != 10);
  iVar1 = 0;
  if (0 < this_ptr->frame_count) {
    iVar4 = 0;
    do {
      iVar3 = (int)&this_ptr->frame_positions_1->x + iVar4;
      _fscanf(file_handle,"%f,%f,%f\n",iVar3,iVar3 + 4,iVar3 + 8);
      iVar1 = iVar1 + 1;
      iVar4 = iVar4 + 0xc;
    } while (iVar1 < this_ptr->frame_count);
  }
  do {
    iVar1 = _fgetc(file_handle);
    if (iVar1 < 0) break;
  } while (iVar1 != 10);
  iVar1 = 0;
  if (0 < this_ptr->frame_count) {
    iVar4 = 0;
    do {
      iVar3 = (int)&this_ptr->frame_positions_2->x + iVar4;
      _fscanf(file_handle,"%f,%f,%f\n",iVar3,iVar3 + 4,iVar3 + 8);
      iVar1 = iVar1 + 1;
      iVar4 = iVar4 + 0xc;
    } while (iVar1 < this_ptr->frame_count);
  }
  if ((file_handle->_flag & 0x20) != 0) {
    g_CurrentFilename = "..\\core\\skeleton.cpp";
    g_CurrentLineNumber = 345;
    core_main_c_displayErrorAndQuit_FUN_005030e0("CSkeleton::loadStream - error reading file.");
  }
  core_motion_cpp_CMotionList_load_FUN_00523980(&this_ptr->motion_list,file_handle);
  if (2 < local_24) {
    do {
      iVar1 = _fgetc(file_handle);
      if (iVar1 < 0) break;
    } while (iVar1 != 10);
    iVar1 = 0;
    if (0 < this_ptr->bone_count) {
LAB_0056339e:
      do {
        iVar4 = _fgetc(file_handle);
        if (-1 < iVar4) {
          if (iVar4 != 10) goto LAB_0056339e;
        }
        iVar1 = iVar1 + 1;
      } while (iVar1 < this_ptr->bone_count);
    }
  }
  if ((file_handle->_flag & 0x20) != 0) {
    g_CurrentFilename = "..\\core\\skeleton.cpp";
    g_CurrentLineNumber = 372;
    core_main_c_displayErrorAndQuit_FUN_005030e0("CSkeleton::loadStream - error reading file.");
    return;
  }
  return;
}
