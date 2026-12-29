/* Vietnam's school science and maths (the .txt files in cgos/vn, tools/mkvn.py), shown while the language is Vietnamese. A part: .CGVN.CGP */
#ifndef VNSCH_H
#define VNSCH_H
#include <stdbool.h>

#define VN_VALENCY "H\346\024a tr\351\256"

enum { VN_BACK, VN_HOME, VN_OLD };          /* VN_OLD: the row that leads to the English exam's screens was taken */
int vn_open(bool maths, bool old, int science);      /* old: there is such a row. science: 0 Physics, 1 Chemistry, 2 Biology: only that one's pages; -1: ask */
#endif
