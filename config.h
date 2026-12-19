#define PLUG_NAME "Sound Bouncer"
#define PLUG_MFR "FMR-Labs"
#define PLUG_VERSION_HEX 0x00010101
#define PLUG_VERSION_STR "1.1.1"
#define PLUG_UNIQUE_ID 'SdBr'
#define PLUG_MFR_ID 'FMRL'
#define PLUG_URL_STR "https://github.com/FMR-Labs"
#define PLUG_EMAIL_STR "FMRLabsVST@gmail.com"
#define PLUG_COPYRIGHT_STR "Copyright 2026 FMR Labs"
#define PLUG_CLASS_NAME SoundBouncer

#define BUNDLE_NAME "Sound Bouncer"
#define BUNDLE_MFR "FMR-Labs"
#define BUNDLE_DOMAIN "com"

#define SHARED_RESOURCES_SUBPATH "Sound Bouncer"

#define PLUG_CHANNEL_IO "1-1 2-2"

#define PLUG_LATENCY 0
#define PLUG_TYPE 0
#define PLUG_DOES_MIDI_IN 0
#define PLUG_DOES_MIDI_OUT 0
#define PLUG_DOES_MPE 0
#define PLUG_DOES_STATE_CHUNKS 0
#define PLUG_HAS_UI 1
#define PLUG_WIDTH 266
#define PLUG_HEIGHT 536
#define PLUG_FPS 30
#define PLUG_SHARED_RESOURCES 0
#define PLUG_HOST_RESIZE 0
#define PLUG_RESIZABLE 0

#define AUV2_ENTRY SoundBouncer_Entry
#define AUV2_ENTRY_STR "SoundBouncer_Entry"
#define AUV2_FACTORY SoundBouncer_Factory
#define AUV2_VIEW_CLASS SoundBouncer_View
#define AUV2_VIEW_CLASS_STR "SoundBouncer_View"

#define VST3_SUBCATEGORY "Fx|Delay"

#define CLAP_MANUAL_URL "https://github.com/FMR-Labs/SoundBouncer"
#define CLAP_SUPPORT_URL "https://github.com/FMR-Labs/SoundBouncer"
#define CLAP_DESCRIPTION "Big Fuzz. Bigger Possibilities."
#define CLAP_FEATURES "audio-effect", "delay", "reverb", "mono", "stereo"

#define APP_NUM_CHANNELS 2
#define APP_N_VECTOR_WAIT 0
#define APP_MULT 1
#define APP_COPY_AUV3 0
#define APP_SIGNAL_VECTOR_SIZE 64

#define KNOB_NUM_FN		"../FMR_Library/img/Bardo_Knob_45x45_101pos.png"
#define SWITCH_H_FN		"../FMR_Library/img/MB_SWITCH_3_58x68.png"

#define FOOTSW_FN 		"../FMR_Library/img/footsw.png"
#define BOITIER_FN 		"../FMR_Library/img/Boitier2.png"

#define SOUNDBOUNCER_FN	"../FMR_Library/img/SoundBouncer.png"
