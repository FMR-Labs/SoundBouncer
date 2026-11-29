#pragma once

#include "IPlug_include_in_plug_hdr.h"
#include "../FMR_Library/FMR_Lib/FMR_DSP_float.h"

#include "../FMR_Library/FMR_Pedal/IPedal.h"
#include "../FMR_Library/FMR_Pedal/PedalConst.h"

#include "../FMR_Library/FMR_Delay/FMR_Delay.h"
#include "../FMR_Library/FMR_Reverb/FMR_Reverb.h"

#include <memory>
#include <array>

#define SOUND_BOUNCER_NB_CHANNELS 2

enum SdBr_EParams
{
	SdBr_kDelay = 0,
	SdBr_kFeedback,
	SdBr_kMixD,
	SdBr_kSize,
	SdBr_kFilter,
	SdBr_kMixR,
	SdBr_kTypeR,
	SdBr_kTypeD,
	SdBr_kFootSw1,
	SdBr_kFootSw2,
	SdBr_kNumParams
};

enum SdBr_EControlTags
{
	SdBr_kCtrlLED_reverb = 0,
	SdBr_kCtrlLED_delay,
	SdBr_kNumLeds
};

template <typename T> class FMR_RateAdapter;

class DelayStereo;

class Reverb_SC;
class Reverb_Plate;
class Reverb_Spring;

typedef struct
{
	
} SoundBouncer_Channel;

class SoundBouncerDSP : public IPedal
{
public:
  struct Parameters
  {
    float delay_Tap = 10000.f;
	float FeedBack = 0.5f;
	float MixDelay = 0.5f;
	
	float KrSize = 0.1f;
	float FreqRevFilter_LP = 5000.0f;
	float FreqRevFilter_HP = 100.0f;
	float MixReverb = 0.5f;
	float MixDry = 0.9f;
	
	float delay_Mul = 1.0f;
	unsigned short int Mode = 0;
	
    unsigned short int footSw1 = 1;
    unsigned short int footSw2 = 1;
  };

  SoundBouncerDSP();
  ~SoundBouncerDSP();

  SoundBouncerDSP(const SoundBouncerDSP&) = delete;
  SoundBouncerDSP& operator=(const SoundBouncerDSP&) = delete;

  void Reset(double sampleRate, int blockSize);

  void ProcessBlock(iplug::sample** inputs, iplug::sample** outputs, int nFrames, int nChans, double bpm);

  int GetLatency() const;

  // IPedal (utilisé par le board : moteur seul, 48 kHz, en place)
  const char* Id() const override { return "SoundBouncer"; }
  
  int NumParams() const override { return SdBr_kNumParams; }
  int NumLeds() const override { return SdBr_kNumLeds; }

  const char* ParamName(int k) const override;
  float ParamDefault(int k) const override;
  void SetParam(int k, float norm) override;
  void ResetEngine() override;
  void Process(iplug::sample** io, int nFrames, int nChans) override
  {
    ProcessEngine(io, io, nFrames, nChans, mParams);
  }

  void SetLed(int led, float color, float value, int decay);
  float GetLedColor(int led);
  float GetLedValue(int led);
  int GetLedDecay(int led);
  
  void setDisplayedLed(bool value) {displayedLed = value;}

private:
  void ProcessEngine(iplug::sample** inputs, iplug::sample** outputs, int nFrames, int nChans, const Parameters& params);

  Parameters mParams;
  std::unique_ptr<FMR_RateAdapter<iplug::sample>> mRate;

  std::unique_ptr<DelayStereo> mDelayStereo;
  bool activateDelay = false;
  float bpmFromDAW = 60.f;
  float cptLedDelay = 0.f; 

  std::unique_ptr<Reverb3> mReverb;
  bool activateReverb = false;

  bool displayedLed = false;
  
  struct myLed
  {
      float color = 0.0f;
      float value = 0.0f;
      int decay = 1;
  };
  std::array<myLed, SdBr_kNumLeds> pedalLed;
};
