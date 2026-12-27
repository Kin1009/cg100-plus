/* BACKPIC: Display Settings > Background: a picture of one's own behind every screen (backpic.c) */
#pragma once
#include <stdbool.h>
/* the picture shown as the settings and the theme say, or taken away. After theme_set (which takes it away), and never at every key:
   it reads a file */
void back_load(void);
/* the row's value: "Off", or the picture's name */
char const *back_name(void);
/* Picture Level: its row is there while a picture is on */
bool back_on(void);
char const *back_strength(void);
void back_choose_strength(void (*behind)(void));
/* the row's list: Off and the pictures in My files */
void back_choose(void (*behind)(void));
