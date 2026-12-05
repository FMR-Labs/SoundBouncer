
#include "SoundBouncerDSP.h"

#include "../FMR_Library/FMR_Lib/FMR_Resampler.h"
#include "../FMR_Library/FMR_Lib/FMR_ConvPot.h"

#define _Noire_			0
#define _CrochePointe_	1
#define _Croche_		2

using iplug::sample;

namespace
{
  // Ordre = EParams du VST3 autonome. Noms stables : ne jamais les renommer.
  constexpr const char* kParamNames[] = { "Delay", "Feedback", "MixD", "Size", "Filter", "MixR", "TypeD", "TypeR", "footSw1", "footSw2"};
  // Valeurs initiales de SoundBouncer.cpp, normalisées 0..1.
  // valeurs redondantes avec Parameters dans SoundBouncerDPS.h ! Est-ce que l'on peut se passer de l'un ou de l'autres ?
  constexpr float kParamDefaults[] = { 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0, 0, 1, 1 };

  inline float Clamp01(float val) { return std::clamp(val, 0.0f, 1.0f); }
  inline int Steps(float val, int n) { return static_cast<int>(std::lround(Clamp01(val) * n)); }
}

SoundBouncerDSP::SoundBouncerDSP()
{
  mDelayStereo = std::make_unique<DelayStereo>();
  mReverb = std::make_unique<Reverb3>();

  mRate = std::make_unique<FMR_RateAdapter<sample>>();
}

SoundBouncerDSP::~SoundBouncerDSP() = default;

void SoundBouncerDSP::Reset(double sampleRate, int blockSize)
{
  // Le moteur tourne à 48 kHz ; le resampler adapte la fréquence du host.
  mRate->Init(sampleRate, std::max(blockSize, 64));
  ResetEngine();
}

void SoundBouncerDSP::ResetEngine()
{
}

int SoundBouncerDSP::GetLatency() const
{
  return mRate->Latency();
}

void SoundBouncerDSP::SetLed(int led, float color, float value, int decay)
{
    pedalLed[led].color = color;
    pedalLed[led].value = value;
    pedalLed[led].decay = decay;
}

float SoundBouncerDSP::GetLedColor(int led)
{
    return pedalLed[led].color;
}

float SoundBouncerDSP::GetLedValue(int led)
{
    return pedalLed[led].value;
}

int SoundBouncerDSP::GetLedDecay(int led)
{
    return pedalLed[led].decay;
}

const char* SoundBouncerDSP::ParamName(int k) const
{
  return (k >= 0 && k < SdBr_kNumParams) ? kParamNames[k] : "";
}

float SoundBouncerDSP::ParamDefault(int k) const
{
  return (k >= 0 && k < SdBr_kNumParams) ? kParamDefaults[k] : 0.5f;
}

void SoundBouncerDSP::SetParam(int k, float val)
{
  switch (k)
  {
    case SdBr_kDelay:	// delay : 75 to 1000ms => 3600 to 48500
						mParams.delay_Tap = 3600.f + 44900.f * PotCurve_0_23[ static_cast<unsigned short int>(Steps(val, 4095)) ];
						break;
    case SdBr_kFeedback:// feedback : 0 to 90%
						mParams.FeedBack = 0.9f * PotCurve_0_23[ static_cast<unsigned short int>(Steps(val, 4095)) ];
						break;
    case SdBr_kMixD:	// Mix : 0 to 80%
						mParams.MixDelay = 0.8f * PotCurve_0_23[ static_cast<unsigned short int>(Steps(val, 4095)) ];
						break;
						
    case SdBr_kSize:	// Reverb size
						mParams.KrSize = PotCurve_0_23[ static_cast<unsigned short int>(Steps(val, 4095)) ];
						break;
    case SdBr_kFilter:	// LP = de 500 à 5KHz  avec courbe 0-10%-100%
						// HP = de  50 à 500Hz avec courbe 100-10%-0
						mParams.FreqRevFilter_LP = 500.0f + 4500.0f * ( 1.0f - PotCurve_0_10[ 4095 - static_cast<unsigned short int>(Steps(val, 4095)) ] );
						mParams.FreqRevFilter_HP = 50.0f + 450.0f * PotCurve_0_10[ static_cast<unsigned short int>(Steps(val, 4095)) ];
						break;
    case SdBr_kMixR:	// Mix
						mParams.MixReverb = 1.0f - PotCurve_0_40[ 4095 - static_cast<unsigned short int>(Steps(val, 4095)) ];
						mParams.MixDry    = 1.0f - PotCurve_0_10[ static_cast<unsigned short int>(Steps(val, 4095)) ];
						break;

    case SdBr_kTypeR:	// reverb type
						switch( Steps(val, 2) )
						{
							default :
							case 0 :	mParams.Mode = _HALL_;		break;
							case 1 :	mParams.Mode = _PLATE_;		break;
							case 2 :	mParams.Mode = _SPRING_;	break;
						}
						break;

    case SdBr_kTypeD:	// delay divider
						switch( Steps(val, 2) )
						{
							default :
							case 0 :	mParams.delay_Mul = 1.0f;		break;
							case 1 :	mParams.delay_Mul = 0.666666f;	break;
							case 2 :	mParams.delay_Mul = 0.5f;		break;
						}
						break;

    case SdBr_kFootSw1:	mParams.footSw1 = Steps(val, 1); break;
    case SdBr_kFootSw2:	mParams.footSw2 = Steps(val, 1); break;
    default: break;
  }
}
	
