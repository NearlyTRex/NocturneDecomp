// Name: core_course.cpp_CCourse_load_FUN_00444970
// Address: 00444970
// Address Range: [[00444970, 00444a99]]
// Convention: __cdecl
// Signature: void __cdecl core_course_cpp_CCourse_load_FUN_00444970(CCourse *this_ptr,char *filename)

#include "nocturne.h"

void __cdecl core_course_cpp_CCourse_load_FUN_00444970(CCourse *this_ptr,char *filename)

{
  _FILE *file;
  int iVar1;
  int iVar2;
  int iVar3;
  int iStack_18;
  int in_stack_ffffffec;
  
  core_course_cpp_CCourse_free_FUN_00444aa0(this_ptr);
  file = engine_dosio_cpp_getFile_FUN_004659c0("data",filename,"rt");
  if (file == (_FILE *)0x0) {
    g_CurrentFilename = "..\\core\\course.cpp";
    g_CurrentLineNumber = 124;
    core_main_c_displayErrorAndQuit_FUN_004e4330("CCourse::load - can't open data\\%s",filename);
  }
  do {
    iVar1 = _fgetc(file);
    if (iVar1 < 0) break;
  } while (iVar1 != 10);
  _fscanf(file,"%d\n",&iStack_18);
  do {
    iVar1 = _fgetc(file);
    if (iVar1 < 0) break;
  } while (iVar1 != 10);
  _fscanf(file,"%d,%d\n",&stack0xffffffec,&this_ptr->loop);
  core_course_cpp_CCourse_allocMemory_FUN_00444910(this_ptr,in_stack_ffffffec);
  do {
    iStack_18 = 0x444a0b;
    iVar1 = _fgetc(file);
    if (iVar1 < 0) break;
  } while (iVar1 != 10);
  iVar1 = 0;
  if (0 < this_ptr->len) {
    iVar3 = 0;
    do {
      iVar2 = (int)&(this_ptr->frames->pos).x + iVar3;
      iStack_18 = iVar2 + 0x14;
      iVar1 = iVar1 + 1;
      iVar3 = iVar3 + 0x1c;
      _fscanf(file,"%f,%f,%f, %f,%f,%f,%f\n",iVar2,iVar2 + 4,iVar2 + 8,iVar2 + 0xc,iVar2 + 0x10);
    } while (iVar1 < this_ptr->len);
  }
  iStack_18 = 0x444a66;
  _fclose(file);
  return;
}
