// Name: sound_sndmain.cpp_CSfxSample_parseConfigFile_FUN_0054bac0
// Address: 0054bac0
// Address Range: [[0054bac0, 0054c178]]
// Convention: __cdecl
// Signature: void __cdecl sound_sndmain_cpp_CSfxSample_parseConfigFile_FUN_0054bac0(CSfxSample *this_ptr)

#include "nocturne.h"

void __cdecl sound_sndmain_cpp_CSfxSample_parseConfigFile_FUN_0054bac0(CSfxSample *this_ptr)

{
  char cVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  CSfxSample *pCVar6;
  char *pcVar7;
  uint uVar8;
  char *pcVar9;
  byte bVar10;
  float local_488;
  char local_484 [300];
  char local_358 [256];
  char local_258 [256];
  char local_158 [256];
  CInStreamFile local_58;
  int local_30;
  float *local_2c;
  float *local_28;
  float *local_24;
  int local_20;
  int local_1c;
  int local_18;
  
  bVar10 = 0;
  fVar2 = 20.0f * g_FLOAT_0061bcb8;
  fVar3 = g_SoundReferenceVolumeDistance * g_FLOAT_0061bcb8;
  fVar4 = 10000.0f * g_FLOAT_0061bcb8;
  this_ptr->loop_marker_count = 1;
  (this_ptr->sample_info).reference_distance = fVar2;
  (this_ptr->sample_info).reference_volume_distance = fVar3;
  (this_ptr->sample_info).max_distance = fVar4;
  this_ptr->loop_endpoints[0] = (this_ptr->sample_info).sample_count;
  this_ptr->loop_destinations[0] = -1;
  engine_dosio_cpp_splitPath_FUN_00461070
            ((char *)this_ptr,(char *)0x0,(char *)0x0,local_158,(char *)0x0);
  engine_dosio_cpp_makePath_FUN_004610a0(local_258,(char *)0x0,(char *)0x0,local_158,"klp")
  ;
  iVar5 = engine_dosio_cpp_getFileSize_FUN_00460aa0("sound",local_258);
  if (0 < iVar5) {
    this_ptr->loop_marker_count = 1;
    iVar5 = (this_ptr->sample_info).sample_count;
    this_ptr->loop_destinations[0] = 0;
    this_ptr->loop_endpoints[0] = iVar5;
  }
  engine_dosio_cpp_makePath_FUN_004610a0(local_358,(char *)0x0,(char *)0x0,local_158,"sfx")
  ;
  support_trstream_cpp_CInStreamFile_ctor_FUN_0057cd50(&local_58);
  iVar5 = support_trstream_cpp_CInStreamFile_openInDirectory_FUN_0057d390
                    (&local_58,"sound",local_358);
  if (iVar5 != 0) {
    local_24 = &(this_ptr->sample_info).max_distance;
    local_2c = &(this_ptr->sample_info).reference_volume_distance;
    local_1c = 0;
    local_20 = 0;
    local_28 = &(this_ptr->sample_info).reference_distance;
    local_18 = 0;
    while (iVar5 = support_trstream_cpp_CInStream_readLine_FUN_0057cc20
                             (&local_58.base,local_484,300), -1 < iVar5) {
      local_18 = local_18 + 1;
      pcVar7 = strstr(local_484,"//");
      pcVar9 = local_484;
      if (pcVar7 != (char *)0x0) {
        *pcVar7 = '\0';
      }
      do {
        pcVar7 = pcVar9;
        if (*pcVar9 == '\0') goto joined_r0x0054bce7;
        if (*pcVar9 == '\0') break;
        pcVar7 = pcVar9 + 1;
        if (*pcVar7 == '\0') goto joined_r0x0054bce7;
        pcVar9 = pcVar9 + 2;
      } while (*pcVar7 != '\0');
      pcVar7 = (char *)0x0;
joined_r0x0054bce7:
      while ((local_484 < pcVar7 &&
             ((g_CharacterClassificationTable[(byte)(pcVar7[-1] + 1)] & 2) != 0))) {
        pcVar7 = pcVar7 + -1;
      }
      *pcVar7 = '\0';
      while ((g_CharacterClassificationTable[(byte)(local_484[0] + 1)] & 2) != 0) {
        uVar8 = 0xffffffff;
        pcVar9 = local_484;
        do {
          if (uVar8 == 0) break;
          uVar8 = uVar8 - 1;
          cVar1 = *pcVar9;
          pcVar9 = pcVar9 + (uint)bVar10 * -2 + 1;
        } while (cVar1 != '\0');
        memmove(local_484,local_484 + 1,~uVar8 - 1);
      }
      if (local_484[0] != '\0') {
        iVar5 = sscanf(local_484,"refDist =%f",local_28);
        if (iVar5 == 1) {
          if (local_20 != 0) {
            g_CurrentFilename = "..\\sound\\sndmain.cpp";
            g_CurrentLineNumber = 741;
            core_main_c_displayErrorAndQuit_FUN_004e4500("Reference distance specified in %s on line %d, then again on line %d");
          }
          local_20 = local_18;
          if ((int)(this_ptr->sample_info).reference_distance < 0x3dcccccd) {
            g_CurrentLineNumber = 743;
            g_CurrentFilename = "..\\sound\\sndmain.cpp";
            core_main_c_displayErrorAndQuit_FUN_004e4500
                      ("Reference volume distance %g is too small in %s line %d!",
                       (double)(this_ptr->sample_info).reference_distance,local_358,local_18);
          }
          if (local_1c == 0) {
            (this_ptr->sample_info).reference_volume_distance =
                 (this_ptr->sample_info).reference_distance / 4.0f;
          }
        }
        else {
          iVar5 = sscanf(local_484,"minDist =%f",local_2c);
          if (iVar5 == 1) {
            if (local_1c != 0) {
              g_CurrentFilename = "..\\sound\\sndmain.cpp";
              g_CurrentLineNumber = 749;
              core_main_c_displayErrorAndQuit_FUN_004e4500("Minimum distance specified in %s on line %d, then again on line %d");
            }
            local_1c = local_18;
            if ((int)(this_ptr->sample_info).reference_volume_distance < 0x3dcccccd) {
              g_CurrentFilename = "..\\sound\\sndmain.cpp";
              g_CurrentLineNumber = 751;
              core_main_c_displayErrorAndQuit_FUN_004e4500
                        ("Reference volume distance %g is too small in %s line %d!",
                         (double)(this_ptr->sample_info).reference_volume_distance,local_358,
                         local_18);
            }
          }
          else {
            iVar5 = sscanf(local_484,"maxDist =%f",local_24);
            if (iVar5 != 1) {
              iVar5 = sscanf(local_484,"maxVol =%f",&local_488);
              if (iVar5 == 1) {
                if (local_20 == 0) {
                  g_CurrentFilename = "..\\sound\\sndmain.cpp";
                  g_CurrentLineNumber = 761;
                  core_main_c_displayErrorAndQuit_FUN_004e4500
                            ("%s specified maxVol on line %d without first specifying reference distance",local_358,local_18);
                }
                if (local_1c != 0) {
                  g_CurrentFilename = "..\\sound\\sndmain.cpp";
                  g_CurrentLineNumber = 762;
                  core_main_c_displayErrorAndQuit_FUN_004e4500("Minimum distance specified in %s on line %d, then again on line %d");
                }
                local_1c = local_18;
                if ((int)local_488 < 0x3a83126f) {
                  g_CurrentLineNumber = 764;
                  g_CurrentFilename = "..\\sound\\sndmain.cpp";
                  core_main_c_displayErrorAndQuit_FUN_004e4500
                            ("maxVol %g is too small in %s line %d!",(double)local_488,local_358,
                             local_18);
                }
                (this_ptr->sample_info).reference_volume_distance =
                     (this_ptr->sample_info).reference_distance / local_488;
              }
              else {
                iVar5 = sscanf(local_484,"length =%d",&local_30);
                if (iVar5 == 1) {
                  if (-1 < (this_ptr->sample_info).sample_count) {
                    g_CurrentFilename = "..\\sound\\sndmain.cpp";
                    g_CurrentLineNumber = 771;
                    core_main_c_displayErrorAndQuit_FUN_004e4500
                              ("Length for %s already known, then specified again in %s line %d");
                  }
                  if (local_30 < 1) {
                    g_CurrentFilename = "..\\sound\\sndmain.cpp";
                    g_CurrentLineNumber = 772;
                    core_main_c_displayErrorAndQuit_FUN_004e4500
                              ("Invalid length %d in %s line %d");
                  }
                  (this_ptr->sample_info).sample_count = local_30;
                }
                else {
                  iVar5 = _stricmp(local_484,"loop");
                  if (iVar5 == 0) {
                    this_ptr->loop_marker_count = 1;
                    iVar5 = (this_ptr->sample_info).sample_count;
                    this_ptr->loop_destinations[0] = 0;
                    this_ptr->loop_endpoints[0] = iVar5;
                  }
                  else {
                    g_CurrentFilename = "..\\sound\\sndmain.cpp";
                    g_CurrentLineNumber = 785;
                    core_main_c_displayErrorAndQuit_FUN_004e4500
                              ("Error parsing %s line %d: %s");
                  }
                }
              }
            }
          }
        }
      }
    }
    iVar5 = 0;
    pCVar6 = this_ptr;
    if (0 < this_ptr->loop_marker_count) {
      do {
        if (pCVar6->loop_endpoints[0] < 0) {
          pCVar6->loop_endpoints[0] = (this_ptr->sample_info).sample_count;
        }
        iVar5 = iVar5 + 1;
        pCVar6 = (CSfxSample *)((pCVar6->sample_info).name + 4);
      } while (iVar5 < this_ptr->loop_marker_count);
    }
  }
  support_trstream_cpp_CInStreamFile_dtor_FUN_0057cec0(&local_58,0);
  return;
}
