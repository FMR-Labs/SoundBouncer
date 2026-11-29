
#include "SoundBouncer.h"

#include "IPlug_include_in_plug_src.h"
#include "IControls.h"

#include "SoundBouncerGUI.h"
#include "../FMR_Library/FMR_Lib/FMR_ConvPot.h"

#include <algorithm>

// utiliser struct Parameters et SoundBouncerDSP::SetParam pour ne pas dupliquer les infos ?
SoundBouncer::SoundBouncer(const InstanceInfo& info) : iplug::Plugin(info, MakeConfig(SdBr_kNumParams, kNumPresets))
{
  GetParam(SdBr_kDelay)->InitInt("Delay", 2048, 0, 4095);
  GetParam(SdBr_kFeedback)->InitInt("Feedback", 2048, 0, 4095);
  GetParam(SdBr_kMixD)->InitInt("Mix Delay", 2048, 0, 4095);
  
  GetParam(SdBr_kSize)->InitInt("Size", 2048, 0, 4095);
  GetParam(SdBr_kFilter)->InitInt("Filter", 2048, 0, 4095);
  GetParam(SdBr_kMixR)->InitInt("Mix Reverb", 2048, 0, 4095);
  
  GetParam(SdBr_kTypeR)->InitInt("Type Reverb", 0, 0, 2);
  GetParam(SdBr_kTypeD)->InitInt("Type Delay", 0, 0, 2);

  GetParam(SdBr_kFootSw1)->InitInt("Foot Switch 1", 1, 0, 1);
  GetParam(SdBr_kFootSw2)->InitInt("Foot Switch 2", 1, 0, 1);
  
#if IPLUG_EDITOR
  mMakeGraphicsFunc = [&]()
  {
    return MakeGraphics(*this, PLUG_WIDTH, PLUG_HEIGHT, PLUG_FPS, GetScaleForScreen(PLUG_WIDTH, PLUG_HEIGHT));
  };

  mLayoutFunc = [&](IGraphics* pGraphics)
  {
    pGraphics->AttachCornerResizer(EUIResizerMode::Scale, false);
    pGraphics->AttachPanelBackground(COLOR_GRAY);
    SoundBouncerGUI::Build(pGraphics, 0.f, 0.f, 0, true);
	mDSP.setDisplayedLed(true);
  };
#endif
}

void SoundBouncer::OnIdle()
{
#if IPLUG_EDITOR
  if (!GetUI()) return;
  
  for(int l = 0; l < SdBr_kNumLeds ; l++ )
  {
    if ( auto* led = dynamic_cast<ILEDControl*>( GetUI()->GetControlWithTag( kNumStartLED + l) ) )
	{
      float value = GetBypassed() ? 0.0f : mDSP.GetLedValue(l);
      led->SetValue(value);
      if (value != 0.0f)
      {
          led->TriggerWithDecay(mDSP.GetLedDecay(l));
      }
      led->SetHue(mDSP.GetLedColor(l));
      led->SetDirty(true);
    }
  }

#endif
}

#if IPLUG_DSP

void SoundBouncer::OnReset()
{
  mDSP.Reset(GetSampleRate(), std::max(GetBlockSize(), 64));
  SetLatency(mDSP.GetLatency());
}

void SoundBouncer::ProcessBlock(sample** inputs, sample** outputs, int nFrames)
{
  const int nChans = std::min(NOutChansConnected(),SOUND_BOUNCER_NB_CHANNELS);

  // Conversion unique : SoundBouncerDSP::SetParam (partagée avec le board).
  // lecture de tous les knobs et conversion (mise à l'échelle)
  for (int k = 0; k < mDSP.NumParams(); k++)
    mDSP.SetParam(k, static_cast<float>(GetParam(k)->GetNormalized()));

  double bpm = GetTempo();
  
  mDSP.ProcessBlock(inputs, outputs, nFrames, nChans, bpm);  
}

#endif
