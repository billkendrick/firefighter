/*
  Firefighter title screen

  Firefighting game for the Atari 8-bit
  Bill Kendrick <bill@newbreedsoftware.com>
  https://www.newbreedsoftware.com/firefighter/

  2023-08-13 - 2026-12-26
*/

#include <atari.h>
#include <peekpoke.h>
#include <string.h>
#include "page6.h"
#include "title.h"
#include "shapes.h"
#include "draw_text.h"
#include "dli.h"
#include "game.h"
#include "score.h"
#include "config.h"

extern unsigned char fonttext_data[];
extern unsigned char fontshap_data[];
extern unsigned char scr_mem[];
extern unsigned char levels_data[];
extern unsigned char * dlist;

extern char level;
extern char main_stick;
extern unsigned long int high_score;
extern char high_score_name[4];

#define draw_item(pos,c) POKE(scr_mem + pos, c); POKE(scr_mem + pos + 1, c + 1);

/* A thin | shape on the right side of a character,
   to prefix ahead of inverse video text (that would
   normally have a non-inverse space); since font is 7x7
   and up against the left side of characters, this lets
   us "contain" the text pixels, so they don't "spill out" */
#define INV_PREFIX_BAR 64

/* Local function prototypes */
void show_controls(void);

/* Where in screen memory (`src_mem`) different parts of the
   display are stored */
/* "NBS Presents" -- GRAPHICS 0 (40 bytes) */
/* "FIREFIGHTER!" -- GRAPHICS 2 (20 bytes) */
#define LINE_BY_1 60 /* "Bill Kendrick..." GRAPHICS 1 (20 bytes) */
#define LINE_BY_2 (LINE_BY_1 + 20) /* "[add'l credits]" GRAPHICS 1 (20 bytes) */
#define LINE_HELP_1 (LINE_BY_2 + 20) /* [text + graphics] GRAPHICS 0 (40 bytes) & GRAPHICS 12 (40 bytes) (= 80 bytes) */
#define LINE_HELP_2 (LINE_HELP_1 + 80) /* [text + graphics] GRAPHICS 0 (40 bytes) & GRAPHICS 12 (40 bytes) (= 80 bytes) */
#define LINE_HELP_3 (LINE_HELP_2 + 80) /* [text + graphics] GRAPHICS 0 (40 bytes) & GRAPHICS 12 (40 bytes) (= 80 bytes) */
#define LINE_CONTROLS (LINE_HELP_3 + 80) /* "USE...JOYSTICK TO MOVE..." 3 x GRAPHICS 0 (40 bytes) (= 120 bytes) */
#define LINE_START (LINE_CONTROLS + 120) /* "START/FIRE: BEGIN..." GRAPHICS 0 (40 bytes) */
#define LINE_LEVEL (LINE_START + 40) /* "SELECT: STARTING LEVEL..." GRAPHICS 0 (40 bytes) */
#define LINE_HIGH (LINE_LEVEL + 40) /* "HIGH SCORE..." GRAPHICS 0 (40 bytes) */
#define LINE_VERSION (LINE_HIGH + 40) /* VERSIION:..." GRAPHICS 0 (40 bytes) */

/* Title screen display list */
void title_dlist = {
  DL_BLK8,
  DL_BLK8,
  DL_BLK1,

  DL_LMS(DL_GRAPHICS0), // NBS Presents
  scr_mem,
  DL_BLK2,

  DL_GRAPHICS2, // FIREFIGHTER!
  DL_BLK2,
  DL_GRAPHICS1, // Bill Kendrick
  DL_DLI(DL_GRAPHICS1), // <animated credits line>

  DL_GRAPHICS0, // Item Row 1 Desc
  DL_DLI(DL_BLK2),
  DL_DLI(DL_GRAPHICS12), // Item Row 1 Images
  DL_LMS(DL_GRAPHICS12),
  (scr_mem + LINE_HELP_1 + 40), // repeat row
  DL_DLI(DL_BLK6),

  DL_GRAPHICS0, // Item Row 2 Desc
  DL_DLI(DL_BLK2),
  DL_DLI(DL_GRAPHICS12), // Item Row 2 Images
  DL_LMS(DL_GRAPHICS12),
  (scr_mem + LINE_HELP_2 + 40), // repeat row
  DL_DLI(DL_BLK6),

  DL_GRAPHICS0, // Item Row 3 Desc
  DL_DLI(DL_BLK2),
  DL_DLI(DL_GRAPHICS12), // Item Row 3 Images
  DL_LMS(DL_GRAPHICS12),
  (scr_mem + LINE_HELP_3 + 40), // repeat row
  DL_DLI(DL_BLK6),

  DL_BLK2,

  DL_GRAPHICS0, // Game controls...
  DL_GRAPHICS0,
  DL_GRAPHICS0,

  DL_BLK1,

  DL_GRAPHICS0, // Title screen controls/options...
  DL_GRAPHICS0,

  DL_BLK4,
  DL_GRAPHICS0, // High score

  DL_BLK1,
  DL_GRAPHICS0, // Version

  DL_JVB,
  &dlist
};

