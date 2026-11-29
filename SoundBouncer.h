#pragma once

#include "IPlug_include_in_plug_hdr.h"
#include "SoundBouncerDSP.h"

using namespace iplug;
using namespace igraphics;

const int kNumPresets = 1;

class SoundBouncer final : public Plugin
{
public:
  SoundBouncer(const InstanceInfo& info);
  ~SoundBouncer() override = default;

  void OnIdle() override;

#if IPLUG_DSP
  void ProcessBlock(sample** inputs, sample** outputs, int nFrames) override;
  void OnReset() override;

private:
  SoundBouncerDSP mDSP;
#endif
};
