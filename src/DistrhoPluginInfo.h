#pragma once
#if defined(PROD_VOCE)||defined(PROD_TASTI)||defined(PROD_TOBE)||defined(PROD_JAM)
 #define PROD_RACK 1
#endif
#if   defined(PROD_VOCE)
 #define DISTRHO_PLUGIN_BRAND "Herta"
 #define DISTRHO_PLUGIN_NAME "Herta Voce"
 #define DISTRHO_PLUGIN_URI "urn:herta:voce"
 #define DISTRHO_PLUGIN_CLAP_ID "herta.voce"
 #define DISTRHO_PLUGIN_UNIQUE_ID HrtV
#elif defined(PROD_TASTI)
 #define DISTRHO_PLUGIN_BRAND "Herta"
 #define DISTRHO_PLUGIN_NAME "Herta Tasti"
 #define DISTRHO_PLUGIN_URI "urn:herta:tasti"
 #define DISTRHO_PLUGIN_CLAP_ID "herta.tasti"
 #define DISTRHO_PLUGIN_UNIQUE_ID HrtT
#elif defined(PROD_TOBE)
 #define DISTRHO_PLUGIN_BRAND "Herta"
 #define DISTRHO_PLUGIN_NAME "Herta Batteria"
 #define DISTRHO_PLUGIN_URI "urn:herta:batteria"
 #define DISTRHO_PLUGIN_CLAP_ID "herta.batteria"
 #define DISTRHO_PLUGIN_UNIQUE_ID HrtB
#elif defined(PROD_JAM)
 #define DISTRHO_PLUGIN_BRAND "Herta"
 #define DISTRHO_PLUGIN_NAME "Herta Jam"
 #define DISTRHO_PLUGIN_URI "urn:herta:jam"
 #define DISTRHO_PLUGIN_CLAP_ID "herta.jam"
 #define DISTRHO_PLUGIN_UNIQUE_ID HrtJ
#else
 #define DISTRHO_PLUGIN_BRAND "Herta"
 #define DISTRHO_PLUGIN_NAME "Herta"
 #define DISTRHO_PLUGIN_URI "urn:herta:guitar"
 #define DISTRHO_PLUGIN_CLAP_ID "herta.guitar"
 #define DISTRHO_PLUGIN_UNIQUE_ID HrtG
#endif
#ifdef PROD_TASTI
 #define DISTRHO_PLUGIN_CLAP_FEATURES "instrument", "synthesizer", "stereo"
 #define DISTRHO_PLUGIN_VST3_CATEGORIES "Instrument|Synth"
#else
 #define DISTRHO_PLUGIN_CLAP_FEATURES "audio-effect", "multi-effects", "stereo"
 #define DISTRHO_PLUGIN_VST3_CATEGORIES "Fx|Stereo"
#endif
#define DISTRHO_PLUGIN_BRAND_ID Hrta
#define DISTRHO_PLUGIN_HAS_UI 1
#define DISTRHO_PLUGIN_IS_RT_SAFE 1
#ifdef PROD_TASTI
 #define DISTRHO_PLUGIN_NUM_INPUTS 0
 #define DISTRHO_PLUGIN_IS_SYNTH 1
 #define DISTRHO_PLUGIN_WANT_MIDI_INPUT 1
#else
 #define DISTRHO_PLUGIN_NUM_INPUTS 2
#endif
#define DISTRHO_PLUGIN_NUM_OUTPUTS 2
#define DISTRHO_PLUGIN_WANT_PROGRAMS 1
#ifdef PROD_JAM
 #define DISTRHO_PLUGIN_WANT_TIMEPOS 1
#else
 #define DISTRHO_PLUGIN_WANT_TIMEPOS 0
#endif
#define DISTRHO_UI_USE_NANOVG 1
#define DISTRHO_UI_USER_RESIZABLE 1
#define DISTRHO_UI_DEFAULT_WIDTH 1080
#define DISTRHO_UI_DEFAULT_HEIGHT 684

#ifdef PROD_VOCE
 #define DISTRHO_PLUGIN_WANT_LATENCY 1
#endif
#ifdef PROD_RACK
 #define DISTRHO_PLUGIN_WANT_STATE 0
#else
 #define DISTRHO_PLUGIN_WANT_STATE 1
#endif
#define DISTRHO_UI_FILE_BROWSER 1
