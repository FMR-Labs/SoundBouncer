
#include "SoundBouncerGUI.h"
#include "IControls.h"
#include "../FMR_Library/FMR_Pedal/PedalFactory.h"

void SoundBouncerGUI::Build(iplug::igraphics::IGraphics* pGraphics, float x, float y, int slot, bool displayLed)
{
	using namespace iplug::igraphics;

	const IBitmap knobBitmap   = pGraphics->LoadBitmap(KNOB_NUM_FN, 101);
	const IBitmap switchBitmap = pGraphics->LoadBitmap(SWITCH_H_FN, 3);
	const IBitmap footswBitmap = pGraphics->LoadBitmap(FOOTSW_FN, 2);
	const IBitmap boitierBitmap = pGraphics->LoadBitmap(BOITIER_FN, 1);

	const IBitmap fondBitmap = pGraphics->LoadBitmap(SOUNDBOUNCER_FN, 1);

	auto at = [&](const IRECT& r) { return r.GetTranslated(x, y); };

	const IRECT boitier = at(IRECT(0, 0, 266, 535));
	const IRECT LedReverb = at(IRECT(0, 320, 92, 418));
	const IRECT LedDelay  = at(IRECT(174, 320, 266, 418));
	const IRECT faceAvant = at(IRECT(7, 48, 259, 528));

// 46 - 104 - 162 - 220
// 46 -    133    - 220
	const IRECT delayKnob   = at(IRECT(6, 68, 86, 148));
	const IRECT feedbackKnob  = at(IRECT(93, 68, 173, 148));
	const IRECT mixDKnob   = at(IRECT(180, 68, 260, 148));

	const IRECT sizeKnob = at(IRECT(6, 190, 86, 270));
	const IRECT FilterKnob = at(IRECT(93, 190, 173, 270));
	const IRECT mixRKnob = at(IRECT(180, 190, 260, 270));

	const IRECT reverbSwitch = at(IRECT(6, 277, 86, 357));
	const IRECT delaySwitch   = at(IRECT(180, 277, 260, 357));

	const IRECT footSw1 = at(IRECT(0, 414, 92, 512));
	const IRECT footSw2 = at(IRECT(174, 414, 266, 512));
  
	pGraphics->AttachControl(new IBitmapControl(boitier, boitierBitmap));
	pGraphics->AttachControl(new ILEDControl(LedReverb, LedRouge), slot + SdBr_kCtrlLED_reverb + kNumStartLED);
	pGraphics->AttachControl(new ILEDControl(LedDelay, LedRouge),  slot + SdBr_kCtrlLED_delay  + kNumStartLED);
	pGraphics->AttachControl(new IBitmapControl(faceAvant, fondBitmap));

	pGraphics->AttachControl(new IBKnobControl(delayKnob,   knobBitmap, slot + SdBr_kDelay));
	pGraphics->AttachControl(new IBKnobControl(feedbackKnob,  knobBitmap, slot + SdBr_kFeedback));
	pGraphics->AttachControl(new IBKnobControl(mixDKnob,   knobBitmap, slot + SdBr_kMixD));

	pGraphics->AttachControl(new IBKnobControl(sizeKnob, knobBitmap,   slot + SdBr_kSize));
	pGraphics->AttachControl(new IBKnobControl(FilterKnob, knobBitmap, slot + SdBr_kFilter));
	pGraphics->AttachControl(new IBKnobControl(mixRKnob, knobBitmap,   slot + SdBr_kMixR));

	pGraphics->AttachControl(new IBKnobControl(reverbSwitch, switchBitmap, slot + SdBr_kTypeR, EDirection::Horizontal));
	pGraphics->AttachControl(new IBKnobControl(delaySwitch,  switchBitmap, slot + SdBr_kTypeD,  EDirection::Horizontal));

	pGraphics->AttachControl(new IBSwitchControl(footSw1, footswBitmap, slot + SdBr_kFootSw1));
	pGraphics->AttachControl(new IBSwitchControl(footSw2, footswBitmap, slot + SdBr_kFootSw2));
}

PEDAL_FACTORY(SoundBouncer, SoundBouncerDSP, SoundBouncerGUI)