char * additional_credits[9] = {
/* -------------------- */
  "music by",
  "will kendrick",
  "",
  "additional levels by",
  "edward",
  "",
  "lowercase font by",
  "damien guard",
  "",
};


/* Set up and display title screen; title screen loop
   @return char - what the user wants to do:
     * CMD_PLAY play the game
     * CMD_HELP show help screen (disk only)
     * CMD_HIGHSCORES show high score table (disk only)
*/
char show_title(void) {
  unsigned char siren_ctr1, siren_ctr2, siren_pitch, siren_doppler, siren_doppler_dir;
  unsigned char honk, plink, clock;
  unsigned int select_down, level_pos, hs_pos, select_down_wait;
  unsigned int credits_wait;
  unsigned char credits_idx;
  unsigned char option_down, cmd;

  /* FIXME: Screen setup could be moved to a function -bjk 2023.08.22 */

  OS.sdmctl = 0;
  while (ANTIC.vcount < 124);

  bzero(scr_mem, 1024);

  /* Generate a display list... */
  memcpy(dlist, &title_dlist, sizeof(title_dlist));
  OS.sdlst = dlist;

  /* Set character set */
  OS.chbas = (unsigned char) ((unsigned int) fonttext_data / 256);
  PAGE6.font = (unsigned char) ((unsigned int) fontshap_data / 256);

  /* Set color palette for top lines (before first DLI) */
  OS.color0 = DEF_TITLE_TEXT;
  OS.color1 = DEF_COLOR_GREEN;
  OS.color2 = DEF_COLOR_GREY;
  OS.color3 = DEF_COLOR_RED;
  OS.color4 = DEF_COLOR_GREY;

  PAGE6.color_fire = DEF_COLOR_FIRE; // fire yellow
  PAGE6.fire_flicker = FIRE_FLICKER_ENABLE;

  /* Enable DLI rotuine */
  ANTIC.nmien = NMIEN_VBI;
  while (ANTIC.vcount < 124);
  OS.vdslst = (void *) dli_title;
  ANTIC.nmien = NMIEN_VBI | NMIEN_DLI;

  /* Enable VBI routine to start each frame with dli #1 */
  OLDVEC = OS.vvblkd;
  OS.critic = 1;
  OS.vvblkd = (void *) dli_vbi_title;
  OS.critic = 0;

  /* Title & Credits */
  draw_text("New Breed Software presents:", scr_mem + 6);
  draw_text("@ FIREFIGHTER! @", scr_mem + 40 + 2);

  draw_text("bill kendrick", scr_mem + LINE_BY_1 + 1);
  /* "2026" */
  POKE(scr_mem + LINE_BY_1 + 15, 2 + 16 + 64);
  POKE(scr_mem + LINE_BY_1 + 16, 0 + 16 + 64);
  POKE(scr_mem + LINE_BY_1 + 17, 2 + 16 + 64);
  POKE(scr_mem + LINE_BY_1 + 18, 6 + 16 + 64);

  draw_text(additional_credits[0], scr_mem + LINE_BY_2 + 10 - (strlen(additional_credits[credits_idx]) >> 1));

  /* Help section 1 */
  draw_text("Lead to EXIT. Put out fire. Wall. Pipes.", scr_mem + LINE_HELP_1 + 0);

  draw_item(LINE_HELP_1 + 40 + 0, CIVILIAN);
  draw_item(LINE_HELP_1 + 40 + 2, CIVILIAN);
  draw_item(LINE_HELP_1 + 40 + 4, FIREFIGHTER_RIGHT);

  draw_item(LINE_HELP_1 + 40 + 6, EXIT1);
  draw_item(LINE_HELP_1 + 40 + 8, EXIT2);
  draw_item(LINE_HELP_1 + 40 + 10, DOOR);

  draw_item(LINE_HELP_1 + 40 + 14, FIRE_LG);
  draw_item(LINE_HELP_1 + 40 + 16, FIRE_MD);
  draw_item(LINE_HELP_1 + 40 + 18, FIRE_SM);

  draw_item(LINE_HELP_1 + 40 + 20, WATER_W - 4);
  draw_item(LINE_HELP_1 + 40 + 22, WATER_W);
  draw_item(LINE_HELP_1 + 40 + 24, FIREFIGHTER_LEFT);

  draw_item(LINE_HELP_1 + 40 + 28, WALL);
  draw_item(LINE_HELP_1 + 40 + 30, WALL);

  draw_item(LINE_HELP_1 + 40 + 34, PIPE_DOWN_RIGHT);
  draw_item(LINE_HELP_1 + 40 + 36, PIPE_LEFT_RIGHT);
  draw_item(LINE_HELP_1 + 40 + 38, PIPE_UP_LEFT);

  /* Help section 2 */
  draw_text("Push crates&oil. Ax breaks crates&pipes.", scr_mem + LINE_HELP_2 + 0);

  draw_item(LINE_HELP_2 + 40 + 4, FIREFIGHTER_RIGHT);
  draw_item(LINE_HELP_2 + 40 + 6, CRATE);
  draw_item(LINE_HELP_2 + 40 + 12, OIL);

  draw_item(LINE_HELP_2 + 40 + 18, AX);

  draw_item(LINE_HELP_2 + 40 + 28, CRATE_BROKEN);

  draw_item(LINE_HELP_2 + 40 + 34, GASLEAK_LEFT);
  draw_item(LINE_HELP_2 + 40 + 36, PIPE_BROKEN_UP_DOWN);
  draw_item(LINE_HELP_2 + 40 + 38, GASLEAK_RIGHT);

  /* Help section 3 */
  draw_text("Turn valve. Oil&leaks explode! Push EXIT", scr_mem + LINE_HELP_3 + 0);

  draw_item(LINE_HELP_3 + 40 + 2, PIPE_LEFT_RIGHT);
  draw_item(LINE_HELP_3 + 40 + 4, VALVE_OPEN);
  draw_item(LINE_HELP_3 + 40 + 6, PIPE_LEFT_RIGHT);

  draw_item(LINE_HELP_3 + 40 + 14, FIRE_LG);
  draw_item(LINE_HELP_3 + 40 + 16, FIRE_LG);
  draw_item(LINE_HELP_3 + 40 + 18, OIL);
  draw_item(LINE_HELP_3 + 40 + 20, FIRE_LG);

  draw_item(LINE_HELP_3 + 40 + 32, FIREFIGHTER_RIGHT);
  draw_item(LINE_HELP_3 + 40 + 34, DOOR);

  /* Control instructions */
  show_controls();
  draw_text("To spray.", scr_mem + LINE_CONTROLS + 80 + 16);

  /* Title screen control instructions */
  draw_text("START/FIRE: Begin - OPTION: Swap sticks", scr_mem + LINE_START + 0);
  draw_text_inv("START", scr_mem + LINE_START + 0);
  draw_text_inv("FIRE", scr_mem + LINE_START + 6);
  POKE(scr_mem + LINE_START + 19, INV_PREFIX_BAR);
  draw_text_inv("OPTION", scr_mem + LINE_START + 20);

#ifdef DISK
  draw_text("SELECT: Starting level -- - HELP/?: Info", scr_mem + LINE_LEVEL);
  draw_text_inv("SELECT", scr_mem + LINE_LEVEL);
  POKE(scr_mem + LINE_LEVEL + 27, INV_PREFIX_BAR);
  draw_text_inv("HELP", scr_mem + LINE_LEVEL + 28);
  draw_text_inv("?", scr_mem + LINE_LEVEL + 33);
  level_pos = LINE_LEVEL + 23; /* FIXME #define */
#else
  POKE(scr_mem + LINE_LEVEL + 6, INV_PREFIX_BAR);
  draw_text("SELECT: Starting level --", scr_mem + LINE_LEVEL + 7);
  draw_text_inv("SELECT", scr_mem + LINE_LEVEL + 7);
  level_pos = LINE_LEVEL + 30; /* FIXME #define */
#endif

  draw_number(level, 2, scr_mem + level_pos);

  /* High score */
#ifdef DISK
  draw_text("High Score: ------ --- - H: High scores", scr_mem + LINE_HIGH + 0);
  POKE(scr_mem + LINE_HIGH + 24, INV_PREFIX_BAR);
  draw_text_inv("H", scr_mem + LINE_HIGH + 25);
  hs_pos = LINE_HIGH + 12; /* FIXME #define */
#else
  draw_text("High Score: ------ ---", scr_mem + LINE_HIGH + 9);
  hs_pos = LINE_HIGH + 21; /* FIXME #define */
#endif

  draw_number(high_score, 6, scr_mem + hs_pos);
  draw_text(high_score_name, scr_mem + hs_pos + 7);

  /* Version & Date: */
  draw_text("VERSION: ", scr_mem + LINE_VERSION);
  draw_text(VERSION, scr_mem + LINE_VERSION + 9);
  draw_text(DATE, scr_mem + LINE_VERSION + 40 - strlen(DATE));


  /* Activate the screen */
  OS.sdmctl = (DMACTL_PLAYFIELD_NORMAL | DMACTL_DMA_FETCH);

  /* Init sound effects */
  siren_ctr1 = 0;
  siren_ctr2 = 0;
  siren_pitch = 100;
  siren_doppler = 23;
  siren_doppler_dir = 1;
  honk = 0;

  POKEY_WRITE.audctl = 0;
  POKEY_WRITE.skctl = 3;

  plink = 0;

  /* Clear title screen loop input state */
  select_down = 0;
  select_down_wait = 0;
  option_down = 0;
  credits_wait = 0;
  credits_idx = 0;
  cmd = CMD_PLAY;

  /* (Eat any input) */
  do {
  } while (OS.strig0 == 0 || OS.strig1 == 0 || CONSOL_START(GTIA_READ.consol) == 1);
  OS.ch = KEY_NONE;

  /* Title screen main loop: */
  do {
    clock = (OS.rtclok[2] >> 2);
    if (clock & 0x10) {
      OS.color0 = (clock & 0x0F) | 0x40;
    } else {
      OS.color0 = (0x0F - (clock & 0x0F)) | 0x40;
    }

    /* Handle siren sound effect */
    siren_ctr1++;
    if (siren_ctr1 == 0) {
      siren_ctr2 = (siren_ctr2 + 1) & 0x0F;
      if (siren_ctr2 == 0) {
        siren_pitch = 210 - siren_pitch;

        if (siren_doppler_dir == 0) {
          siren_doppler++;
          if (siren_doppler == 0x1F) {
            siren_doppler_dir = 1;
          }
        } else {
          siren_doppler--;
          if (siren_doppler == 0x00) {
            siren_doppler_dir = 0;
          }
        }
      }
    }

    if (siren_doppler <= 15) {
      POKEY_WRITE.audf1 = siren_pitch + (siren_doppler >> 2);
      POKEY_WRITE.audc1 = 0xAF - siren_doppler;

      if (honk != 0) {
        POKEY_WRITE.audf2 = 10;
        POKEY_WRITE.audc2 = 0xCF - siren_doppler;
        POKEY_WRITE.audf3 = 50;
        POKEY_WRITE.audc3 = 0xCF - siren_doppler;

        if (siren_ctr1 == 0x00 || siren_ctr1 == 0x08)
          honk--;
      } else {
        POKEY_WRITE.audc2 = 0;
        POKEY_WRITE.audc3 = 0;

        if (OS.stick0 != 15 || OS.stick1 != 15) {
          OS.atract = 0;

          honk = (POKEY_READ.random % 0x0F) + 15;
        }
      }
    }

    /* Select: Change starting level */
    if (CONSOL_SELECT(GTIA_READ.consol) == 1) {
      OS.atract = 0;

      if (select_down == 0) {
        /* Initial press of Select */
        if (level < levels_data[0]) {
          level++;
        } else {
          level = 1;
          select_down_wait = 0;
        }

        draw_number(level, 2, scr_mem + level_pos);
        select_down = 64;
        plink = 255;
      } else {
        /* Holding Select down: */
        if (select_down_wait < 1536) {
          /* Wait before initial repeat */
          select_down_wait++;
        } else if (select_down_wait < 16384) {
          /* Slow repeat at first */
          select_down_wait++;
          select_down += 64;
        } else {
          /* Fast repeat */
          if (select_down < 65536 - 512)
            select_down += 512;
          else
            select_down = 0;
        }
      }
    } else {
      /* Not pressing/holding Select */
      select_down = 0;
      select_down_wait = 0;
    }

    /* Option: Toggle controls */
    if (CONSOL_OPTION(GTIA_READ.consol) == 1) {
      OS.atract = 0;

      if (option_down == 0) {
        main_stick = !main_stick; /* (choices are 0 & 1) */
        show_controls();
        option_down = 1;
        plink = 255;
      }
    } else {
      option_down = 0;
    }

#ifdef DISK
    /* ? or Help: Show help screen */
    if (OS.ch == KEY_QUESTIONMARK || POKEY_READ.kbcode == KEY_HELP) {
      OS.atract = 0;

      cmd = CMD_HELP;
    }

    /* H: Show high score table */
    if (OS.ch == KEY_H) {
      OS.atract = 0;

      cmd = CMD_HIGHSCORES;
    }
#endif

    /* Handle rotating the "additional credits" line */
    credits_wait++;
    if (credits_wait > 10240) {
      credits_wait = 0;
      credits_idx++;
      if (credits_idx >= sizeof(additional_credits) / sizeof(char *)) {
        credits_idx = 0;
      }
      bzero(scr_mem + LINE_BY_2, 20);
      draw_text(additional_credits[credits_idx], scr_mem + LINE_BY_2 + 10 - (strlen(additional_credits[credits_idx]) >> 1));
    }

    /* Play menu control "plink" sound */
    if (plink > 0) {
      POKEY_WRITE.audf4 = plink;
      POKEY_WRITE.audc4 = 0xAF;
      plink--;
    } else {
      POKEY_WRITE.audc4 = 0;
    }
  } while (OS.strig0 == 1 && OS.strig1 == 1 && CONSOL_START(GTIA_READ.consol) == 0 && cmd == CMD_PLAY);

  /* Disable DLI & VBI */
  OS.sdmctl = 0;
  while (ANTIC.vcount < 124);
  ANTIC.nmien = NMIEN_VBI;

  OS.critic = 1;
  OS.vvblkd = OLDVEC;
  OS.critic = 0;

#if defined(DISK) || defined(FUJINET)
  /* Save current config (disk & fujinet), and high score (fujinet) */
  save_config();
#endif


  /* FIXME: quiet() */
  POKEY_WRITE.audc1 = 0;
  POKEY_WRITE.audc2 = 0;
  POKEY_WRITE.audc3 = 0;
  POKEY_WRITE.audc4 = 0;
  POKEY_WRITE.audf1 = 0;
  POKEY_WRITE.audf2 = 0;
  POKEY_WRITE.audf3 = 0;
  POKEY_WRITE.audf4 = 0;

  /* (Eat any input) */
  do {
  } while (OS.strig0 == 0 || OS.strig1 == 0 || CONSOL_START(GTIA_READ.consol) == 1);
  OS.ch = KEY_NONE;

  return cmd;
}

/* Show controls (based on the setting choice) */
void show_controls(void) {
  if (main_stick == STICK_LEFT) {
    draw_text("Use Left joystick to move. ", scr_mem + LINE_CONTROLS + 7);
    draw_text("Use Right stick (or Left stick + Fire)", scr_mem + LINE_CONTROLS + 40 + 1);
  } else {
    draw_text("USE Right joystick to move.", scr_mem + LINE_CONTROLS + 7);
    draw_text("Use Left stick (or Right stick + Fire)", scr_mem + LINE_CONTROLS + 40 + 1);
  }
}

