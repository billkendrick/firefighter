/*
  Firefighter Display List Interrupt routines

  Firefighting game for the Atari 8-bit
  Bill Kendrick <bill@newbreedsoftware.com>
  https://www.newbreedsoftware.com/firefighter/

  2023-08-13 - 2026-12-15
*/

#include <atari.h>
#include "dli.h"
#include "page6.h"

void * OLDVEC;

/* Local function prototypes */
void dli_game1(void);
void dli_game2(void);
void dli_title1(void);
void dli_title2(void);
void dli_title3(void);

/* --- Game screen DLIs --- */

/* Initial DLI for game screen
   (it chains to `dli_game1()`, which chains to `dli_game2()`,
   which chains back to `dli_game1()`, etc.).
   After the initial title and status line at the top, the rest
   of the screen is tile graphics.
*/
void dli_game(void) {
  asm("pha");

  asm("lda %w", (unsigned)&PAGE6.font_top);
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.chbase);

  /* Different color palette for the game area */
  asm("lda %w", (unsigned)&PAGE6.color_green); // <== Medium green
  asm("sta %w", (unsigned)&GTIA_WRITE.colpf1);

  asm("lda %w", (unsigned)&PAGE6.color_blue); // <== Medium blue
  asm("sta %w", (unsigned)&GTIA_WRITE.colpf2);

  asm("lda %w", (unsigned)&PAGE6.color_bak); // <== Background color (black)
  asm("sta %w", (unsigned)&GTIA_WRITE.colbk);

  /* N.B. Start with the 2nd one */
  asm("lda # <%v", dli_game2);
  asm("sta %w", (unsigned)&OS.vdslst);
  asm("lda # >%v", dli_game2);
  asm("sta %w", ((unsigned)&OS.vdslst) + 1);

  asm("pla");
  asm("rti");
}

/* Game screen DLI, for lines showing the top half of the
   multicolor graphics tiles; chains to `dli_game2()`
*/
void dli_game1(void) {
  /* Push registers */
  asm("pha");
  asm("txa");
  asm("pha");

  asm("sta %w", (unsigned)&ANTIC.wsync);

  /* Get hue for fire */
  asm("lda %w", (unsigned)&OS.rtclok[2]);
  asm("and %w", (unsigned)&PAGE6.fire_flicker); // Truncate high bits (0x0F in normal situations)
  asm("adc %w", (unsigned)&PAGE6.color_fire); // Add yellow
  asm("tax");

  /* 1st Row */

  /* - set font (1st row) */
  asm("lda %w", (unsigned)&PAGE6.font_top);
  asm("sta %w", (unsigned)&ANTIC.chbase);

  /* - color gradient (1st row) */
  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);

  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);

  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);

  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");

  /* Chain to the next "2nd row" DLI */
  asm("lda # <%v", dli_game2);
  asm("sta %w", (unsigned)&OS.vdslst);
  asm("lda # >%v", dli_game2);
  asm("sta %w", ((unsigned)&OS.vdslst) + 1);

  /* Pop registers & return */

  asm("pla");
  asm("tax");
  asm("pla");

  asm("rti");
}

/* Game screen DLI, for lines showing the bottom half of the
   multicolor graphics tiles; chains back to `dli_game1()`
*/
void dli_game2(void) {
  /* Push registers */
  asm("pha");
  asm("txa");
  asm("pha");

  asm("sta %w", (unsigned)&ANTIC.wsync);

  /* Get hue for fire */
  asm("lda %w", (unsigned)&OS.rtclok[2]);
  asm("and %w", (unsigned)&PAGE6.fire_flicker); // Truncate high bits (0x0F in normal situations)
  asm("adc %w", (unsigned)&PAGE6.color_fire); // Add yellow
  asm("adc #8");
  asm("tax");

  /* 2nd Row */

  /* - set font (2nd row) */
  asm("lda %w", (unsigned)&PAGE6.font_bot);
  asm("sta %w", (unsigned)&ANTIC.chbase);

  /* - color gradient (1st row) */
  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);

  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);

  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);

  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");

  /* Chain to the next "1st row" DLI */
  asm("lda # <%v", dli_game1);
  asm("sta %w", (unsigned)&OS.vdslst);
  asm("lda # >%v", dli_game1);
  asm("sta %w", ((unsigned)&OS.vdslst) + 1);

  /* Pop registers & return */

  asm("pla");
  asm("tax");
  asm("pla");

  asm("rti");
}

