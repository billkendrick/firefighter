#!/usr/bin/php
<?php
/*
  Convert a PBM bitmap image into an Atari character set font

  Firefighting game for the Atari 8-bit
  Bill Kendrick <bill@newbreedsoftware.com>
  https://www.newbreedsoftware.com/firefighter/

  Last updated: 2026-12-14
*/

if ($argc != 3) {
  fprintf(STDERR, "Usage: %s input.pbm output.fnt\n", $argv[0]);
  exit(1);
}

$in_file = $argv[1];
$out_file = $argv[2];

$fi = fopen($in_file, "rb");
if ($fi == NULL) {
  fprintf(STDERR, "Cannot open input file \"%s\"\n", $in_file);
  exit(1);
}
$fo = @fopen($out_file, "wb");
if ($fo == NULL) {
  fprintf(STDERR, "Cannot open output file \"%s\"\n", $out_file);
  exit(1);
}

$str = fgets($fi);
$str = fgets($fi);
$str = fgets($fi);

$font = array();

for ($y = 0; $y < 32; $y++) {
  $font[$y] = array();
  for ($x = 0; $x < 32; $x++) {
    $c = ord(fgetc($fi));

    $bit = 0b10000000;
    $o = 0;
    for ($b = 0; $b < 8; $b++) {
      if (($c & $bit) != 0) {
        $o |= $bit;
      }
      $bit = $bit >> 1;
    }

    // printf("%d,%d = %02x%02x = %04x (%016s) => %02x (%08s)\n", $x, $y, $c1, $c2, $c, decbin($c), $o, decbin($o));
    $font[$y][$x] = $o;
  }
}

/*
for ($y = 0; $y < 64; $y++) {
  $x = 9;
  printf("%3d %02x %08s\n", $font[$y][$x], $font[$y][$x], decbin($font[$y][$x]));
  if ($y % 8 == 7) { echo "\n"; }
}
*/

for ($row = 0; $row < 4; $row++) {
  $yy = $row * 8;

  for ($x = 0; $x < 32; $x++) {
    for ($y = 0; $y < 8; $y++) {
      $o = $font[$yy + $y][$x];
      fputs($fo, chr($o));
    }
  }
}


fclose($fi);
fclose($fo);

