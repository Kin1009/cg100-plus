/* BACKPIC: Display Settings > Background: a faint picture behind every screen (backpic.c) */
#pragma once
#include <stdbool.h>
/* the picture shown as the settings and the theme say, or taken away. After theme_set (which takes it away), and never at every key:
   it reads a file */
void back_load(void);
/* the row's value: "Off", or the picture's name */
char const *back_name(void);
/* the row's list: Off and the pictures in My files */
void back_choose(void (*behind)(void));