/* Game screen VBI, resetting to the main `dli_game()` DLI
   when the screen starts over; also handles animation
*/
void dli_vbi_game(void) {
  /* Start display with the first DLI */
  asm("lda # <%v", dli_game);
  asm("sta %w", (unsigned)&OS.vdslst);
  asm("lda # >%v", dli_game);
  asm("sta %w", ((unsigned)&OS.vdslst) + 1);

  /* Flip between the game character sets */
  asm("lda %w", (unsigned)&OS.rtclok[2]);
  asm("lsr"); // Slow it down
  asm("lsr");
  asm("and %w", (unsigned)&PAGE6.anim); // Truncate all but "8" bit (0x08 in normal situations)
  asm("adc %w", (unsigned)&PAGE6.font); // Add the character set base (is there a better way of doing this? -bjk 2023.08.13)
  asm("adc #2"); // Add offset into top-half font
  asm("sta %w", (unsigned)&PAGE6.font_top); // Store it, for the main DLI and DLI #1 to use
  asm("adc #4"); // Add more offset into bottom-half font
  asm("sta %w", (unsigned)&PAGE6.font_bot); // Store it, for DLI #2 to use

  asm("jmp (%v)", OLDVEC);
}


/* --- Title screen DLIs --- */

/* Initial DLI for title screen
   (it chains to `dli_title1()`, which chains to `dli_title2()`,
   which chains to `dli_title3()`, which chains back to `dli_title1()`,
   etc.).

   The title screen (unlike the game screen) is made up of a text line,
   followed by two tile graphics lines, which repeats a few times.
*/
void dli_title(void) {
  asm("pha");

  asm("sta %w", (unsigned)&ANTIC.wsync);

  /* Color palette for the text zones of the title area */
  asm("lda #%b", (unsigned)DEF_COLOR_RED);
  asm("sta %w", (unsigned)&GTIA_WRITE.colpf0);

  asm("lda #%b", (unsigned)DEF_COLOR_GREEN);
  asm("sta %w", (unsigned)&GTIA_WRITE.colpf1);

  asm("lda #%b", (unsigned)DEF_COLOR_BLUE);
  asm("sta %w", (unsigned)&GTIA_WRITE.colpf2);

  asm("lda #0"); /* black */
  asm("sta %w", (unsigned)&GTIA_WRITE.colbk);

  asm("lda # <%v", dli_title1);
  asm("sta %w", (unsigned)&OS.vdslst);
  asm("lda # >%v", dli_title1);
  asm("sta %w", ((unsigned)&OS.vdslst) + 1);

  asm("pla");
  asm("rti");
}

/* Title screen DLI, for lines showing the top half of the
   multicolor graphics tiles; chains to `dli_title2()`
*/
void dli_title1(void) {
  /* Push registers */
  asm("pha");
  asm("txa");
  asm("pha");

  asm("sta %w", (unsigned)&ANTIC.wsync);

  /* Get hue for fire */
  asm("lda %w", (unsigned)&OS.rtclok[2]);
  asm("and %w", (unsigned)&PAGE6.fire_flicker); // Truncate high bits (0x0F in normal situations)
  asm("adc %w", (unsigned)&PAGE6.color_fire); // Add yellow
  asm("tax");

  /* 1st Row */

  /* - set font (1st row) */
  asm("lda %w", (unsigned)&PAGE6.font_top);
  asm("sta %w", (unsigned)&ANTIC.chbase);

  /* - color gradient (1st row) */
  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);

  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);

  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);

  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");

  /* Chain to the next "2nd row" DLI */
  asm("lda # <%v", dli_title2);
  asm("sta %w", (unsigned)&OS.vdslst);
  asm("lda # >%v", dli_title2);
  asm("sta %w", ((unsigned)&OS.vdslst) + 1);

  /* Pop registers & return */

  asm("pla");
  asm("tax");
  asm("pla");

  asm("rti");
}

