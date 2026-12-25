// Name: core_setdir.cpp_CDemonSet_writeThumbs_FUN_0055b280
// Address: 0055b280
// Address Range: [[0055b280, 0055b325]]
// Convention: __cdecl
// Signature: void __cdecl core_setdir_cpp_CDemonSet_writeThumbs_FUN_0055b280(CDemonSet *this_ptr,char *filename)

#include "nocturne.h"

void __cdecl core_setdir_cpp_CDemonSet_writeThumbs_FUN_0055b280(CDemonSet *this_ptr,char *filename)

{
  _FILE *file;
  
  file = engine_dosio_cpp_getFile_FUN_00479180("data",filename,"wb");
  if (file == (_FILE *)0x0) {
    g_CurrentFilename = "..\\core\\setdir.cpp";
    g_CurrentLineNumber = 693;
    core_main_c_displayErrorAndQuit_FUN_005030e0("Can't create %s",filename);
  }
  _fwrite(g_CHAR_ARRAY_020b28f4,0x3000,this_ptr->camera_count,file);
  if ((file->_flag & 0x20) == 0) {
    _fclose(file);
    return;
  }
  g_CurrentFilename = "..\\core\\setdir.cpp";
  g_CurrentLineNumber = 695;
  core_main_c_displayErrorAndQuit_FUN_005030e0("Error writing %s",filename);
  _fclose(file);
  return;
}
