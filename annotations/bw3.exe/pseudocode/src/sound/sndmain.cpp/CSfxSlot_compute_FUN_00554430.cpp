// Name: sound_sndmain.cpp_CSfxSlot_compute_FUN_00554430
// Address: 00554430
// Address Range: [[00554430, 0055491a]]
// Convention: __cdecl
// Signature: int __cdecl sound_sndmain_cpp_CSfxSlot_compute_FUN_00554430(CSfxSlot *this_ptr,float delta_time)

#include "nocturne.h"

int __cdecl sound_sndmain_cpp_CSfxSlot_compute_FUN_00554430(CSfxSlot *this_ptr,float delta_time)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  int iVar5;
  int iVar6;
  CSfxSlot *pCVar7;
  float10 fVar8;
  float10 fVar9;
  float10 fVar10;
  float local_28;
  
  if (g_SoundLockCount < 1) {
    g_CurrentFilename = "..\\sound\\sndmain.cpp";
    g_CurrentLineNumber = 2784;
    core_main_c_displayErrorAndQuit_FUN_004e4330("SfxSlot::compute - must be locked!");
  }
  if (this_ptr->sample == (CSfxSample *)0x0) {
    return 0;
  }
  if (this_ptr->is_active == 1) {
    engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"SFXDBG: sample = %s\n");
  }
  if ((this_ptr->playback_state != 0) && (0.0 <= (this_ptr->options).playback_position)) {
    if ((0.0 < delta_time) && (0.0 <= this_ptr->fade_time_remaining)) {
      if (this_ptr->fade_time_remaining <= delta_time) {
        if (ABS(this_ptr->stop_after_fade) != 0.0) goto LAB_00554712;
        (this_ptr->options).current_volume = this_ptr->fade_target_volume;
      }
      else {
        fVar1 = (this_ptr->options).current_volume;
        fVar2 = this_ptr->fade_time_remaining;
        fVar3 = (this_ptr->options).current_volume;
        this_ptr->fade_time_remaining = this_ptr->fade_time_remaining - delta_time;
        (this_ptr->options).current_volume =
             (delta_time / fVar2) * (this_ptr->fade_target_volume - fVar1) + fVar3;
      }
      *(byte *)&this_ptr->changed_flags = (byte)this_ptr->changed_flags | 8;
    }
    sound_sndmain_cpp_CSfxSlot_updateBoundPositionAndVelocity_FUN_00553f40(this_ptr);
    g_INT_02cf28b8 =
         sound_sndmain_cpp_getNearestListener_FUN_005571e0
                   ((this_ptr->options).position.x,(this_ptr->options).position.y,
                    (this_ptr->options).position.z);
    if (g_INT_02cf28bc != 0) {
      sound_sndmain_cpp_calculateVirtualSpeakerPositions_FUN_005526d0();
    }
    if ((this_ptr->options).delay_remaining == -1.0f) {
      if (this_ptr->is_active == 1) {
        engine_console_cpp_CConsole_printf_FUN_00441ff0
                  (g_CConsolePtr,"  auto computing delay...\n");
      }
      sound_sndmain_cpp_CSfxSlot_autoCalcDelayRemaining_FUN_00554390(this_ptr);
    }
    if (this_ptr->is_active == 1) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0
                (g_CConsolePtr,"  delayRemaining = %7.2fs\n",
                 (double)(this_ptr->options).delay_remaining);
    }
    this_ptr->effective_frequency = (this_ptr->options).base_frequency;
    if (this_ptr->is_active == 1) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0
                (g_CConsolePtr,"  freq = %5.2f\n",(double)this_ptr->effective_frequency);
    }
    if (((this_ptr->options).flags & 1) == 0) {
      fVar8 = (float10)(this_ptr->options).position.x -
              (float10)(&g_DOUBLE_02cf2828)[g_INT_02cf28b8];
      fVar9 = (float10)(this_ptr->options).position.y -
              (float10)(&g_DOUBLE_02cf2838)[g_INT_02cf28b8];
      fVar10 = (float10)(this_ptr->options).position.z -
               (float10)(&g_DOUBLE_02cf2848)[g_INT_02cf28b8];
      fVar1 = (float)SQRT(fVar10 * (float10)(double)fVar10 +
                          fVar9 * (float10)(double)fVar9 + fVar8 * (float10)(double)fVar8);
      if (this_ptr->is_active == 1) {
        engine_console_cpp_CConsole_printf_FUN_00441ff0
                  (g_CConsolePtr,"  distToEar = %7.2fs\n",(double)fVar1);
      }
      fVar2 = *(float *)((int)&g_CVector3d_02cf2858.x + g_INT_02cf28b8 * 4) -
              (this_ptr->options).velocity.x;
      fVar3 = *(float *)((int)&g_CVector3d_02cf2858.y + g_INT_02cf28b8 * 4) -
              (this_ptr->options).velocity.y;
      fVar4 = *(float *)((int)&g_CVector3d_02cf2858.z + g_INT_02cf28b8 * 4) -
              (this_ptr->options).velocity.z;
      if (fVar1 <= 0.0) {
        fVar1 = SQRT(fVar4 * fVar4 + fVar3 * fVar3 + fVar2 * fVar2);
      }
      else {
        fVar1 = (fVar4 * (float)fVar10 + fVar3 * (float)fVar9 + fVar2 * (float)fVar8) / fVar1;
      }
      local_28 = (fVar1 * g_FLOAT_00604240 + 1116.4f) / 1116.4f;
      if (this_ptr->is_active == 1) {
        engine_console_cpp_CConsole_printf_FUN_00441ff0
                  (g_CConsolePtr,"  doppler = %5.2f\n",(double)local_28);
      }
      if (local_28 < 1.0 / 4.0f) {
        local_28 = 1.0 / 4.0f;
      }
      if (4.0f < local_28) {
        local_28 = 4.0f;
      }
      if (this_ptr->is_active == 1) {
        engine_console_cpp_CConsole_printf_FUN_00441ff0
                  (g_CConsolePtr,"  doppler (clamped) = %5.2f\n",(double)local_28);
      }
      this_ptr->effective_frequency = this_ptr->effective_frequency * local_28;
    }
    else if (this_ptr->is_active == 1) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"  non spatialized\n");
    }
    sound_sndmain_cpp_CSfxSlot_computeDistancesToSpeakers_FUN_005540d0(this_ptr);
    sound_sndmain_cpp_CSfxSlot_computeChannelDelays_FUN_00554140(this_ptr);
    if (this_ptr->is_active == 1) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0
                (g_CConsolePtr,"  vol = %5.2f\n",(double)(this_ptr->options).current_volume);
    }
    sound_sndmain_cpp_CSfxSlot_computeChannelVolumes_FUN_00554250(this_ptr);
    if ((this_ptr->is_active == 1) && (iVar5 = 0, pCVar7 = this_ptr, 0 < g_AudioChannelCount)) {
      do {
        iVar6 = iVar5 + 1;
        engine_console_cpp_CConsole_printf_FUN_00441ff0
                  (g_CConsolePtr,"  channelVol[%d] = %5.2f\n",iVar5,
                   (double)((float)(1 << ((char)(this_ptr->sample->sample_info).bit_depth - 1U &
                                         0x1f)) * pCVar7->channel_volumes[0]));
        iVar5 = iVar6;
        pCVar7 = (CSfxSlot *)&(pCVar7->options).position;
      } while (iVar6 < g_AudioChannelCount);
    }
    if (this_ptr->effective_frequency < 1.0 / 20.0f) {
      this_ptr->effective_frequency = 1.0 / 20.0f;
    }
    if (20.0f < this_ptr->effective_frequency) {
      this_ptr->effective_frequency = 20.0f;
    }
    if (this_ptr->is_active == 1) {
      engine_console_cpp_CConsole_printf_FUN_00441ff0
                (g_CConsolePtr,"  effFreq = %5.2f\n",(double)this_ptr->effective_frequency);
    }
    return 1;
  }
  engine_console_cpp_CConsole_printf_FUN_00441ff0(g_CConsolePtr,"Killing %s in compute()\n");
LAB_00554712:
  sound_sndmain_cpp_CSfxSlot_kill_FUN_00555270(this_ptr);
  return 0;
}