/* Title screen DLI, for lines showing the bottom half of the
   multicolor graphics tiles; chains to `dli_title3()`
*/
void dli_title2(void) {
  /* Push registers */
  asm("pha");
  asm("txa");
  asm("pha");

  asm("sta %w", (unsigned)&ANTIC.wsync);

  /* Get hue for fire */
  asm("lda %w", (unsigned)&OS.rtclok[2]);
  asm("and %w", (unsigned)&PAGE6.fire_flicker); // Truncate high bits (0x0F in normal situations)
  asm("adc %w", (unsigned)&PAGE6.color_fire); // Add yellow
  asm("adc #8");
  asm("tax");

  /* 2nd Row */

  /* - set font (2nd row) */
  asm("lda %w", (unsigned)&PAGE6.font_bot);
  asm("sta %w", (unsigned)&ANTIC.chbase);

  /* - color gradient (1st row) */
  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);

  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);

  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);

  asm("stx %w", (unsigned)&GTIA_WRITE.colpf3);
  asm("inx");
  asm("inx");

  /* Chain to the next "status text row" DLI */
  asm("lda # <%v", dli_title3);
  asm("sta %w", (unsigned)&OS.vdslst);
  asm("lda # >%v", dli_title3);
  asm("sta %w", ((unsigned)&OS.vdslst) + 1);

  /* Pop registers & return */

  asm("pla");
  asm("tax");
  asm("pla");

  asm("rti");
}

/* Title screen DLI, for lines showing status text;
   chains back to `dli_title1()`
*/
void dli_title3(void) {
  /* Push registers */
  asm("pha");

  /* set font (text) */
  asm("lda %w", (unsigned)&OS.chbas);
  asm("sta %w", (unsigned)&ANTIC.chbase);

  /* Chain to the next "1st row" DLI */
  asm("lda # <%v", dli_title1);
  asm("sta %w", (unsigned)&OS.vdslst);
  asm("lda # >%v", dli_title1);
  asm("sta %w", ((unsigned)&OS.vdslst) + 1);

  /* Pop registers & return */

  asm("pla");

  asm("rti");
}

/* Title screen VBI, resetting to the main `dli_title()` DLI
   when the screen starts over; also handles animation
*/
void dli_vbi_title(void) {
  /* Start display with the first DLI */
  asm("lda # <%v", dli_title);
  asm("sta %w", (unsigned)&OS.vdslst);
  asm("lda # >%v", dli_title);
  asm("sta %w", ((unsigned)&OS.vdslst) + 1);

  /* Flip between the title character sets */
  asm("lda %w", (unsigned)&OS.rtclok[2]);
  asm("lsr"); // Slow it down
  asm("lsr");
  asm("and #%b", (unsigned)ANIM_ENABLE); // Truncate all but "8" bit (0x08 in normal situations)
  asm("adc %w", (unsigned)&PAGE6.font); // Add the character set base (is there a better way of doing this? -bjk 2023.08.13)
  asm("adc #2"); // Add offset into top-half font
  asm("sta %w", (unsigned)&PAGE6.font_top); // Store it, for the main DLI and DLI #1 to use
  asm("adc #4"); // Add more offset into bottom-half font
  asm("sta %w", (unsigned)&PAGE6.font_bot); // Store it, for DLI #2 to use

  asm("jmp (%v)", OLDVEC);
}


#ifdef DISK

/* --- High score table DLI --- */

void hs_dli(void) {
  asm("pha");

  asm("lda #10");

  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&GTIA_WRITE.colpf1);
  asm("adc #2");

  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&GTIA_WRITE.colpf1);
  asm("adc #2");

  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&GTIA_WRITE.colpf1);
  asm("sbc #2");

  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&GTIA_WRITE.colpf1);
  asm("sbc #2");

  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&ANTIC.wsync);
  asm("sta %w", (unsigned)&GTIA_WRITE.colpf1);
  asm("sbc #2");

  asm("pla");
  asm("rti");
}

#endif