void SoundBouncerDSP::ProcessBlock( sample** inputs, sample** outputs, int nFrames, int nChans, double bpm )
{
	
  bpmFromDAW = (float)bpm;
  
  if (mRate->Active())
  {
    // Host -> 48 kHz -> moteur -> host, par tranches <= MaxBlock().
    for (int done = 0; done < nFrames; )
    {
      const int n = std::min(nFrames - done, mRate->MaxBlock());

      sample* in[SOUND_BOUNCER_NB_CHANNELS];
      sample* out[SOUND_BOUNCER_NB_CHANNELS];

      for (int c = 0; c < nChans; c++)
      {
        in[c] = inputs[c] + done;
        out[c] = outputs[c] + done;
      }

      const int n48 = mRate->ToEngine(in, n, nChans);
      ProcessEngine(mRate->Planar(), mRate->Planar(), n48, nChans, mParams);
      mRate->FromEngine(n48, out, n, nChans);

      done += n;
    }
  }
  else
  {
    ProcessEngine(inputs, outputs, nFrames, nChans, mParams);
  }
}

void SoundBouncerDSP::ProcessEngine(sample** inputs, sample** outputs, int nFrames, int nChans, const Parameters& params)
{
  float inputL, inputR;
  float VoutDelayL,  VoutDelayR;
  float VoutReverbL, VoutReverbR;
  
  // send filter and mode to reverb
  mReverb->SetEq(mParams.FreqRevFilter_HP, mParams.FreqRevFilter_LP);
  mReverb->Request(mParams.Mode);

  float tapFromDaw = mParams.delay_Mul * 48000.f * 60.f / bpmFromDAW;
  if( tapFromDaw > 48000.f)	tapFromDaw = 48000.f;
  if( tapFromDaw < 3600.f)	tapFromDaw = 3600.f;
  bool tapDrivenByDaw = false;
  if( mParams.delay_Tap > 48000.f)
  {
	  mParams.delay_Tap = tapFromDaw;
	  tapDrivenByDaw = true;
  }
  
  for (int s = 0; s < nFrames; s++)
  {
	// gestion des LEDs
    if( params.footSw2 == 1 )
	{
		activateDelay = true;

		cptLedDelay += 1.0f;
		if ( cptLedDelay > mParams.delay_Tap )
			cptLedDelay = 0.0f;
		if ( cptLedDelay < (mParams.delay_Tap * 0.5f) )
		{
			if( tapDrivenByDaw )	SetLed(SdBr_kCtrlLED_delay, LedRouge, 1.0f, 0);
			else					SetLed(SdBr_kCtrlLED_delay, LedBleue, 1.0f, 0);
		}
		else
			SetLed(SdBr_kCtrlLED_delay, LedBleue, 0.0f, 0);
	}
	else
	{
		activateDelay = false;
		SetLed(SdBr_kCtrlLED_delay, LedBleue, 0.0f, 0);
	}
	
    if( params.footSw1 == 1 )
	{
		activateReverb = true;
		SetLed(SdBr_kCtrlLED_reverb, LedBleue, 1.0f, 0);
	}
	else
	{
		activateReverb = false;
		SetLed(SdBr_kCtrlLED_reverb, LedBleue, 0.0f, 0);
	}
	
	inputL = inputs[0][s];
	if( nChans > 1 )	inputR = inputs[1][s];
	else				inputR = 0.0f;

	mDelayStereo->Process( inputL, inputR, &VoutDelayL, &VoutDelayR, mParams.delay_Tap, mParams.MixDelay, mParams.FeedBack, activateDelay );
	mReverb->Process( VoutDelayL, VoutDelayR, &VoutReverbL, &VoutReverbR, mParams.KrSize, mParams.MixReverb, mParams.MixDry, activateReverb );

	// send to output
	outputs[0][s] = VoutReverbL;
	outputs[1][s] = VoutReverbR;

  }
}
