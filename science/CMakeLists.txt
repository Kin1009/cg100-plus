# Vietnam's school science and maths as an add-in of its own (.CGVNSCI.g3a): the pages CG100+ has in .CGVN.CGP
# (cgos/vn/*.txt, tools/mkvn.py), with CG100+'s Casio letters (cgos/src/osfont.c) and nothing else of it.
cmake_minimum_required(VERSION 3.15)
project(Science VERSION 1.0 LANGUAGES C ASM)
include(${CMAKE_CURRENT_SOURCE_DIR}/../lib/cg100.cmake)

set(CGOS "${CMAKE_CURRENT_SOURCE_DIR}/../cgos/src")
cg100_addin(TARGET science FILE ".CGVNSCI.g3a" NAME "Science"
  ICON_UNS assets/icon-uns.png ICON_SEL assets/icon-sel.png
  SOURCES src/main.c "${CGOS}/osfont.c")
target_include_directories(science PRIVATE "${CGOS}")
