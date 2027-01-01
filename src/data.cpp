// dati incorporati: campioni, ampli, grafica
#if defined(__APPLE__)
 #define SEC ".const_data\n"
 #define US "_"
 #define ENDS ".text\n"
#elif defined(_WIN32)
 #define SEC ".section .rdata,\"dr\"\n"
 #define US ""
 #define ENDS ".text\n"
#else
 #define SEC ".section .rodata\n"
 #define US ""
 #define ENDS ".text\n"
#endif
#define INC(n,f) __asm__(SEC ".globl " US #n "\n.balign 16\n" US #n ":\n.incbin \"" SRC_DIR "/" f "\"\n.byte 0\n" ENDS);
#ifndef PROD_RACK
INC(tb_amps,"amps.bin")
#endif
#ifdef TB_GFX
INC(tb_gfx,GFX_FILE)
#endif
#ifdef PROD_JAM
INC(tb_bank,"bank.bin")
#define STB_VORBIS_NO_PUSHDATA_API
#define STB_VORBIS_NO_STDIO
extern "C" {
#include "stb_vorbis.c"
}
#endif
