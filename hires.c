// hires.c - high-resolution replacements for sprite frames (see hires.h)

#include "hires.h"

#include "ftale.h"

#include <SDL_image.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int hires_enabled = 1;

/* painted frames: which sheet, which of its frames, and the painted strip,
   its frames stacked top to bottom at a whole multiple of the sheet's size */
static struct
{
    const char *  sheet_file;
    int           first, count;
    const char *  file;
    SDL_Surface * sheet; /* the loaded sheet it replaces frames of */
    SDL_Surface * img;
} sets[] = {
    {"assets/shape_0_Julian_16x32_x67.png", 0, 8, "assets/hires/shape_0_Julian_frames_0-7.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 8, 8, "assets/hires/shape_0_Julian_frames_8-15.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 16, 8, "assets/hires/shape_0_Julian_frames_16-23.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 24, 8, "assets/hires/shape_0_Julian_frames_24-31.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 32, 7, "assets/hires/shape_0_Julian_frames_32-38.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 39, 1, "assets/hires/shape_0_Julian_frames_39.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 40, 7, "assets/hires/shape_0_Julian_frames_40-46.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 47, 1, "assets/hires/shape_0_Julian_frames_47.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 48, 7, "assets/hires/shape_0_Julian_frames_48-54.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 55, 1, "assets/hires/shape_0_Julian_frames_55.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 56, 7, "assets/hires/shape_0_Julian_frames_56-62.png",
     NULL, NULL},
    {"assets/shape_0_Julian_16x32_x67.png", 63, 4, "assets/hires/shape_0_Julian_frames_63-66.png",
     NULL, NULL},
    {"assets/shape_1_Phillip_16x32_x67.png", 0, 8, "assets/hires/shape_1_Phillip_frames_0-7.png",
     NULL, NULL},
    {"assets/shape_1_Phillip_16x32_x67.png", 8, 8, "assets/hires/shape_1_Phillip_frames_8-15.png",
     NULL, NULL},
    {"assets/shape_1_Phillip_16x32_x67.png", 16, 8, "assets/hires/shape_1_Phillip_frames_16-23.png",
     NULL, NULL},
    {"assets/shape_1_Phillip_16x32_x67.png", 24, 8, "assets/hires/shape_1_Phillip_frames_24-31.png",
     NULL, NULL},
    {"assets/shape_1_Phillip_16x32_x67.png", 32, 7, "assets/hires/shape_1_Phillip_frames_32-38.png",
     NULL, NULL},
    {"assets/shape_1_Phillip_16x32_x67.png", 39, 1, "assets/hires/shape_1_Phillip_frames_39.png",
     NULL, NULL},
    {"assets/shape_1_Phillip_16x32_x67.png", 40, 7, "assets/hires/shape_1_Phillip_frames_40-46.png",
     NULL, NULL},
    {"assets/shape_1_Phillip_16x32_x67.png", 47, 1, "assets/hires/shape_1_Phillip_frames_47.png",
     NULL, NULL},
    {"assets/shape_1_Phillip_16x32_x67.png", 48, 7, "assets/hires/shape_1_Phillip_frames_48-54.png",
     NULL, NULL},
    {"assets/shape_1_Phillip_16x32_x67.png", 55, 1, "assets/hires/shape_1_Phillip_frames_55.png",
     NULL, NULL},
    {"assets/shape_1_Phillip_16x32_x67.png", 56, 7, "assets/hires/shape_1_Phillip_frames_56-62.png",
     NULL, NULL},
    {"assets/shape_1_Phillip_16x32_x67.png", 63, 4, "assets/hires/shape_1_Phillip_frames_63-66.png",
     NULL, NULL},
    {"assets/shape_2_Kevin_16x32_x67.png", 0, 8, "assets/hires/shape_2_Kevin_frames_0-7.png",
     NULL, NULL},
    {"assets/shape_2_Kevin_16x32_x67.png", 8, 8, "assets/hires/shape_2_Kevin_frames_8-15.png",
     NULL, NULL},
    {"assets/shape_2_Kevin_16x32_x67.png", 16, 8, "assets/hires/shape_2_Kevin_frames_16-23.png",
     NULL, NULL},
    {"assets/shape_2_Kevin_16x32_x67.png", 24, 8, "assets/hires/shape_2_Kevin_frames_24-31.png",
     NULL, NULL},
    {"assets/shape_2_Kevin_16x32_x67.png", 32, 7, "assets/hires/shape_2_Kevin_frames_32-38.png",
     NULL, NULL},
    {"assets/shape_2_Kevin_16x32_x67.png", 39, 1, "assets/hires/shape_2_Kevin_frames_39.png",
     NULL, NULL},
    {"assets/shape_2_Kevin_16x32_x67.png", 40, 7, "assets/hires/shape_2_Kevin_frames_40-46.png",
     NULL, NULL},
    {"assets/shape_2_Kevin_16x32_x67.png", 47, 1, "assets/hires/shape_2_Kevin_frames_47.png",
     NULL, NULL},
    {"assets/shape_2_Kevin_16x32_x67.png", 48, 7, "assets/hires/shape_2_Kevin_frames_48-54.png",
     NULL, NULL},
    {"assets/shape_2_Kevin_16x32_x67.png", 55, 1, "assets/hires/shape_2_Kevin_frames_55.png",
     NULL, NULL},
    {"assets/shape_2_Kevin_16x32_x67.png", 56, 7, "assets/hires/shape_2_Kevin_frames_56-62.png",
     NULL, NULL},
    {"assets/shape_2_Kevin_16x32_x67.png", 63, 3, "assets/hires/shape_2_Kevin_frames_63-65.png",
     NULL, NULL},
    /* the arrows in flight: painted from their seed in CHARACTER-PROMPTS.md */
    {"assets/shape_3_Objects_16x16_x116.png", 0, 8, "assets/hires/shape_3_Objects_frames_0-7.png",
     NULL, NULL},
    /* objects lying about: see utility/sprites/paintitems.sh */
    {"assets/shape_3_Objects_16x16_x116.png", 8, 22, "assets/hires/shape_3_Objects_frames_8-29.png",
     NULL, NULL},
    /* frame 30, the bow carried while walking, drawn with the hero: painted
       from its seed in CHARACTER-PROMPTS.md */
    {"assets/shape_3_Objects_16x16_x116.png", 30, 1, "assets/hires/shape_3_Objects_frames_30.png",
     NULL, NULL},
    {"assets/shape_3_Objects_16x16_x116.png", 31, 1, "assets/hires/shape_3_Objects_frames_31.png",
     NULL, NULL},
    /* the weapons in the brothers' hands: painted from the seeds in CHARACTER-PROMPTS.md */
    {"assets/shape_3_Objects_16x16_x116.png", 32, 16, "assets/hires/shape_3_Objects_frames_32-47.png",
     NULL, NULL},
    {"assets/shape_3_Objects_16x16_x116.png", 48, 16, "assets/hires/shape_3_Objects_frames_48-63.png",
     NULL, NULL},
    {"assets/shape_3_Objects_16x16_x116.png", 64, 16, "assets/hires/shape_3_Objects_frames_64-79.png",
     NULL, NULL},
    {"assets/shape_3_Objects_16x16_x116.png", 80, 4, "assets/hires/shape_3_Objects_frames_80-83.png",
     NULL, NULL},
    /* frame 88, the magic bolt's burst: painted by Draw Things from
       art/seeds/objects/single/burst.png, packed with packframes --glow */
    {"assets/shape_3_Objects_16x16_x116.png", 88, 1, "assets/hires/shape_3_Objects_frames_88.png",
     NULL, NULL},
    {"assets/shape_3_Objects_16x16_x116.png", 89, 8, "assets/hires/shape_3_Objects_frames_89-96.png",
     NULL, NULL},
    {"assets/shape_3_Objects_16x16_x116.png", 99, 1, "assets/hires/shape_3_Objects_frames_99.png",
     NULL, NULL},
    /* the fairy, frames 100 and 101: painted from its seed in CHARACTER-PROMPTS.md */
    {"assets/shape_3_Objects_16x16_x116.png", 100, 2, "assets/hires/shape_3_Objects_frames_100-101.png",
     NULL, NULL},
    {"assets/shape_3_Objects_16x16_x116.png", 102, 1, "assets/hires/shape_3_Objects_frames_102.png",
     NULL, NULL},
    /* the wand in the brothers' hands: painted from its seed in CHARACTER-PROMPTS.md */
    {"assets/shape_3_Objects_16x16_x116.png", 103, 8, "assets/hires/shape_3_Objects_frames_103-110.png",
     NULL, NULL},
    /* a brother falling into a pit, frames 111 to 113: painted from its seed in CHARACTER-PROMPTS.md */
    {"assets/shape_3_Objects_16x16_x116.png", 111, 3, "assets/hires/shape_3_Objects_frames_111-113.png",
     NULL, NULL},
    {"assets/shape_3_Objects_16x16_x116.png", 114, 1, "assets/hires/shape_3_Objects_frames_114.png",
     NULL, NULL},
    /* the raft and the swan: painted from their seed in CHARACTER-PROMPTS.md (art/painted/mounts/raft-swan.png) */
    {"assets/shape_4_Raft_32x32_x2.png", 0, 2, "assets/hires/shape_4_Raft_frames_0-1.png", NULL, NULL},
    /* the turtle, both strokes: painted from their seeds in CHARACTER-PROMPTS.md */
    {"assets/shape_5_Turtle_32x32_x16.png", 0, 8, "assets/hires/shape_5_Turtle_frames_0-7.png", NULL, NULL},
    {"assets/shape_5_Turtle_32x32_x16.png", 8, 8, "assets/hires/shape_5_Turtle_frames_8-15.png", NULL, NULL},
    /* the giant bird: painted from its seed in CHARACTER-PROMPTS.md */
    {"assets/shape_11_Bird_64x64_x8.png", 0, 8, "assets/hires/shape_11_Bird_frames_0-7.png", NULL, NULL},
    /* the dragon: painted from its seed in CHARACTER-PROMPTS.md (art/painted/enemies/dragon.png) */
    {"assets/shape_10_Dragon_48x40_x5.png", 0, 5, "assets/hires/shape_10_Dragon_frames_0-4.png", NULL, NULL},
    /* the grey brute walking south: painted from its seed in CHARACTER-PROMPTS.md */
    {"assets/shape_6_Ogre_16x32_x64.png", 0, 1, "assets/hires/shape_6_Ogre_frames_0.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 2, 1, "assets/hires/shape_6_Ogre_frames_2.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 4, 1, "assets/hires/shape_6_Ogre_frames_4.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 6, 1, "assets/hires/shape_6_Ogre_frames_6.png", NULL, NULL},
    /* the grey brute walking west */
    {"assets/shape_6_Ogre_16x32_x64.png", 8, 1, "assets/hires/shape_6_Ogre_frames_8.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 10, 1, "assets/hires/shape_6_Ogre_frames_10.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 12, 1, "assets/hires/shape_6_Ogre_frames_12.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 14, 1, "assets/hires/shape_6_Ogre_frames_14.png", NULL, NULL},
    /* the grey brute walking north */
    {"assets/shape_6_Ogre_16x32_x64.png", 16, 1, "assets/hires/shape_6_Ogre_frames_16.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 18, 1, "assets/hires/shape_6_Ogre_frames_18.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 20, 1, "assets/hires/shape_6_Ogre_frames_20.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 22, 1, "assets/hires/shape_6_Ogre_frames_22.png", NULL, NULL},
    /* the grey brute walking east */
    {"assets/shape_6_Ogre_16x32_x64.png", 24, 1, "assets/hires/shape_6_Ogre_frames_24.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 26, 1, "assets/hires/shape_6_Ogre_frames_26.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 28, 1, "assets/hires/shape_6_Ogre_frames_28.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 30, 1, "assets/hires/shape_6_Ogre_frames_30.png", NULL, NULL},
    /* the grey brute fighting south */
    {"assets/shape_6_Ogre_16x32_x64.png", 32, 1, "assets/hires/shape_6_Ogre_frames_32.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 34, 1, "assets/hires/shape_6_Ogre_frames_34.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 36, 1, "assets/hires/shape_6_Ogre_frames_36.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 38, 1, "assets/hires/shape_6_Ogre_frames_38.png", NULL, NULL},
    /* the grey brute fighting west */
    {"assets/shape_6_Ogre_16x32_x64.png", 40, 1, "assets/hires/shape_6_Ogre_frames_40.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 42, 1, "assets/hires/shape_6_Ogre_frames_42.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 44, 1, "assets/hires/shape_6_Ogre_frames_44.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 46, 1, "assets/hires/shape_6_Ogre_frames_46.png", NULL, NULL},
    /* the grey brute fighting north */
    {"assets/shape_6_Ogre_16x32_x64.png", 48, 1, "assets/hires/shape_6_Ogre_frames_48.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 50, 1, "assets/hires/shape_6_Ogre_frames_50.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 52, 1, "assets/hires/shape_6_Ogre_frames_52.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 54, 1, "assets/hires/shape_6_Ogre_frames_54.png", NULL, NULL},
    /* the grey brute fighting east */
    {"assets/shape_6_Ogre_16x32_x64.png", 56, 1, "assets/hires/shape_6_Ogre_frames_56.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 58, 1, "assets/hires/shape_6_Ogre_frames_58.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 60, 1, "assets/hires/shape_6_Ogre_frames_60.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 62, 1, "assets/hires/shape_6_Ogre_frames_62.png", NULL, NULL},
    /* the brown brute walking south */
    {"assets/shape_6_Ogre_16x32_x64.png", 1, 1, "assets/hires/shape_6_Ogre_frames_1.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 3, 1, "assets/hires/shape_6_Ogre_frames_3.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 5, 1, "assets/hires/shape_6_Ogre_frames_5.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 7, 1, "assets/hires/shape_6_Ogre_frames_7.png", NULL, NULL},
    /* the brown brute walking west */
    {"assets/shape_6_Ogre_16x32_x64.png", 9, 1, "assets/hires/shape_6_Ogre_frames_9.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 11, 1, "assets/hires/shape_6_Ogre_frames_11.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 13, 1, "assets/hires/shape_6_Ogre_frames_13.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 15, 1, "assets/hires/shape_6_Ogre_frames_15.png", NULL, NULL},
    /* the brown brute walking north */
    {"assets/shape_6_Ogre_16x32_x64.png", 17, 1, "assets/hires/shape_6_Ogre_frames_17.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 19, 1, "assets/hires/shape_6_Ogre_frames_19.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 21, 1, "assets/hires/shape_6_Ogre_frames_21.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 23, 1, "assets/hires/shape_6_Ogre_frames_23.png", NULL, NULL},
    /* the brown brute walking east */
    {"assets/shape_6_Ogre_16x32_x64.png", 25, 1, "assets/hires/shape_6_Ogre_frames_25.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 27, 1, "assets/hires/shape_6_Ogre_frames_27.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 29, 1, "assets/hires/shape_6_Ogre_frames_29.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 31, 1, "assets/hires/shape_6_Ogre_frames_31.png", NULL, NULL},
    /* the brown brute fighting south */
    {"assets/shape_6_Ogre_16x32_x64.png", 33, 1, "assets/hires/shape_6_Ogre_frames_33.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 35, 1, "assets/hires/shape_6_Ogre_frames_35.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 37, 1, "assets/hires/shape_6_Ogre_frames_37.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 39, 1, "assets/hires/shape_6_Ogre_frames_39.png", NULL, NULL},
    /* the brown brute fighting west */
    {"assets/shape_6_Ogre_16x32_x64.png", 41, 1, "assets/hires/shape_6_Ogre_frames_41.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 43, 1, "assets/hires/shape_6_Ogre_frames_43.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 45, 1, "assets/hires/shape_6_Ogre_frames_45.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 47, 1, "assets/hires/shape_6_Ogre_frames_47.png", NULL, NULL},
    /* the brown brute fighting north */
    {"assets/shape_6_Ogre_16x32_x64.png", 49, 1, "assets/hires/shape_6_Ogre_frames_49.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 51, 1, "assets/hires/shape_6_Ogre_frames_51.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 53, 1, "assets/hires/shape_6_Ogre_frames_53.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 55, 1, "assets/hires/shape_6_Ogre_frames_55.png", NULL, NULL},
    /* the brown brute fighting east */
    {"assets/shape_6_Ogre_16x32_x64.png", 57, 1, "assets/hires/shape_6_Ogre_frames_57.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 59, 1, "assets/hires/shape_6_Ogre_frames_59.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 61, 1, "assets/hires/shape_6_Ogre_frames_61.png", NULL, NULL},
    {"assets/shape_6_Ogre_16x32_x64.png", 63, 1, "assets/hires/shape_6_Ogre_frames_63.png", NULL, NULL},
    /* the wraith gliding south */
    {"assets/shape_7_Ghost_16x32_x64.png", 0, 1, "assets/hires/shape_7_Ghost_frames_0.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 2, 1, "assets/hires/shape_7_Ghost_frames_2.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 4, 1, "assets/hires/shape_7_Ghost_frames_4.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 6, 1, "assets/hires/shape_7_Ghost_frames_6.png", NULL, NULL},
    /* the wraith gliding west */
    {"assets/shape_7_Ghost_16x32_x64.png", 8, 1, "assets/hires/shape_7_Ghost_frames_8.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 10, 1, "assets/hires/shape_7_Ghost_frames_10.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 12, 1, "assets/hires/shape_7_Ghost_frames_12.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 14, 1, "assets/hires/shape_7_Ghost_frames_14.png", NULL, NULL},
    /* the wraith gliding north */
    {"assets/shape_7_Ghost_16x32_x64.png", 16, 1, "assets/hires/shape_7_Ghost_frames_16.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 18, 1, "assets/hires/shape_7_Ghost_frames_18.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 20, 1, "assets/hires/shape_7_Ghost_frames_20.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 22, 1, "assets/hires/shape_7_Ghost_frames_22.png", NULL, NULL},
    /* the wraith gliding east */
    {"assets/shape_7_Ghost_16x32_x64.png", 24, 1, "assets/hires/shape_7_Ghost_frames_24.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 26, 1, "assets/hires/shape_7_Ghost_frames_26.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 28, 1, "assets/hires/shape_7_Ghost_frames_28.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 30, 1, "assets/hires/shape_7_Ghost_frames_30.png", NULL, NULL},
    /* the skeleton walking south */
    {"assets/shape_7_Ghost_16x32_x64.png", 1, 1, "assets/hires/shape_7_Ghost_frames_1.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 3, 1, "assets/hires/shape_7_Ghost_frames_3.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 5, 1, "assets/hires/shape_7_Ghost_frames_5.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 7, 1, "assets/hires/shape_7_Ghost_frames_7.png", NULL, NULL},
    /* the skeleton walking west */
    {"assets/shape_7_Ghost_16x32_x64.png", 9, 1, "assets/hires/shape_7_Ghost_frames_9.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 11, 1, "assets/hires/shape_7_Ghost_frames_11.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 13, 1, "assets/hires/shape_7_Ghost_frames_13.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 15, 1, "assets/hires/shape_7_Ghost_frames_15.png", NULL, NULL},
    /* the skeleton walking north */
    {"assets/shape_7_Ghost_16x32_x64.png", 17, 1, "assets/hires/shape_7_Ghost_frames_17.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 19, 1, "assets/hires/shape_7_Ghost_frames_19.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 21, 1, "assets/hires/shape_7_Ghost_frames_21.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 23, 1, "assets/hires/shape_7_Ghost_frames_23.png", NULL, NULL},
    /* the skeleton walking east */
    {"assets/shape_7_Ghost_16x32_x64.png", 25, 1, "assets/hires/shape_7_Ghost_frames_25.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 27, 1, "assets/hires/shape_7_Ghost_frames_27.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 29, 1, "assets/hires/shape_7_Ghost_frames_29.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 31, 1, "assets/hires/shape_7_Ghost_frames_31.png", NULL, NULL},
    /* the wraith fighting */
    {"assets/shape_7_Ghost_16x32_x64.png", 32, 1, "assets/hires/shape_7_Ghost_frames_32.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 34, 1, "assets/hires/shape_7_Ghost_frames_34.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 40, 1, "assets/hires/shape_7_Ghost_frames_40.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 42, 1, "assets/hires/shape_7_Ghost_frames_42.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 48, 1, "assets/hires/shape_7_Ghost_frames_48.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 50, 1, "assets/hires/shape_7_Ghost_frames_50.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 56, 1, "assets/hires/shape_7_Ghost_frames_56.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 58, 1, "assets/hires/shape_7_Ghost_frames_58.png", NULL, NULL},
    /* the skeleton fighting */
    {"assets/shape_7_Ghost_16x32_x64.png", 33, 1, "assets/hires/shape_7_Ghost_frames_33.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 35, 1, "assets/hires/shape_7_Ghost_frames_35.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 41, 1, "assets/hires/shape_7_Ghost_frames_41.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 43, 1, "assets/hires/shape_7_Ghost_frames_43.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 49, 1, "assets/hires/shape_7_Ghost_frames_49.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 51, 1, "assets/hires/shape_7_Ghost_frames_51.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 57, 1, "assets/hires/shape_7_Ghost_frames_57.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 59, 1, "assets/hires/shape_7_Ghost_frames_59.png", NULL, NULL},
    /* the brute on the ghost sheet, walking */
    {"assets/shape_7_Ghost_16x32_x64.png", 36, 1, "assets/hires/shape_7_Ghost_frames_36.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 37, 1, "assets/hires/shape_7_Ghost_frames_37.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 44, 1, "assets/hires/shape_7_Ghost_frames_44.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 45, 1, "assets/hires/shape_7_Ghost_frames_45.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 52, 1, "assets/hires/shape_7_Ghost_frames_52.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 53, 1, "assets/hires/shape_7_Ghost_frames_53.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 60, 1, "assets/hires/shape_7_Ghost_frames_60.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 61, 1, "assets/hires/shape_7_Ghost_frames_61.png", NULL, NULL},
    /* the wraith and skeleton endings */
    {"assets/shape_7_Ghost_16x32_x64.png", 38, 1, "assets/hires/shape_7_Ghost_frames_38.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 39, 1, "assets/hires/shape_7_Ghost_frames_39.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 46, 1, "assets/hires/shape_7_Ghost_frames_46.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 47, 1, "assets/hires/shape_7_Ghost_frames_47.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 54, 1, "assets/hires/shape_7_Ghost_frames_54.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 55, 1, "assets/hires/shape_7_Ghost_frames_55.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 62, 1, "assets/hires/shape_7_Ghost_frames_62.png", NULL, NULL},
    {"assets/shape_7_Ghost_16x32_x64.png", 63, 1, "assets/hires/shape_7_Ghost_frames_63.png", NULL, NULL},
    /* the spider crawling south */
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 0, 1, "assets/hires/shape_8_DKnight-Spiders_frames_0.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 2, 1, "assets/hires/shape_8_DKnight-Spiders_frames_2.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 4, 1, "assets/hires/shape_8_DKnight-Spiders_frames_4.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 6, 1, "assets/hires/shape_8_DKnight-Spiders_frames_6.png", NULL, NULL},
    /* the spider crawling west */
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 8, 1, "assets/hires/shape_8_DKnight-Spiders_frames_8.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 10, 1, "assets/hires/shape_8_DKnight-Spiders_frames_10.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 12, 1, "assets/hires/shape_8_DKnight-Spiders_frames_12.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 14, 1, "assets/hires/shape_8_DKnight-Spiders_frames_14.png", NULL, NULL},
    /* the spider crawling north */
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 16, 1, "assets/hires/shape_8_DKnight-Spiders_frames_16.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 18, 1, "assets/hires/shape_8_DKnight-Spiders_frames_18.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 20, 1, "assets/hires/shape_8_DKnight-Spiders_frames_20.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 22, 1, "assets/hires/shape_8_DKnight-Spiders_frames_22.png", NULL, NULL},
    /* the spider crawling east */
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 24, 1, "assets/hires/shape_8_DKnight-Spiders_frames_24.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 26, 1, "assets/hires/shape_8_DKnight-Spiders_frames_26.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 28, 1, "assets/hires/shape_8_DKnight-Spiders_frames_28.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 30, 1, "assets/hires/shape_8_DKnight-Spiders_frames_30.png", NULL, NULL},
    /* the spider fighting */
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 32, 1, "assets/hires/shape_8_DKnight-Spiders_frames_32.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 34, 1, "assets/hires/shape_8_DKnight-Spiders_frames_34.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 40, 1, "assets/hires/shape_8_DKnight-Spiders_frames_40.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 42, 1, "assets/hires/shape_8_DKnight-Spiders_frames_42.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 48, 1, "assets/hires/shape_8_DKnight-Spiders_frames_48.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 50, 1, "assets/hires/shape_8_DKnight-Spiders_frames_50.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 56, 1, "assets/hires/shape_8_DKnight-Spiders_frames_56.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 58, 1, "assets/hires/shape_8_DKnight-Spiders_frames_58.png", NULL, NULL},
    /* the dark knight walking south */
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 1, 1, "assets/hires/shape_8_DKnight-Spiders_frames_1.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 3, 1, "assets/hires/shape_8_DKnight-Spiders_frames_3.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 5, 1, "assets/hires/shape_8_DKnight-Spiders_frames_5.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 7, 1, "assets/hires/shape_8_DKnight-Spiders_frames_7.png", NULL, NULL},
    /* the dark knight walking west */
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 9, 1, "assets/hires/shape_8_DKnight-Spiders_frames_9.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 11, 1, "assets/hires/shape_8_DKnight-Spiders_frames_11.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 13, 1, "assets/hires/shape_8_DKnight-Spiders_frames_13.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 15, 1, "assets/hires/shape_8_DKnight-Spiders_frames_15.png", NULL, NULL},
    /* the dark knight walking north */
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 17, 1, "assets/hires/shape_8_DKnight-Spiders_frames_17.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 19, 1, "assets/hires/shape_8_DKnight-Spiders_frames_19.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 21, 1, "assets/hires/shape_8_DKnight-Spiders_frames_21.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 23, 1, "assets/hires/shape_8_DKnight-Spiders_frames_23.png", NULL, NULL},
    /* the dark knight walking east */
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 25, 1, "assets/hires/shape_8_DKnight-Spiders_frames_25.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 27, 1, "assets/hires/shape_8_DKnight-Spiders_frames_27.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 29, 1, "assets/hires/shape_8_DKnight-Spiders_frames_29.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 31, 1, "assets/hires/shape_8_DKnight-Spiders_frames_31.png", NULL, NULL},
    /* the dark knight fighting */
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 33, 1, "assets/hires/shape_8_DKnight-Spiders_frames_33.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 35, 1, "assets/hires/shape_8_DKnight-Spiders_frames_35.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 41, 1, "assets/hires/shape_8_DKnight-Spiders_frames_41.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 43, 1, "assets/hires/shape_8_DKnight-Spiders_frames_43.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 49, 1, "assets/hires/shape_8_DKnight-Spiders_frames_49.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 51, 1, "assets/hires/shape_8_DKnight-Spiders_frames_51.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 57, 1, "assets/hires/shape_8_DKnight-Spiders_frames_57.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 59, 1, "assets/hires/shape_8_DKnight-Spiders_frames_59.png", NULL, NULL},
    /* the snake */
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 36, 1, "assets/hires/shape_8_DKnight-Spiders_frames_36.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 37, 1, "assets/hires/shape_8_DKnight-Spiders_frames_37.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 44, 1, "assets/hires/shape_8_DKnight-Spiders_frames_44.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 45, 1, "assets/hires/shape_8_DKnight-Spiders_frames_45.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 52, 1, "assets/hires/shape_8_DKnight-Spiders_frames_52.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 53, 1, "assets/hires/shape_8_DKnight-Spiders_frames_53.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 60, 1, "assets/hires/shape_8_DKnight-Spiders_frames_60.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 61, 1, "assets/hires/shape_8_DKnight-Spiders_frames_61.png", NULL, NULL},
    /* the snake coiled (frame 55 is empty in the original) */
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 39, 1, "assets/hires/shape_8_DKnight-Spiders_frames_39.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 47, 1, "assets/hires/shape_8_DKnight-Spiders_frames_47.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 63, 1, "assets/hires/shape_8_DKnight-Spiders_frames_63.png", NULL, NULL},
    /* the spider's endings: dead, from above, a hooded figure sinking, from above */
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 38, 1, "assets/hires/shape_8_DKnight-Spiders_frames_38.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 46, 1, "assets/hires/shape_8_DKnight-Spiders_frames_46.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 54, 1, "assets/hires/shape_8_DKnight-Spiders_frames_54.png", NULL, NULL},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 62, 1, "assets/hires/shape_8_DKnight-Spiders_frames_62.png", NULL, NULL},
    /* the farmer walking south */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 0, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_0.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 2, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_2.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 4, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_4.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 6, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_6.png", NULL, NULL},
    /* the farmer walking west */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 8, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_8.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 10, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_10.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 12, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_12.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 14, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_14.png", NULL, NULL},
    /* the farmer walking north */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 16, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_16.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 18, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_18.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 20, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_20.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 22, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_22.png", NULL, NULL},
    /* the farmer walking east */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 24, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_24.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 26, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_26.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 28, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_28.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 30, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_30.png", NULL, NULL},
    /* the necromancer walking south */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 1, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_1.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 3, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_3.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 5, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_5.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 7, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_7.png", NULL, NULL},
    /* the necromancer walking west */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 9, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_9.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 11, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_11.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 13, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_13.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 15, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_15.png", NULL, NULL},
    /* the necromancer walking north */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 17, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_17.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 19, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_19.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 21, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_21.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 23, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_23.png", NULL, NULL},
    /* the necromancer walking east */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 25, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_25.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 27, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_27.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 29, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_29.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 31, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_31.png", NULL, NULL},
    /* the necromancer casting */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 33, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_33.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 35, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_35.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 41, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_41.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 43, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_43.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 49, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_49.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 51, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_51.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 57, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_57.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 59, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_59.png", NULL, NULL},
    /* the farmer's endings */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 38, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_38.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 46, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_46.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 54, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_54.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 62, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_62.png", NULL, NULL},
    /* the spell's cubes and pyramids */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 40, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_40.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 42, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_42.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 44, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_44.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 45, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_45.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 48, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_48.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 50, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_50.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 52, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_52.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 53, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_53.png", NULL, NULL},
    /* the spell's ball, sparks and star */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 37, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_37.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 47, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_47.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 63, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_63.png", NULL, NULL},
    /* the brothers flung by the spell */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 32, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_32.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 36, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_36.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 39, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_39.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 55, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_55.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 56, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_56.png", NULL, NULL},
    /* the brothers shrunk small and tumbling */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 34, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_34.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 58, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_58.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 60, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_60.png", NULL, NULL},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 61, 1, "assets/hires/shape_9_Necro-Farmer-Loraii_frames_61.png", NULL, NULL},
    /* the standing characters: see utility/sprites/paintfigures.sh */
    {"assets/shape_13_Wizard-Priest_16x32_x8.png", 0, 8, "assets/hires/shape_13_Wizard-Priest_frames_0-7.png", NULL,
     NULL},
    {"assets/shape_14_Royal-Set_16x32_x8.png", 0, 8, "assets/hires/shape_14_Royal-Set_frames_0-7.png", NULL,
     NULL},
    {"assets/shape_15_Bartender_16x32_x8.png", 0, 8, "assets/hires/shape_15_Bartender_frames_0-7.png", NULL,
     NULL},
    {"assets/shape_16_Witch_16x32_x8.png", 0, 8, "assets/hires/shape_16_Witch_frames_0-7.png", NULL,
     NULL},
    {"assets/shape_17_Ranger-Beggar_16x32_x8.png", 0, 8, "assets/hires/shape_17_Ranger-Beggar_frames_0-7.png", NULL,
     NULL},
};
#define NUM_SETS ((int)(sizeof(sets) / sizeof(sets[0])))

/* painted frames and the sprites drawn over them, per page: the inventory (do_option) can show
   342 items, each a record */
#define MAX_DRAWS 352
#define MAX_W     64
#define MAX_H     64

struct draw
{
    SDL_Surface * img; /* NULL: an ordinary sprite, its palette indices in visible */
    int           row;
    int           fx, fy, x0, y0, x1, y1;
    uint8_t       visible[MAX_H][MAX_W];
};

/* what each of the two pages had drawn on it */
static struct
{
    struct fpage * page;
    int            count;
    struct draw    draws[MAX_DRAWS];
} pages[2];

static int page_index(struct fpage * page)
{
    for (int i = 0; i < 2; i++)
        if (pages[i].page == page)
            return i;
    for (int i = 0; i < 2; i++)
        if (!pages[i].page)
        {
            pages[i].page = page;
            return i;
        }
    return -1;
}

void hires_attach(const char * png_name, SDL_Surface * sheet)
{
    for (int i = 0; i < NUM_SETS; i++)
    {
        if (strcmp(sets[i].sheet_file, png_name) != 0)
            continue;
        sets[i].sheet = sheet;
        if (!sets[i].img)
        {
            SDL_Surface * raw = IMG_Load(sets[i].file);
            if (raw)
            {
                sets[i].img = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_ARGB8888, 0);
                SDL_FreeSurface(raw);
            }
            RUNLOGF("... painted frames %s: %s", sets[i].file, sets[i].img ? "loaded" : IMG_GetError());
        }
    }
}

SDL_Surface * hires_frame(SDL_Surface * sheet, int frame, int * row)
{
    if (!hires_enabled || !sheet)
        return NULL;
    for (int i = 0; i < NUM_SETS; i++)
        if (sets[i].sheet == sheet && sets[i].img && frame >= sets[i].first &&
            frame < sets[i].first + sets[i].count)
        {
            *row = frame - sets[i].first;
            return sets[i].img;
        }
    return NULL;
}

/* The painted fighters' weapons. The weapon is drawn apart from the figure: in 1987 at an offset
   and in one of 16 orientations for each fighting state (statelist, fmain.c), which put it in the
   1987 hand. The paintings follow the 1987 bodies to a pixel or so (packframes.c fits feet and
   upper body), but not their arms: the painted fists are raised, lowered or held out where the
   1987 ones weren't. So with the art painted the weapon is placed by the painted frame instead:
   its handle in the painted fist, pointing the way the painted forearm does.

   fists[]: each painted fighting frame's fist that holds the weapon, in 1987 pixels from the
   frame's top-left, and the forearm's direction (degrees, anticlockwise from pointing right),
   read off the frames enlarged on a grid (12 November 2026). KEEP_ANGLE is a fist punched at the
   viewer: no direction on the page, so the weapon keeps its 1987 orientation. Frames left out
   keep the 1987 placement: where the fist is hidden behind the body, and the enemies' frames 36,
   37, 44, 45, 52, 53, 60 and 61, which an enemy never fights in (the fight swing turns its states
   6 and 7 into 8, fmain.c). */
#define KEEP_ANGLE 999
static const struct
{
    const char * sheet_file;
    int          frame;
    float        x, y;
    int          angle;
} fists[] = {
    {"assets/shape_0_Julian_16x32_x67.png", 32, 2.25, 16.50, -90},
    {"assets/shape_0_Julian_16x32_x67.png", 33, 4.10, 14.40, -45},
    {"assets/shape_0_Julian_16x32_x67.png", 34, 4.60, 12.80, -25},
    {"assets/shape_0_Julian_16x32_x67.png", 35, 1.30, 9.50, KEEP_ANGLE},
    {"assets/shape_0_Julian_16x32_x67.png", 36, 1.60, 7.40, 90},
    {"assets/shape_0_Julian_16x32_x67.png", 40, 3.00, 15.90, -120},
    {"assets/shape_0_Julian_16x32_x67.png", 41, 1.50, 13.60, -138},
    {"assets/shape_0_Julian_16x32_x67.png", 42, 1.30, 12.90, -148},
    {"assets/shape_0_Julian_16x32_x67.png", 43, 2.00, 10.10, 180},
    {"assets/shape_0_Julian_16x32_x67.png", 44, 3.50, 12.25, -131},
    {"assets/shape_0_Julian_16x32_x67.png", 48, 9.90, 15.40, -90},
    {"assets/shape_0_Julian_16x32_x67.png", 49, 11.40, 13.10, -60},
    {"assets/shape_0_Julian_16x32_x67.png", 50, 11.10, 8.90, 24},
    {"assets/shape_0_Julian_16x32_x67.png", 51, 12.10, 7.10, 30},
    {"assets/shape_0_Julian_16x32_x67.png", 52, 13.40, 11.40, -34},
    {"assets/shape_0_Julian_16x32_x67.png", 56, 7.25, 16.50, -85},
    {"assets/shape_0_Julian_16x32_x67.png", 57, 10.40, 13.75, -37},
    {"assets/shape_0_Julian_16x32_x67.png", 58, 10.80, 12.50, -15},
    {"assets/shape_0_Julian_16x32_x67.png", 59, 9.00, 9.90, 38},
    {"assets/shape_0_Julian_16x32_x67.png", 60, 7.90, 15.50, -64},
    {"assets/shape_1_Phillip_16x32_x67.png", 32, 2.60, 17.10, -95},
    {"assets/shape_1_Phillip_16x32_x67.png", 33, 5.80, 16.25, -50},
    {"assets/shape_1_Phillip_16x32_x67.png", 34, 6.40, 13.60, -27},
    {"assets/shape_1_Phillip_16x32_x67.png", 35, 2.25, 8.25, KEEP_ANGLE},
    {"assets/shape_1_Phillip_16x32_x67.png", 36, 3.90, 7.60, 60},
    {"assets/shape_1_Phillip_16x32_x67.png", 40, 2.75, 14.50, -131},
    {"assets/shape_1_Phillip_16x32_x67.png", 41, 1.50, 14.10, -148},
    {"assets/shape_1_Phillip_16x32_x67.png", 42, 1.75, 12.70, -156},
    {"assets/shape_1_Phillip_16x32_x67.png", 43, 1.90, 11.40, 175},
    {"assets/shape_1_Phillip_16x32_x67.png", 44, 3.40, 13.40, -144},
    {"assets/shape_1_Phillip_16x32_x67.png", 48, 9.60, 14.20, -90},
    {"assets/shape_1_Phillip_16x32_x67.png", 50, 10.25, 8.25, 71},
    {"assets/shape_1_Phillip_16x32_x67.png", 51, 12.90, 11.25, -37},
    {"assets/shape_1_Phillip_16x32_x67.png", 52, 14.25, 9.20, -15},
    {"assets/shape_1_Phillip_16x32_x67.png", 56, 8.10, 16.25, -90},
    {"assets/shape_1_Phillip_16x32_x67.png", 57, 10.10, 14.75, -35},
    {"assets/shape_1_Phillip_16x32_x67.png", 58, 10.00, 12.10, 0},
    {"assets/shape_1_Phillip_16x32_x67.png", 59, 9.20, 8.50, 29},
    {"assets/shape_1_Phillip_16x32_x67.png", 60, 8.80, 9.20, 32},
    {"assets/shape_2_Kevin_16x32_x67.png", 32, 1.60, 17.30, -95},
    {"assets/shape_2_Kevin_16x32_x67.png", 33, 3.50, 15.90, -58},
    {"assets/shape_2_Kevin_16x32_x67.png", 34, 4.60, 13.25, -26},
    {"assets/shape_2_Kevin_16x32_x67.png", 35, 3.60, 9.20, -5},
    {"assets/shape_2_Kevin_16x32_x67.png", 36, 1.10, 12.00, -80},
    {"assets/shape_2_Kevin_16x32_x67.png", 40, 3.50, 14.80, -133},
    {"assets/shape_2_Kevin_16x32_x67.png", 41, 1.80, 14.40, -141},
    {"assets/shape_2_Kevin_16x32_x67.png", 42, 1.40, 10.25, -176},
    {"assets/shape_2_Kevin_16x32_x67.png", 43, 1.50, 8.25, 158},
    {"assets/shape_2_Kevin_16x32_x67.png", 44, 3.80, 14.00, -127},
    {"assets/shape_2_Kevin_16x32_x67.png", 51, 11.75, 9.80, -43},
    {"assets/shape_2_Kevin_16x32_x67.png", 52, 13.00, 13.10, -41},
    {"assets/shape_2_Kevin_16x32_x67.png", 56, 7.60, 16.40, -90},
    {"assets/shape_2_Kevin_16x32_x67.png", 57, 11.60, 14.10, -23},
    {"assets/shape_2_Kevin_16x32_x67.png", 58, 10.40, 9.25, 26},
    {"assets/shape_2_Kevin_16x32_x67.png", 59, 11.40, 6.75, 27},
    {"assets/shape_2_Kevin_16x32_x67.png", 60, 9.75, 8.25, 23},
    {"assets/shape_7_Ghost_16x32_x64.png", 33, 0.60, 9.30, KEEP_ANGLE},
    {"assets/shape_7_Ghost_16x32_x64.png", 35, 0.60, 12.40, -100},
    {"assets/shape_7_Ghost_16x32_x64.png", 41, 0.00, 7.50, 180},
    {"assets/shape_7_Ghost_16x32_x64.png", 43, 3.60, 8.90, 150},
    {"assets/shape_7_Ghost_16x32_x64.png", 49, 10.60, 14.75, -90},
    {"assets/shape_7_Ghost_16x32_x64.png", 51, 11.00, 14.20, -72},
    {"assets/shape_7_Ghost_16x32_x64.png", 57, 14.00, 7.30, 0},
    {"assets/shape_7_Ghost_16x32_x64.png", 59, 9.25, 8.80, 48},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 33, 3.90, 8.00, 90},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 35, 4.00, 7.60, 90},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 41, 2.30, 10.10, 180},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 43, 2.40, 7.00, 129},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 49, 10.00, 9.00, 90},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 51, 10.00, 8.20, 90},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 57, 9.60, 9.80, 18},
    {"assets/shape_8_DKnight-Spiders_16x32_x64.png", 59, 10.10, 8.80, 20},
    {"assets/shape_6_Ogre_16x32_x64.png", 33, 3.90, 15.50, -60},
    {"assets/shape_6_Ogre_16x32_x64.png", 35, 1.25, 14.10, -80},
    {"assets/shape_6_Ogre_16x32_x64.png", 41, 2.40, 14.70, -155},
    {"assets/shape_6_Ogre_16x32_x64.png", 43, 2.40, 14.10, -165},
    {"assets/shape_6_Ogre_16x32_x64.png", 49, 10.40, 14.00, -90},
    {"assets/shape_6_Ogre_16x32_x64.png", 51, 13.50, 13.20, -60},
    {"assets/shape_6_Ogre_16x32_x64.png", 57, 8.80, 16.50, -67},
    {"assets/shape_6_Ogre_16x32_x64.png", 59, 7.60, 14.20, -35},
    {"assets/shape_6_Ogre_16x32_x64.png", 32, 13.10, 12.80, -80},
    {"assets/shape_6_Ogre_16x32_x64.png", 34, 3.75, 8.50, KEEP_ANGLE},
    {"assets/shape_6_Ogre_16x32_x64.png", 40, 0.00, 16.80, -150},
    {"assets/shape_6_Ogre_16x32_x64.png", 42, 0.00, 14.90, -162},
    {"assets/shape_6_Ogre_16x32_x64.png", 48, 11.80, 14.20, -90},
    {"assets/shape_6_Ogre_16x32_x64.png", 50, 11.70, 14.20, -90},
    {"assets/shape_6_Ogre_16x32_x64.png", 56, 7.30, 17.50, -80},
    {"assets/shape_6_Ogre_16x32_x64.png", 58, 10.60, 12.75, 0},
    /* the necromancer (odd frames): open hands, casting; only his wand is drawn there */
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 33, 0.80, 6.20, KEEP_ANGLE},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 35, 0.20, 8.50, KEEP_ANGLE},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 41, 1.30, 11.60, KEEP_ANGLE},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 43, 1.30, 8.25, KEEP_ANGLE},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 49, 11.00, 3.60, KEEP_ANGLE},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 51, 12.10, 9.00, KEEP_ANGLE},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 57, 11.10, 11.50, KEEP_ANGLE},
    {"assets/shape_9_Necro-Farmer-Loraii_16x32_x64.png", 59, 9.90, 9.00, KEEP_ANGLE},
};

/* grips[]: each painted weapon frame (objects 32-47 maces, 48-63 swords, 64-79 daggers, then
   103-110 the wand, one for each facing): where it is held, in 1987 pixels from the frame's
   top-left (a dagger's or sword's: the middle of the handle; a mace's or the wand's: a quarter of
   the way from the end to the head or flame), the way it points from there, in degrees, and how
   far its head, point or flame reaches. Measured from the painted strips by the handle's wood,
   the metal and the flame. Frames 8-15 of each are seen end-on or nearly, and some barely show a handle:
   a reach under 2.5 pixels isn't chosen for a direction. */
static const struct
{
    float x, y;
    int   angle;
    float reach;
} grips[56] = {
    /* mace */
    {2.95, 6.81, -2, 7.0},
    {2.65, 8.25, 22, 7.0},
    {5.24, 10.97, 41, 6.4},
    {5.86, 10.72, 66, 6.3},
    {8.25, 12.68, 94, 5.9},
    {11.90, 11.74, 114, 6.2},
    {12.39, 11.86, 137, 6.6},
    {11.25, 10.07, 157, 7.0},
    {12.25, 7.60, -177, 6.4},
    {9.10, 4.08, -155, 5.9},
    {5.96, 5.38, -25, 5.3},
    {4.78, 4.60, -3, 5.7},
    {8.95, 7.92, 0, 0.0},
    {9.70, 5.62, -174, 3.5},
    {10.81, 10.26, 134, 5.2},
    {6.29, 11.44, 37, 5.3},
    /* sword */
    {3.33, 6.86, 2, 12.6},
    {4.22, 9.50, 20, 12.3},
    {5.24, 11.66, 44, 12.4},
    {6.31, 10.21, 62, 11.6},
    {7.90, 12.18, 93, 12.2},
    {12.39, 12.31, 120, 12.7},
    {11.94, 11.65, 134, 13.3},
    {11.66, 10.22, 156, 12.7},
    {11.72, 7.66, -176, 11.8},
    {12.01, 3.84, -156, 12.2},
    {2.27, 5.34, -25, 13.0},
    {5.40, 4.24, -45, 9.4},
    {7.44, 8.81, 91, 5.4},
    {5.49, 9.80, 43, 8.4},
    {10.18, 9.09, 134, 8.1},
    {6.34, 10.35, 44, 6.3},
    /* dagger */
    {1.50, 6.14, 1, 9.0},
    {2.52, 9.29, 23, 8.4},
    {4.30, 11.72, 48, 8.9},
    {6.17, 10.72, 72, 7.7},
    {8.32, 13.00, 89, 7.6},
    {12.25, 12.55, 114, 8.8},
    {12.39, 11.82, 133, 8.5},
    {12.89, 10.03, 153, 9.0},
    {14.60, 7.35, 179, 8.7},
    {12.56, 4.16, -155, 7.9},
    {1.93, 4.94, -21, 8.1},
    {6.47, 7.24, 0, 0.0},
    {7.31, 9.30, 88, 6.1},
    {10.65, 5.85, -138, 6.4},
    {8.45, 7.00, -57, 5.4},
    {8.41, 8.25, -121, 4.4},
    /* wand */
    {7.75, 8.85, 133, 8.3},
    {7.20, 10.51, 88, 7.1},
    {5.20, 7.89, 47, 8.1},
    {3.46, 4.41, 2, 8.5},
    {4.92, 5.16, -47, 8.4},
    {5.31, 3.67, -89, 7.3},
    {10.03, 5.35, -133, 8.1},
    {11.00, 4.41, 178, 8.2},
};

static int angle_apart(int a, int b)
{
    int d = ((a - b) % 360 + 360) % 360;
    return d > 180 ? 360 - d : d;
}

int hires_weapon(SDL_Surface * sheet, int frame, int * wframe, int * wx, int * wy)
{
    int row, wand = *wframe >= 103 && *wframe < 111;
    if (!(wand || (*wframe >= 32 && *wframe < 80)) || !hires_frame(sheet, frame, &row))
        return 0;
    for (int i = 0; i < NUM_SETS; i++)
        if (sets[i].sheet == sheet && frame >= sets[i].first && frame < sets[i].first + sets[i].count)
        {
            for (int k = 0; k < (int)(sizeof(fists) / sizeof(fists[0])); k++)
                if (fists[k].frame == frame && !strcmp(fists[k].sheet_file, sets[i].sheet_file))
                {
                    /* the wand keeps the way the figure faces */
                    int base = wand ? 0 : 32 + (*wframe - 32) / 16 * 16;
                    int was = wand ? *wframe - 103 + 48 : *wframe - 32, best = was;
                    if (!wand && fists[k].angle != KEEP_ANGLE)
                    {
                        /* the orientation nearest the forearm's; one seen end-on only if it's
                           much nearer, and of two alike the one nearer the 1987 swing */
                        float most = 0;
                        for (int j = base - 32; j < base - 32 + 16; j++)
                            if (grips[j].reach > most)
                                most = grips[j].reach;
                        float least = 1e9f;
                        for (int j = base - 32; j < base - 32 + 16; j++)
                        {
                            if (grips[j].reach < 2.5f)
                                continue;
                            float d = angle_apart(grips[j].angle, fists[k].angle) +
                                      (grips[j].reach < 0.8f * most ? 15 : 0) +
                                      0.01f * angle_apart(grips[j].angle, grips[was].angle);
                            if (d < least)
                            {
                                least = d;
                                best  = j;
                            }
                        }
                    }
                    *wframe = wand ? best - 48 + 103 : best + 32;
                    *wx     = (int)lroundf(fists[k].x - grips[best].x);
                    *wy     = (int)lroundf(fists[k].y - grips[best].y);
                    return 1;
                }
            return 0;
        }
    return 0;
}

int hires_set_info(int i, const char ** sheet_file, int * first, int * count, const char ** file)
{
    if (i < 0 || i >= NUM_SETS)
        return 0;
    *sheet_file = sets[i].sheet_file;
    *first      = sets[i].first;
    *count      = sets[i].count;
    *file       = sets[i].file;
    return 1;
}

void hires_begin_page(struct fpage * page)
{
    int i = page_index(page);
    if (i >= 0)
        pages[i].count = 0;
}

void hires_record(struct fpage * page, SDL_Surface * img, int row, int fx, int fy, int x0, int y0,
                  int x1, int y1, const uint8_t * visible)
{
    int i = page_index(page);
    int w = x1 - x0 + 1, h = y1 - y0 + 1;
    if (i < 0 || w <= 0 || h <= 0)
        return;
    /* past a limit the record is left out, and with it a painted figure (the page has no pixels
       for it) or a sprite over one: said once a run, not every frame */
    static int said_full, said_big;
    if (pages[i].count >= MAX_DRAWS)
    {
        if (!said_full)
            RUNLOGF("!!! hires_record: a page has more than MAX_DRAWS (%d) painted frames and "
                    "sprites over them; the rest aren't drawn (said once)",
                    MAX_DRAWS);
        said_full = 1;
        return;
    }
    if (w > MAX_W || h > MAX_H)
    {
        if (!said_big)
            RUNLOGF("!!! hires_record: a %d x %d record is larger than MAX_W x MAX_H (%d x %d); "
                    "it isn't drawn (said once)",
                    w, h, MAX_W, MAX_H);
        said_big = 1;
        return;
    }
    struct draw * d = &pages[i].draws[pages[i].count++];
    d->img          = img;
    d->row          = row;
    d->fx           = fx;
    d->fy           = fy;
    d->x0           = x0;
    d->y0           = y0;
    d->x1           = x1;
    d->y1           = y1;
    for (int y = 0; y < h; y++)
        memcpy(d->visible[y], visible + y * w, w);
}

int hires_overlaps(struct fpage * page, int x0, int y0, int x1, int y1)
{
    int i = page_index(page);
    if (i < 0)
        return 0;
    for (int k = 0; k < pages[i].count; k++)
    {
        struct draw * d = &pages[i].draws[k];
        if (d->img && x0 <= d->x1 && x1 >= d->x0 && y0 <= d->y1 && y1 >= d->y0)
            return 1;
    }
    return 0;
}

void hires_record_sprite(struct fpage * page, int x0, int y0, int x1, int y1,
                         const uint8_t * pixels)
{
    hires_record(page, NULL, 0, 0, 0, x0, y0, x1, y1, pixels);
}

/* an ordinary sprite drawn after a painted one: its pixels through the page's
   current palette, scaled up without smoothing */
static void draw_sprite(SDL_Renderer * r, SDL_Surface * page_surface, const struct draw * d,
                        SDL_FRect * to)
{
    int w = d->x1 - d->x0 + 1, h = d->y1 - d->y0 + 1;
    if (!page_surface->format->palette)
        return;
    const SDL_Color * pal = page_surface->format->palette->colors;
    int               n   = page_surface->format->palette->ncolors;
    SDL_Surface *     part =
        SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!part)
        return;
    for (int y = 0; y < h; y++)
    {
        uint32_t * dst = (uint32_t *)((uint8_t *)part->pixels + y * part->pitch);
        for (int x = 0; x < w; x++)
        {
            int c  = d->visible[y][x];
            dst[x] = (c == 255 || c >= n)
                         ? 0
                         : 0xff000000u | (pal[c].r << 16) | (pal[c].g << 8) | pal[c].b;
        }
    }
    SDL_Texture * t = SDL_CreateTextureFromSurface(r, part);
    SDL_FreeSurface(part);
    if (!t)
        return;
    SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    SDL_SetTextureScaleMode(t, SDL_ScaleModeNearest);
    SDL_RenderCopyF(r, t, NULL, to);
    SDL_DestroyTexture(t);
}

/* MARK: painted pages */

#define MAX_SHADOWS 8

/* A bitmap's painted copy, zx by zy painted pixels to each of its own. ink is
   transparent where there is nothing painted, so the game's own shows. A
   bitmap with words drawn on it (hires_words) keeps what is loaded into it as
   a base under the ink, and a copy of the game's own of that, lowbase, which
   tells a fill that clears to the background from one that paints a colour. */
static struct
{
    struct BitMap * bm;
    int             zx, zy;
    int             words, keep;
    SDL_Surface *   ink;
    SDL_Surface *   base;
    SDL_Surface *   lowbase;
    SDL_Texture *   ink_tex;
    SDL_Texture *   base_tex;
    int             ink_dirty, base_dirty;
    /* a typeset bitmap (hires_typeset): its words are kept, not drawn, and
       set afresh in the painted letters over a plain background each time
       it is shown, with the placard border if it has one */
    int             typeset, align, centre;
    float           k;
    int             nruns;
    struct typeset_run
    {
        int   x, baseline, width, pen; /* in the bitmap's pixels */
        char  font[32];
        char  s[96];
        int   len;
    } runs[24];
    float frame; /* how much of the placard border is drawn, 0 to 1 */
    int   frame_pen;
    /* a painting that follows the game's colours (the ending's sunset): the
       palette it was painted from, a recoloured copy for the palette now,
       and its words, which keep to their own colour */
    int           follow, over_pen;
    SDL_Color     ref[32];
    Uint32        recol_key;
    SDL_Surface * recol;
    SDL_Texture * recol_tex;
    SDL_Surface * over;
    SDL_Texture * over_tex;
    int           recol_dirty, over_dirty;
} shadows[MAX_SHADOWS];

static Uint8 fade_r = 255, fade_g = 255, fade_b = 255;

extern USHORT textcolors[];

static SDL_Surface * new_layer(int w, int h)
{
    SDL_Surface * s = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888);
    if (s)
    {
        SDL_FillRect(s, NULL, 0);
        SDL_SetSurfaceBlendMode(s, SDL_BLENDMODE_NONE);
    }
    return s;
}

static int find_shadow(struct BitMap * bm)
{
    for (int i = 0; i < MAX_SHADOWS; i++)
        if (shadows[i].bm == bm)
            return i;
    return -1;
}

static int new_shadow(struct BitMap * bm, int zx, int zy)
{
    int i = find_shadow(bm);
    if (i >= 0 && shadows[i].ink)
        return (shadows[i].zx == zx && shadows[i].zy == zy) ? i : -1;
    if (!bm->Surface)
        return -1;
    for (i = i >= 0 ? i : 0; i < MAX_SHADOWS; i++)
        if (!shadows[i].bm || (shadows[i].bm == bm && !shadows[i].ink))
        {
            shadows[i].ink = new_layer(bm->Surface->w * zx, bm->Surface->h * zy);
            if (!shadows[i].ink)
                return -1;
            shadows[i].bm        = bm;
            shadows[i].zx        = zx;
            shadows[i].zy        = zy;
            shadows[i].ink_dirty = 1;
            return i;
        }
    return -1;
}

static SDL_Rect zoomed(int i, int x, int y, int w, int h)
{
    SDL_Rect r = {x * shadows[i].zx, y * shadows[i].zy, w * shadows[i].zx, h * shadows[i].zy};
    return r;
}

static void free_shadow(int i)
{
    if (shadows[i].recol_tex)
        SDL_DestroyTexture(shadows[i].recol_tex);
    if (shadows[i].over_tex)
        SDL_DestroyTexture(shadows[i].over_tex);
    if (shadows[i].recol)
        SDL_FreeSurface(shadows[i].recol);
    if (shadows[i].over)
        SDL_FreeSurface(shadows[i].over);
    if (shadows[i].ink_tex)
        SDL_DestroyTexture(shadows[i].ink_tex);
    if (shadows[i].base_tex)
        SDL_DestroyTexture(shadows[i].base_tex);
    if (shadows[i].ink)
        SDL_FreeSurface(shadows[i].ink);
    if (shadows[i].base)
        SDL_FreeSurface(shadows[i].base);
    if (shadows[i].lowbase)
        SDL_FreeSurface(shadows[i].lowbase);
    memset(&shadows[i], 0, sizeof shadows[i]);
}

/* the painted version of a picture in assets/, if it is a whole multiple of
   w x h; its scale in *zx, *zy */
static SDL_Surface * load_painted(const char * file, int w, int h, int * zx, int * zy)
{
    const char * base = strrchr(file, '/');
    char         path[256];
    snprintf(path, sizeof path, "assets/hires/%s", base ? base + 1 : file);
    SDL_Surface * raw = IMG_Load(path);
    if (!raw)
        return NULL;
    SDL_Surface * img = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_ARGB8888, 0);
    SDL_FreeSurface(raw);
    if (img && (img->w % w || img->h % h || img->w < w || img->h < h))
    {
        RUNLOGF("... painted %s: %d x %d, not a multiple of %d x %d", path, img->w, img->h, w, h);
        SDL_FreeSurface(img);
        return NULL;
    }
    if (img)
    {
        *zx = img->w / w;
        *zy = img->h / h;
        SDL_SetSurfaceBlendMode(img, SDL_BLENDMODE_NONE);
    }
    return img;
}

/* pictures whose painting follows the game's changes to their colours */
static const char * follows_palette[] = {"winpic.png"};

void hires_page_load(const char * file, struct BitMap * bm, int x, int y, int w, int h,
                     const SDL_Palette * pal)
{
    int t = find_shadow(bm);
    if (t >= 0 && shadows[t].typeset)
        free_shadow(t);
    int           zx = 0, zy = 0;
    SDL_Surface * img = load_painted(file, w, h, &zx, &zy);
    int           i   = img ? new_shadow(bm, zx, zy) : find_shadow(bm);
    if (i < 0)
    {
        if (img)
            SDL_FreeSurface(img);
        return;
    }
    SDL_Rect to = zoomed(i, x, y, w, h);
    SDL_FillRect(shadows[i].ink, &to, 0);
    shadows[i].ink_dirty = 1;
    if (shadows[i].words)
    {
        if (!shadows[i].base)
            shadows[i].base = new_layer(shadows[i].ink->w, shadows[i].ink->h);
        if (!shadows[i].lowbase)
            shadows[i].lowbase =
                SDL_CreateRGBSurfaceWithFormat(0, bm->Surface->w, bm->Surface->h, 8,
                                               SDL_PIXELFORMAT_INDEX8);
        if (shadows[i].base && shadows[i].lowbase)
        {
            if (img)
                SDL_BlitSurface(img, NULL, shadows[i].base, &to);
            else
                SDL_FillRect(shadows[i].base, &to, 0);
            shadows[i].base_dirty = 1;
            for (int r = 0; r < h && y + r < bm->Surface->h; r++)
                if (x >= 0 && x + w <= bm->Surface->w)
                    memcpy((Uint8 *)shadows[i].lowbase->pixels + (y + r) * shadows[i].lowbase->pitch + x,
                           (Uint8 *)bm->Surface->pixels + (y + r) * bm->Surface->pitch + x, w);
        }
    }
    else if (img)
        SDL_BlitSurface(img, NULL, shadows[i].ink, &to);

    /* a painting that follows the colours: keep which colour each of the
       game's pixels has, and the painting's words */
    const char * name = strrchr(file, '/') ? strrchr(file, '/') + 1 : file;
    shadows[i].follow = 0;
    for (size_t k = 0; img && pal && !shadows[i].words && k < sizeof follows_palette / sizeof *follows_palette; k++)
        if (!strcmp(name, follows_palette[k]))
            shadows[i].follow = 1;
    if (shadows[i].follow)
    {
        memset(shadows[i].ref, 0, sizeof shadows[i].ref);
        int best = 0, bright = -1;
        for (int c = 0; c < 32 && c < pal->ncolors; c++)
        {
            shadows[i].ref[c] = pal->colors[c];
            int b = pal->colors[c].r + pal->colors[c].g + pal->colors[c].b;
            if (b > bright)
                bright = b, best = c;
        }
        shadows[i].over_pen = best; /* the words are the brightest colour */
        if (!shadows[i].lowbase)
            shadows[i].lowbase = SDL_CreateRGBSurfaceWithFormat(0, bm->Surface->w, bm->Surface->h, 8,
                                                                SDL_PIXELFORMAT_INDEX8);
        if (shadows[i].lowbase)
            for (int r = 0; r < h && y + r < bm->Surface->h; r++)
                if (x >= 0 && x + w <= bm->Surface->w)
                    memcpy((Uint8 *)shadows[i].lowbase->pixels + (y + r) * shadows[i].lowbase->pitch + x,
                           (Uint8 *)bm->Surface->pixels + (y + r) * bm->Surface->pitch + x, w);
        /* The painting's shapes don't match the game's pixel for pixel, so
           each place follows the sky's colour there: dark colours (the
           silhouettes) and the words take the nearest sky colour above or
           below them */
        SDL_Surface * low = shadows[i].lowbase;
        for (int cx = x; low && cx < x + w && cx < low->w; cx++)
        {
            Uint8 * col = (Uint8 *)low->pixels + cx;
            int     n   = low->h;
            Uint8   was[1024];
            for (int r = 0; r < n && r < 1024; r++)
                was[r] = col[r * low->pitch];
            for (int r = y; r < y + h && r < n && r < 1024; r++)
            {
                int c = was[r] & 31;
                SDL_Color k = shadows[i].ref[c];
                if (k.r + k.g + k.b >= 150 && c != shadows[i].over_pen)
                    continue;
                for (int d = 1; d < n; d++)
                {
                    int up = r - d >= y ? was[r - d] & 31 : -1, dn = r + d < y + h && r + d < n ? was[r + d] & 31 : -1;
                    int pick = -1;
                    if (up >= 0 && shadows[i].ref[up].r + shadows[i].ref[up].g + shadows[i].ref[up].b >= 150 && up != shadows[i].over_pen)
                        pick = up;
                    else if (dn >= 0 && shadows[i].ref[dn].r + shadows[i].ref[dn].g + shadows[i].ref[dn].b >= 150 && dn != shadows[i].over_pen)
                        pick = dn;
                    if (pick >= 0)
                    {
                        col[r * low->pitch] = pick;
                        break;
                    }
                    if (up < 0 && dn < 0)
                        break;
                }
            }
        }
        shadows[i].recol_key = 0;
        char words[256];
        snprintf(words, sizeof words, "%.*s-words.png", (int)(strlen(name) - 4), name);
        int           wx = 0, wy = 0;
        SDL_Surface * over = load_painted(words, w, h, &wx, &wy);
        if (over && wx == shadows[i].zx && wy == shadows[i].zy)
        {
            if (!shadows[i].over)
                shadows[i].over = new_layer(shadows[i].ink->w, shadows[i].ink->h);
            if (shadows[i].over)
            {
                SDL_FillRect(shadows[i].over, NULL, 0);
                SDL_BlitSurface(over, NULL, shadows[i].over, &to);
                shadows[i].over_dirty = 1;
            }
        }
        if (over)
            SDL_FreeSurface(over);
    }
    if (img)
        SDL_FreeSurface(img);
}

void hires_page_attach(struct BitMap * bm, const char * file)
{
    int           zx = 0, zy = 0;
    SDL_Surface * img = load_painted(file, bm->Surface->w, bm->Surface->h, &zx, &zy);
    int           i   = img ? new_shadow(bm, zx, zy) : -1;
    if (i >= 0)
    {
        SDL_BlitSurface(img, NULL, shadows[i].ink, NULL);
        shadows[i].keep = 1;
    }
    RUNLOGF("... painted %s: %s", file, i >= 0 ? "attached" : "none");
    if (img)
        SDL_FreeSurface(img);
}

void hires_words(struct BitMap * bm)
{
    int had = find_shadow(bm);
    if (had >= 0)
    {
        shadows[had].words = shadows[had].keep = 1;
        return;
    }
    for (int i = 0; i < MAX_SHADOWS; i++)
        if (!shadows[i].bm)
        {
            /* its scale is set by the first painted picture loaded into it */
            shadows[i].bm    = bm;
            shadows[i].words = 1;
            shadows[i].keep  = 1;
            return;
        }
}

/* a words bitmap's shadow before anything painted is loaded has no ink yet */
static int live(int i)
{
    return i >= 0 && shadows[i].ink;
}

void hires_page_blit(struct BitMap * src, int sx, int sy, struct BitMap * dst, int dx, int dy,
                     int w, int h)
{
    int s = find_shadow(src);
    if (!live(s))
        s = -1;
    int d = s >= 0 ? new_shadow(dst, shadows[s].zx, shadows[s].zy) : find_shadow(dst);
    if (!live(d) || w <= 0 || h <= 0)
        return;
    SDL_Rect to = zoomed(d, dx, dy, w, h);
    if (s >= 0 && shadows[s].zx == shadows[d].zx && shadows[s].zy == shadows[d].zy)
    {
        SDL_Rect from = zoomed(s, sx, sy, w, h);
        SDL_BlitSurface(shadows[s].ink, &from, shadows[d].ink, &to);
    }
    else
        SDL_FillRect(shadows[d].ink, &to, 0);
    shadows[d].ink_dirty = 1;
}

static Uint32 pen_colour(int pen)
{
    USHORT c = (pen >= 0 && pen < 20) ? textcolors[pen] : 0;
    return 0xff000000u | (((c >> 8) & 15) * 17u << 16) | (((c >> 4) & 15) * 17u << 8) |
           (c & 15) * 17u;
}

/* fill part of a words bitmap's ink with a pen: where the background loaded
   into it is mostly that pen, the fill clears to it, otherwise it paints */
static void fill_ink(int i, int x, int y, int w, int h, int pen)
{
    SDL_Surface * low = shadows[i].lowbase;
    if (!low || w <= 0 || h <= 0)
        return;
    int same = 0, all = 0;
    for (int r = y; r < y + h; r++)
        for (int c = x; c < x + w; c++)
            if (r >= 0 && c >= 0 && r < low->h && c < low->w)
            {
                all++;
                same += ((Uint8 *)low->pixels)[r * low->pitch + c] == pen;
            }
    SDL_Rect to = zoomed(i, x, y, w, h);
    SDL_FillRect(shadows[i].ink, &to, same * 2 >= all ? 0 : pen_colour(pen));
    shadows[i].ink_dirty = 1;
}

void hires_fill(struct BitMap * bm, int x0, int y0, int x1, int y1, int pen)
{
    int i = find_shadow(bm);
    if (i >= 0 && shadows[i].typeset)
    {
        /* words wholly inside the rectangle are gone; a fill of the whole
           bitmap takes the border too */
        int n = 0;
        for (int k = 0; k < shadows[i].nruns; k++)
        {
            struct typeset_run * t = &shadows[i].runs[k];
            if (!(t->x >= x0 && t->x + t->width - 1 <= x1 && t->baseline - 7 >= y0 &&
                  t->baseline <= y1))
                shadows[i].runs[n++] = *t;
        }
        shadows[i].nruns = n;
        if (x0 <= 0 && y0 <= 0 && x1 >= bm->Surface->w - 1 && y1 >= bm->Surface->h - 1)
            shadows[i].frame = 0;
        (void)pen;
        return;
    }
    if (!live(i))
        return;
    if (shadows[i].words)
        fill_ink(i, x0, y0, x1 - x0 + 1, y1 - y0 + 1, pen);
    else
    {
        SDL_Rect to = zoomed(i, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
        SDL_FillRect(shadows[i].ink, &to, 0);
        shadows[i].ink_dirty = 1;
    }
}

void hires_scroll(struct BitMap * bm, int dx, int dy, int x0, int y0, int x1, int y1, int pen)
{
    int i = find_shadow(bm);
    if (i >= 0 && shadows[i].typeset)
        return;
    if (!live(i) || !shadows[i].words || dx != 0 || dy <= 0)
    {
        if (live(i))
            hires_fill(bm, x0, y0, x1, y1, -1);
        return;
    }
    SDL_Surface * s  = shadows[i].ink;
    SDL_Rect      r  = zoomed(i, x0, y0, x1 - x0 + 1, y1 - y0 + 1);
    int           by = dy * shadows[i].zy;
    for (int row = r.y; row + by < r.y + r.h; row++)
        memmove((Uint8 *)s->pixels + row * s->pitch + r.x * 4,
                (Uint8 *)s->pixels + (row + by) * s->pitch + r.x * 4, r.w * 4);
    fill_ink(i, x0, y1 - dy + 1, x1 - x0 + 1, dy, pen);
    shadows[i].ink_dirty = 1;
}

/* MARK: painted words */

/* a font's painted letters: assets/hires/<font>.png, one cell per character
   from 32 to 126 in a row, and <font>.txt: cell width and height, the
   baseline's row in a cell, the margin left of where each letter starts,
   then each letter's advance */
#define MAX_FONTS 4
static struct
{
    char          name[32];
    SDL_Surface * img;
    SDL_Texture * tex;
    int           cw, ch, base, margin, adv[99]; /* 95 from 32 to 126, then “ ” ‘ ’ */
    int           count;
} fonts[MAX_FONTS];

static int font_index(const char * name)
{
    for (int i = 0; i < MAX_FONTS; i++)
        if (fonts[i].name[0] && !strcmp(fonts[i].name, name))
            return fonts[i].img ? i : -1;
    for (int i = 0; i < MAX_FONTS; i++)
        if (!fonts[i].name[0])
        {
            char path[256];
            snprintf(fonts[i].name, sizeof fonts[i].name, "%s", name);
            snprintf(path, sizeof path, "assets/hires/%s.txt", name);
            FILE * f  = fopen(path, "r");
            int    ok = f && fscanf(f, "%d %d %d %d", &fonts[i].cw, &fonts[i].ch, &fonts[i].base,
                                    &fonts[i].margin) == 4;
            for (int k = 0; ok && k < 95; k++)
                ok = fscanf(f, "%d", &fonts[i].adv[k]) == 1;
            fonts[i].count = 95;
            while (ok && fonts[i].count < 99 && fscanf(f, "%d", &fonts[i].adv[fonts[i].count]) == 1)
                fonts[i].count++;
            if (f)
                fclose(f);
            snprintf(path, sizeof path, "assets/hires/%s.png", name);
            SDL_Surface * raw = ok ? IMG_Load(path) : NULL;
            if (raw)
            {
                fonts[i].img = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_ARGB8888, 0);
                SDL_FreeSurface(raw);
                SDL_SetSurfaceBlendMode(fonts[i].img, SDL_BLENDMODE_BLEND);
            }
            RUNLOGF("... painted letters %s: %s", name, fonts[i].img ? "loaded" : "none");
            return fonts[i].img ? i : -1;
        }
    return -1;
}

void hires_text(struct BitMap * bm, const char * font, int x, int baseline, int top, int width,
                int height, const char * s, const unsigned char * advances, int len, int fg, int bg)
{
    int i = find_shadow(bm);
    if (i >= 0 && shadows[i].typeset)
    {
        int game = 0;
        for (int k = 0; k < len; k++)
            game += advances[k];
        struct typeset_run * last = shadows[i].nruns ? &shadows[i].runs[shadows[i].nruns - 1] : NULL;
        if (last && last->baseline == baseline && last->x + last->width == x && last->pen == fg)
        {
            /* the game goes on with the line where it left off */
            for (int k = 0; k < len && last->len < (int)sizeof last->s - 1; k++)
                last->s[last->len++] = s[k];
            last->s[last->len] = 0;
            last->width += game;
        }
        else if (shadows[i].nruns < (int)(sizeof shadows[i].runs / sizeof shadows[i].runs[0]))
        {
            struct typeset_run * t = &shadows[i].runs[shadows[i].nruns++];
            t->x        = x;
            t->baseline = baseline;
            t->width    = game;
            t->pen      = fg;
            snprintf(t->font, sizeof t->font, "%s", font);
            t->len = len < (int)sizeof t->s - 1 ? len : (int)sizeof t->s - 1;
            memcpy(t->s, s, t->len);
            t->s[t->len] = 0;
        }
        (void)top, (void)width, (void)height, (void)bg;
        return;
    }
    if (!live(i) || !shadows[i].words)
    {
        if (live(i))
            hires_fill(bm, x, top, x + width - 1, top + height - 1, -1);
        return;
    }
    fill_ink(i, x, top, width, height, bg);
    int f = font_index(font);
    if (f < 0)
        return;
    int    zx = shadows[i].zx, zy = shadows[i].zy;
    Uint32 c  = pen_colour(fg);
    SDL_SetSurfaceColorMod(fonts[f].img, (c >> 16) & 255, (c >> 8) & 255, c & 255);
    int by = (baseline + 1) * zy - zy / 3; /* the baseline, painted */
    /* the letters are set at their own widths; where the game goes on with a
       line just where it left off, the painted line goes on where it ended */
    static struct BitMap * last_bm;
    static int             last_y, last_end, last_at;
    int                    total = 0, game = 0;
    for (int k = 0; k < len; k++)
    {
        game += advances[k];
        if (s[k] >= 32 && s[k] < 127)
            total += fonts[f].adv[s[k] - 32];
    }
    double at = x * zx;
    if (bm == last_bm && baseline == last_y && x == last_end)
        at = last_at;
    /* no further than the game's own would reach, and its end of the line */
    int    room    = (x + game) * zx + zx * 4 - (int)at;
    double squeeze = total > room && room > 0 ? (double)room / total : 1.0;
    for (int k = 0; k < len; k++)
    {
        if (s[k] < 32 || s[k] >= 127)
            continue;
        int g = s[k] - 32;
        if (s[k] != ' ')
        {
            SDL_Rect from = {g * fonts[f].cw, 0, fonts[f].cw, fonts[f].ch};
            SDL_Rect to   = {(int)(at - fonts[f].margin * squeeze), by - fonts[f].base,
                             (int)(fonts[f].cw * squeeze + 0.5), fonts[f].ch};
            SDL_BlitScaled(fonts[f].img, &from, shadows[i].ink, &to);
        }
        at += fonts[f].adv[g] * squeeze;
    }
    last_bm  = bm;
    last_y   = baseline;
    last_end = x + game;
    last_at  = (int)at;
    shadows[i].ink_dirty = 1;
}

void hires_typeset(struct BitMap * bm, int zx, int zy, int align, int centre, float k)
{
    int i = find_shadow(bm);
    if (i >= 0 && shadows[i].typeset)
        return;
    if (i >= 0)
        free_shadow(i);
    for (i = 0; i < MAX_SHADOWS; i++)
        if (!shadows[i].bm)
        {
            shadows[i].bm      = bm;
            shadows[i].zx      = zx;
            shadows[i].zy      = zy;
            shadows[i].typeset = 1;
            shadows[i].align   = align;
            shadows[i].centre  = centre;
            shadows[i].k       = k;
            return;
        }
}

void hires_placard(struct BitMap * bm)
{
    /* the placard's border runs round 0..288 x 0..124 of the page */
    hires_typeset(bm, 8, 8, HIRES_CENTRE, 144, 1.2f);
}

void hires_placard_frame(struct BitMap * bm, float done, int pen)
{
    hires_placard(bm);
    int i = find_shadow(bm);
    if (i >= 0 && shadows[i].typeset)
    {
        shadows[i].frame     = done;
        shadows[i].frame_pen = pen;
    }
}

void hires_typeset_end(void)
{
    for (int i = 0; i < MAX_SHADOWS; i++)
        if (shadows[i].typeset)
            free_shadow(i);
}

void hires_page_fade(int r, int g, int b)
{
    fade_r = r * 255 / 100;
    fade_g = g * 255 / 100;
    fade_b = b * 255 / 100;
}

void hires_pages_end(void)
{
    for (int i = 0; i < MAX_SHADOWS; i++)
        if (shadows[i].bm && !shadows[i].keep)
            free_shadow(i);
}

static void draw_layer(SDL_Renderer * r, SDL_Surface * layer, SDL_Texture ** tex, int * dirty,
                       const SDL_Rect * from, const SDL_Rect * dr, Uint8 cr, Uint8 cg, Uint8 cb)
{
    if (!layer)
        return;
    if (!*tex)
    {
        *tex = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC, layer->w,
                                 layer->h);
        if (!*tex)
            return;
        SDL_SetTextureBlendMode(*tex, SDL_BLENDMODE_BLEND);
        SDL_SetTextureScaleMode(*tex, SDL_ScaleModeLinear);
        *dirty = 1;
    }
    if (*dirty)
    {
        SDL_UpdateTexture(*tex, NULL, layer->pixels, layer->pitch);
        *dirty = 0;
    }
    SDL_SetTextureColorMod(*tex, cr, cg, cb);
    SDL_RenderCopy(r, *tex, from, dr);
}

/* the placard border: a Greek key in a band 12 pixels deep round the page's
   0..288 x 0..124, square spirals in the corners; x, y in page pixels */
struct frame_draw
{
    SDL_Renderer * r;
    float          ox, oy, sx, sy, w; /* device position of page 0,0, scale, stroke */
};

static void frame_line(struct frame_draw * f, float x0, float y0, float x1, float y1)
{
    float  h = f->w / 2;
    SDL_FRect q;
    q.x = f->ox + (x0 < x1 ? x0 : x1) * f->sx - h;
    q.y = f->oy + (y0 < y1 ? y0 : y1) * f->sy - h;
    q.w = (x0 < x1 ? x1 - x0 : x0 - x1) * f->sx + f->w;
    q.h = (y0 < y1 ? y1 - y0 : y0 - y1) * f->sy + f->w;
    SDL_RenderFillRectF(f->r, &q);
}

/* a line along one side: a runs along the side, b in from its outer edge */
static void side_line(struct frame_draw * f, int side, float a0, float b0, float a1, float b1)
{
    const float L = 0, T = 0, R = 288, B = 124;
    float       p[4][2] = {{L + a0, T + b0}, {R - b0, T + a0}, {R - a0, B - b0}, {L + b0, B - a0}};
    float       q[4][2] = {{L + a1, T + b1}, {R - b1, T + a1}, {R - a1, B - b1}, {L + b1, B - a1}};
    frame_line(f, p[side][0], p[side][1], q[side][0], q[side][1]);
}

static void draw_frame(struct frame_draw * f, float done)
{
    const float len[4] = {288, 124, 288, 124};
    for (int side = 0; side < 4; side++)
    {
        /* the corner where this side starts: a square spiral */
        if (done > 0)
        {
            side_line(f, side, 0, 0, 12, 0);
            side_line(f, side, 12, 0, 12, 12);
            side_line(f, side, 12, 12, 0, 12);
            side_line(f, side, 0, 12, 0, 0);
            side_line(f, side, 4, 4, 8, 4);
            side_line(f, side, 8, 4, 8, 8);
            side_line(f, side, 8, 8, 4, 8);
            side_line(f, side, 4, 8, 4, 4);
        }
        float run = len[side] - 24;
        int   n   = (int)(run / 16 + 0.5f);
        float u   = run / n, s = u / 16;
        int   shown = (int)(n * done + 0.999f);
        for (int k = 0; k < shown && k < n; k++)
        {
            float a = 12 + k * u;
            /* the rails, and a key hooked to the inner one */
            side_line(f, side, a, 0, a + u, 0);
            side_line(f, side, a, 12, a + u, 12);
            side_line(f, side, a, 12, a, 0);
            side_line(f, side, a + 12 * s, 0, a + 12 * s, 8);
            side_line(f, side, a + 12 * s, 8, a + 4 * s, 8);
            side_line(f, side, a + 4 * s, 8, a + 4 * s, 4);
            side_line(f, side, a + 4 * s, 4, a + 8 * s, 4);
        }
    }
}

/* which of a font's letters stands for s[k]: straight quotes become curly
   ones where the font has them, opening after a space or at the start */
static int glyph_at(int f, const char * s, int k)
{
    if (s[k] < 32 || s[k] >= 127)
        return -1;
    int opening = k == 0 || s[k - 1] == ' ' || s[k - 1] == '(';
    if (s[k] == '"' && fonts[f].count >= 97)
        return opening ? 95 : 96;
    if (s[k] == '\'' && fonts[f].count >= 99)
        return opening ? 97 : 98;
    return s[k] - 32;
}

static void draw_typeset(SDL_Renderer * r, SDL_Surface * page_surface, const SDL_Rect * sr,
                         const SDL_Rect * dr, int i)
{
    SDL_Color * pal = page_surface->format->palette ? page_surface->format->palette->colors : NULL;
    if (!pal)
        return;
    float sx = (float)dr->w / sr->w, sy = (float)dr->h / sr->h;
    float ox = dr->x - sr->x * sx, oy = dr->y - sr->y * sy;
    int   zx = shadows[i].zx, zy = shadows[i].zy;
    float k  = shadows[i].k;

    /* the plain background hides the game's own letters */
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(r, pal[0].r, pal[0].g, pal[0].b, 255);
    SDL_RenderFillRect(r, dr);
    SDL_RenderSetClipRect(r, dr);

    if (shadows[i].frame > 0)
    {
        SDL_Color         c = pal[shadows[i].frame_pen & 31];
        struct frame_draw f = {r, ox, oy, sx, sy, sx * 0.9f};
        SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
        draw_frame(&f, shadows[i].frame);
    }

    for (int n = 0; n < shadows[i].nruns; n++)
    {
        struct typeset_run * t = &shadows[i].runs[n];
        int                  ft = font_index(t->font);
        if (ft < 0)
            continue;
        if (!fonts[ft].tex)
        {
            fonts[ft].tex = SDL_CreateTextureFromSurface(r, fonts[ft].img);
            if (!fonts[ft].tex)
                continue;
            SDL_SetTextureBlendMode(fonts[ft].tex, SDL_BLENDMODE_BLEND);
            SDL_SetTextureScaleMode(fonts[ft].tex, SDL_ScaleModeLinear);
        }
        /* the words without the spaces the game lines them up with */
        const char * s = t->s;
        int          len = t->len;
        int          lead = 0;
        if (shadows[i].align != HIRES_LEFT)
        {
            while (len > 0 && s[0] == ' ')
                s++, len--, lead++;
            while (len > 0 && s[len - 1] == ' ')
                len--;
        }
        float total = 0; /* in the font's pixels */
        for (int c = 0; c < len; c++)
            if (glyph_at(ft, s, c) >= 0)
                total += fonts[ft].adv[glyph_at(ft, s, c)] * k;
        float left; /* in the bitmap's pixels */
        if (shadows[i].align == HIRES_LEFT)
            left = t->x;
        else if (shadows[i].align == HIRES_CENTRE)
            left = shadows[i].centre - total / zx / 2;
        else
            left = t->x + t->width / 2.0f - total / zx / 2;
        float by = ((t->baseline + 1) * zy - zy / 3.0f) / zy; /* the baseline, in rows */
        SDL_Color c = pal[t->pen & 31];
        SDL_SetTextureColorMod(fonts[ft].tex, c.r, c.g, c.b);
        float at = 0;
        for (int g = 0; g < len; g++)
        {
            int gi = glyph_at(ft, s, g);
            if (gi < 0)
                continue;
            if (s[g] != ' ')
            {
                SDL_Rect  from = {gi * fonts[ft].cw, 0, fonts[ft].cw, fonts[ft].ch};
                SDL_FRect to   = {ox + (left + (at - fonts[ft].margin * k) / zx) * sx,
                                  oy + (by - fonts[ft].base * k / zy) * sy,
                                  fonts[ft].cw * k / zx * sx, fonts[ft].ch * k / zy * sy};
                SDL_RenderCopyF(r, fonts[ft].tex, &from, &to);
            }
            at += fonts[ft].adv[gi] * k;
        }
    }
    SDL_RenderSetClipRect(r, NULL);
}

/* a painting that follows the colours: each of its pixels is scaled, colour
   by colour, as the game's colour under it has changed from the one it was
   painted from, blended smoothly between the game's pixels */
static void draw_following(SDL_Renderer * r, const SDL_Palette * pal, int i, const SDL_Rect * from,
                           const SDL_Rect * dr)
{
    SDL_Surface * low = shadows[i].lowbase;
    SDL_Surface * ink = shadows[i].ink;
    if (!low || !ink)
        return;
    Uint32 key = 2166136261u, any = 0;
    for (int c = 0; c < 32 && c < pal->ncolors; c++)
    {
        key = (key ^ (pal->colors[c].r | pal->colors[c].g << 8 | pal->colors[c].b << 16)) * 16777619u;
        any |= pal->colors[c].r | pal->colors[c].g | pal->colors[c].b;
    }
    if (!any)
        return; /* all black: the game's own black shows */
    if (!shadows[i].recol)
        shadows[i].recol = new_layer(ink->w, ink->h);
    if (!shadows[i].recol)
        return;
    if (key != shadows[i].recol_key)
    {
        /* each colour's change, channel by channel, and in brightness only
           (no brighter): dark parts of the painting only dim, so they don't
           take on the sky's new hue */
        float f[32][4];
        for (int c = 0; c < 32; c++)
        {
            SDL_Color now = c < pal->ncolors ? pal->colors[c] : (SDL_Color){0, 0, 0, 255};
            SDL_Color was = shadows[i].ref[c];
            f[c][0] = (now.r + 8.0f) / (was.r + 8.0f);
            f[c][1] = (now.g + 8.0f) / (was.g + 8.0f);
            f[c][2] = (now.b + 8.0f) / (was.b + 8.0f);
            f[c][3] = (0.3f * now.r + 0.59f * now.g + 0.11f * now.b + 8.0f) /
                      (0.3f * was.r + 0.59f * was.g + 0.11f * was.b + 8.0f);
            if (f[c][3] > 1)
                f[c][3] = 1;
        }
        int    zx = shadows[i].zx, zy = shadows[i].zy, lw = low->w, lh = low->h;
        Uint8 *lp = low->pixels;
        /* each of the game's pixels' change, smoothed over its neighbours,
           since the game's colours are dithered */
        float * g = malloc(sizeof(float) * 4 * lw * lh);
        float * t = malloc(sizeof(float) * 4 * lw * lh);
        if (!g || !t)
        {
            free(g);
            free(t);
            return;
        }
        for (int yy = 0; yy < lh; yy++)
            for (int xx = 0; xx < lw; xx++)
                memcpy(g + 4 * (yy * lw + xx), f[lp[yy * low->pitch + xx] & 31], sizeof(float) * 4);
        const int R = 3;
        for (int pass = 0; pass < 2; pass++)
        {
            for (int yy = 0; yy < lh; yy++) /* across */
                for (int xx = 0; xx < lw; xx++)
                    for (int k = 0; k < 4; k++)
                    {
                        float sum = 0;
                        int   n   = 0;
                        for (int dx = -R; dx <= R; dx++)
                            if (xx + dx >= 0 && xx + dx < lw)
                                sum += g[4 * (yy * lw + xx + dx) + k], n++;
                        t[4 * (yy * lw + xx) + k] = sum / n;
                    }
            for (int yy = 0; yy < lh; yy++) /* down */
                for (int xx = 0; xx < lw; xx++)
                    for (int k = 0; k < 4; k++)
                    {
                        float sum = 0;
                        int   n   = 0;
                        for (int dy = -R; dy <= R; dy++)
                            if (yy + dy >= 0 && yy + dy < lh)
                                sum += t[4 * ((yy + dy) * lw + xx) + k], n++;
                        g[4 * (yy * lw + xx) + k] = sum / n;
                    }
        }
        free(t);
        for (int py = 0; py < ink->h; py++)
        {
            float  v  = (py + 0.5f) / zy - 0.5f;
            int    y0 = v < 0 ? 0 : (int)v, y1 = y0 + 1 < lh ? y0 + 1 : lh - 1;
            float  ty = v < 0 ? 0 : v - y0;
            Uint32 *src = (Uint32 *)((Uint8 *)ink->pixels + py * ink->pitch);
            Uint32 *dst = (Uint32 *)((Uint8 *)shadows[i].recol->pixels + py * shadows[i].recol->pitch);
            for (int px = 0; px < ink->w; px++)
            {
                float u  = (px + 0.5f) / zx - 0.5f;
                int   x0 = u < 0 ? 0 : (int)u, x1 = x0 + 1 < lw ? x0 + 1 : lw - 1;
                float tx = u < 0 ? 0 : u - x0;
                const float * a = g + 4 * (y0 * lw + x0), *b = g + 4 * (y0 * lw + x1);
                const float * c = g + 4 * (y1 * lw + x0), *d = g + 4 * (y1 * lw + x1);
                Uint32 s = src[px], out = s & 0xff000000u;
                float  lum = 0.3f * ((s >> 16) & 255) + 0.59f * ((s >> 8) & 255) + 0.11f * (s & 255);
                float  wt  = lum < 40 ? 0 : lum > 100 ? 1 : (lum - 40) / 60;
                float  dim = (a[3] * (1 - tx) + b[3] * tx) * (1 - ty) + (c[3] * (1 - tx) + d[3] * tx) * ty;
                for (int k = 0; k < 3; k++)
                {
                    float m = (a[k] * (1 - tx) + b[k] * tx) * (1 - ty) + (c[k] * (1 - tx) + d[k] * tx) * ty;
                    m       = dim + (m - dim) * wt;
                    int   sh = 16 - 8 * k; /* ARGB: r, g, b */
                    float val = ((s >> sh) & 255) * m;
                    out |= (Uint32)(val > 255 ? 255 : val) << sh;
                }
                dst[px] = out;
            }
        }
        free(g);
        shadows[i].recol_key   = key;
        shadows[i].recol_dirty = 1;
    }
    draw_layer(r, shadows[i].recol, &shadows[i].recol_tex, &shadows[i].recol_dirty, from, dr, 255,
               255, 255);
    SDL_Color w = shadows[i].over_pen < pal->ncolors ? pal->colors[shadows[i].over_pen]
                                                     : (SDL_Color){255, 255, 255, 255};
    draw_layer(r, shadows[i].over, &shadows[i].over_tex, &shadows[i].over_dirty, from, dr, w.r, w.g,
               w.b);
}

static void draw_shadow(SDL_Renderer * r, SDL_Surface * page_surface, const SDL_Rect * sr,
                        const SDL_Rect * dr)
{
    for (int i = 0; i < MAX_SHADOWS; i++)
    {
        if (shadows[i].typeset && shadows[i].bm && shadows[i].bm->Surface == page_surface)
        {
            draw_typeset(r, page_surface, sr, dr, i);
            continue;
        }
        if (!live(i) || shadows[i].bm->Surface != page_surface)
            continue;
        Uint8 cr = fade_r, cg = fade_g, cb = fade_b;
        if (shadows[i].words && page_surface->format->palette)
        {
            /* the words' viewport fades through its colours: white is pen 1 */
            SDL_Color w = page_surface->format->palette->colors[1];
            cr = w.r, cg = w.g, cb = w.b;
        }
        SDL_Rect from = zoomed(i, sr->x, sr->y, sr->w, sr->h);
        if (shadows[i].follow && page_surface->format->palette)
        {
            draw_following(r, page_surface->format->palette, i, &from, dr);
            continue;
        }
        draw_layer(r, shadows[i].base, &shadows[i].base_tex, &shadows[i].base_dirty, &from, dr,
                   cr, cg, cb);
        draw_layer(r, shadows[i].ink, &shadows[i].ink_tex, &shadows[i].ink_dirty, &from, dr, cr,
                   cg, cb);
    }
}

/* MARK: the witch's beam */

/* two paintings of the beam, shown in turn so it flickers: 400 x 120, 4 to a page pixel,
   pointing right from the witch at (0, 60); premultiplied, see-through where black */
#define BEAM_Z      4
#define BEAM_PIVOT  60
#define BEAM_FLICK  7 /* frames each painting is shown (about 120 ms): counted in frames, not read
                          from the clock, so what the window shows follows the play alone */
static const char * beam_file[2] = {"assets/hires/witch_beam_1.png", "assets/hires/witch_beam_2.png"};
static SDL_Surface * beam_img[2];
static SDL_Texture * beam_tex[2];
static int           beam_tried;

extern BYTE witchpoints[];
extern uint32_t frame_counter; /* sdlsubs.c */

int hires_witch_beam(void)
{
    if (!hires_enabled)
        return 0;
    if (!beam_tried)
    {
        beam_tried = 1;
        for (int i = 0; i < 2; i++)
        {
            beam_img[i] = IMG_Load(beam_file[i]);
            RUNLOGF("... witch's beam %s: %s", beam_file[i], beam_img[i] ? "loaded" : IMG_GetError());
        }
    }
    return beam_img[0] && beam_img[1];
}

/* the beam of the page shown, if it wasn't complemented into the page: drawn under the
   painted figures, as the original drew it under the figures */
static void draw_witch_beam(SDL_Renderer * r, SDL_Surface * page_surface, const SDL_Rect * sr,
                            const SDL_Rect * dr)
{
    struct fpage * p = NULL;
    if (fp_viewing && fp_viewing->ri_page->BitMap->Surface == page_surface)
        p = fp_viewing;
    else if (fp_drawing && fp_drawing->ri_page->BitMap->Surface == page_surface)
        p = fp_drawing;
    if (!p || !p->wflag || p->wdrawn || !hires_witch_beam())
        return;

    int i = (frame_counter / BEAM_FLICK) & 1;
    if (!beam_tex[i])
    {
        beam_tex[i] = SDL_CreateTextureFromSurface(r, beam_img[i]);
        if (!beam_tex[i])
            return;
        SDL_SetTextureScaleMode(beam_tex[i], SDL_ScaleModeLinear);
        /* premultiplied alpha: the painting's colour is added, the page dimmed by its opacity */
        SDL_BlendMode pre = SDL_ComposeCustomBlendMode(
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD,
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA, SDL_BLENDOPERATION_ADD);
        if (SDL_SetTextureBlendMode(beam_tex[i], pre) != 0)
        {
            RUNLOGF("... witch's beam: no premultiplied blending here (%s), adding instead", SDL_GetError());
            SDL_SetTextureBlendMode(beam_tex[i], SDL_BLENDMODE_ADD);
        }
    }

    /* the middle of the wedge: the table's far point for witchdir, 100 pixels out */
    const BYTE * w     = witchpoints + (p->witchdir & 63) * 4;
    double       angle = atan2(w[1], w[0]) * 180.0 / M_PI;

    float sx = (float)dr->w / sr->w, sy = (float)dr->h / sr->h;
    float px = dr->x + (p->witchx - sr->x) * sx, py = dr->y + (p->witchy - sr->y) * sy;
    SDL_FRect  to     = {px, py - BEAM_PIVOT * sy / BEAM_Z, beam_img[i]->w * sx / BEAM_Z,
                         beam_img[i]->h * sy / BEAM_Z};
    SDL_FPoint centre = {0, BEAM_PIVOT * sy / BEAM_Z};

    /* the original drew it through a layer over the map's 19 x 6 tiles */
    SDL_Rect map  = {dr->x + (int)((0 - sr->x) * sx), dr->y + (int)((0 - sr->y) * sy),
                     (int)(16 * 19 * sx), (int)(6 * 32 * sy)};
    SDL_Rect clip;
    if (!SDL_IntersectRect(&map, dr, &clip))
        return;
    SDL_RenderSetClipRect(r, &clip);
    SDL_RenderCopyExF(r, beam_tex[i], NULL, &to, angle, &centre, SDL_FLIP_NONE);
    SDL_RenderSetClipRect(r, NULL);
}

/* a draw's painted frame, the part of it the 1987 bitmap showed (its mask), cut from the painted
   strip and laid over the window at the draw's place */
static void draw_painted(SDL_Renderer * r, const struct draw * d, const SDL_Rect * sr,
                         const SDL_Rect * dr, float sx, float sy)
{
    /* the painted strip's scale: frames are a whole multiple of the sheet's */
    int frame_w = 0;
    for (int s = 0; s < NUM_SETS; s++)
        if (sets[s].img == d->img && sets[s].sheet)
            frame_w = sets[s].sheet->w;
    if (frame_w <= 0)
        return;
    int Z = d->img->w / frame_w;
    int w = d->x1 - d->x0 + 1, h = d->y1 - d->y0 + 1;

    SDL_Surface * part =
        SDL_CreateRGBSurfaceWithFormat(0, w * Z, h * Z, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!part)
        return;
    SDL_FillRect(part, NULL, 0);
    int frame_h = 0;
    for (int s = 0; s < NUM_SETS; s++)
        if (sets[s].img == d->img)
            frame_h = d->img->h / sets[s].count;
    for (int y = 0; y < h * Z; y++)
    {
        int ly = y / Z;
        int iy = d->row * frame_h + (d->y0 - d->fy) * Z + y;
        if (iy < 0 || iy >= d->img->h)
            continue;
        const uint32_t * src =
            (const uint32_t *)((const uint8_t *)d->img->pixels + iy * d->img->pitch);
        uint32_t * dst = (uint32_t *)((uint8_t *)part->pixels + y * part->pitch);
        for (int x = 0; x < w * Z; x++)
        {
            int ix = (d->x0 - d->fx) * Z + x;
            if (ix >= 0 && ix < d->img->w && d->visible[ly][x / Z])
                dst[x] = src[ix];
        }
    }
    SDL_Texture * t = SDL_CreateTextureFromSurface(r, part);
    SDL_FreeSurface(part);
    if (!t)
        return;
    SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    SDL_SetTextureScaleMode(t, SDL_ScaleModeLinear);
    SDL_FRect to = {dr->x + (d->x0 - sr->x) * sx, dr->y + (d->y0 - sr->y) * sy, w * sx,
                    h * sy};
    SDL_RenderCopyF(r, t, NULL, &to);
    SDL_DestroyTexture(t);
}

void hires_draw(SDL_Renderer * r, SDL_Surface * page_surface, const SDL_Rect * sr,
                const SDL_Rect * dr)
{
    if (!hires_enabled || sr->w <= 0 || sr->h <= 0)
        return;
    draw_witch_beam(r, page_surface, sr, dr);
    draw_shadow(r, page_surface, sr, dr);
    for (int i = 0; i < 2; i++)
    {
        if (!pages[i].page || pages[i].page->ri_page->BitMap->Surface != page_surface)
            continue;
        float sx = (float)dr->w / sr->w, sy = (float)dr->h / sr->h;
        SDL_RenderSetClipRect(r, dr);
        for (int k = 0; k < pages[i].count; k++)
        {
            struct draw * d = &pages[i].draws[k];
            if (!d->img)
            {
                SDL_FRect to = {dr->x + (d->x0 - sr->x) * sx, dr->y + (d->y0 - sr->y) * sy,
                                (d->x1 - d->x0 + 1) * sx, (d->y1 - d->y0 + 1) * sy};
                draw_sprite(r, page_surface, d, &to);
                continue;
            }
            draw_painted(r, d, sr, dr, sx, sy);
        }
        SDL_RenderSetClipRect(r, NULL);
    }
}
