cd /Volumes/Code/cg100-plus/cgos/sim; python3 $S/mac/edit_sim.py sim.c $S/mac/sim.c
nice gcc -w -O1 -g -DM2_HOST -DSIM_COST_ON -I. -I../src -include fxprintf.h -include simhost.h -D_XOPEN_SOURCE=700 -D_DARWIN_C_SOURCE -DSIM_WRAP_TEXT -c $S/mac/sim.c -o $S/mac/sim.o
B=$S/simQ; gcc -g -Wl,-alias,___wrap_os_text,_os_text -Wl,-alias,___wrap_m2_draw,_m2_draw -Wl,-alias,___wrap_m2_draw_color,_m2_draw_color -o $S/mac/csim/sim $S/mac/sim.o $(ls $B/obj/*.o | grep -v '/sim.o$') $B/objpy/*.o $B/objpy129/*.o $B/assets.o -lm
