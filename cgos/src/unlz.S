! V200SIZE: int unlz(uint8_t *out, uint8_t const *z, int n): unpacks a part (parts.c). lib/host/lzpack.c packed it and says how; coldlink.py
! has tried that it unpacks to the same bytes, and parts.c's sum() says that it is that one: so nothing is checked here. The packed bytes may
! lie behind the room for the unpacked ones, as far as coldlink.py's ROOM: no byte is written past what is unpacked. In assembler because
! opening Solve a Question unpacks two million bytes here.
!
! V210PERF: each of the 256 tokens has its own place to go on at (a table), so nothing of what it says is worked out: 30 instructions for one
! instead of 60. Two literals fall into one, and that into the match. The last token is one of a match of 2 and the distance before: only there
! the end is looked for.
!
! r4 where the next byte goes, r5 the packed bytes, r6 their end, r2 minus the distance, r7 the byte after the token, r1 a match's source, r8 out,
! r9 the table, r10 to r14: -256, -512, -65536, -131072, -196608. Copies of a few bytes jump into a row of moves, as many before its end as there
! are bytes; those go to @(16 - bytes .. 15, 16 before the end)
    .text

! on with the next token, n bytes further
    .macro NEXT n
    mov.b @r5+, r0
    .if \n
    add #\n, r4
    .endif
    extu.b r0, r0
    shll2 r0
    mov.l @(r0, r9), r1
    jmp @r1
    mov.b @r5+, r7
    .endm
    .macro COPY n
    .irp i, 0, 1, 2, 3, 4, 5, 6, 7, 8
    .if \i < \n
    mov.b @r1+, r0
    mov.b r0, @(\i, r4)
    .endif
    .endr
    .endm
    .macro LITERALS c, k            ! .Lt2: two, then the match, .Lt1: one, .Lt0: none
.Lt2_\c\()_\k:
    mov.b r7, @r4
    add #1, r4
    mov.b @r5+, r7
.Lt1_\c\()_\k:
    mov.b r7, @r4
    add #1, r4
    mov.b @r5+, r7
.Lt0_\c\()_\k:
    .endm
    .macro MATCH k, n, m             ! k in the token, n bytes with a distance of one byte, m of two
    LITERALS 1, \k
    extu.b r7, r2
    not r2, r2
.Lnear_\k:
    mov r4, r1
    .if \k == 7
    bra long
    add r2, r1
    .else
    add r2, r1
    COPY \n
    NEXT \n
    .endif
    LITERALS 0, \k                 ! (the distance before: the byte is the next token's)
    add #-1, r5
    .if \k == 0
    cmp/hs r6, r5
    bt end
    .endif
    bra .Lnear_\k
    nop
    LITERALS 2, \k
    extu.b r7, r2
    not r2, r2
    bra .Lnear_\k
    add r10, r2
    LITERALS 3, \k
    extu.b r7, r2
    not r2, r2
    bra .Lnear_\k
    add r11, r2
    LITERALS 4, \k
    mov.b @r5+, r1
    extu.b r7, r2
    extu.b r1, r1
    shll8 r1
    or r1, r2
    not r2, r2
.Lfar_\k:
    mov r4, r1
    .if \k == 7
    bra long_far
    add r2, r1
    .else
    add r2, r1
    COPY \m
    NEXT \m
    .endif
    .irp c, 5, 6, 7
    LITERALS \c, \k
    mov.b @r5+, r1
    extu.b r7, r2
    extu.b r1, r1
    shll8 r1
    or r1, r2
    not r2, r2
    bra .Lfar_\k
    .if \c == 5
    add r12, r2
    .elseif \c == 6
    add r13, r2
    .else
    add r14, r2
    .endif
    .endr
    .endm

    .balign 32
    .global _unlz
_unlz:
    mov.l r8, @-r15
    mov.l r9, @-r15
    mov.l r10, @-r15
    mov.l r11, @-r15
    mov.l r12, @-r15
    mov.l r13, @-r15
    mov.l r14, @-r15
    mov r4, r8
    add r5, r6
    mov.l .Ltable, r9
    mov #-1, r10
    shll8 r10
    mov r10, r11
    add r10, r11
    mov r10, r12
    shll8 r12
    mov r12, r13
    add r12, r13
    mov r13, r14
    add r12, r14
    NEXT 0
    .balign 4
.Ltable: .long table

end:
    mov r4, r0
    sub r8, r0
    mov.l @r15+, r14
    mov.l @r15+, r13
    mov.l @r15+, r12
    mov.l @r15+, r11
    mov.l @r15+, r10
    mov.l @r15+, r9
    rts
    mov.l @r15+, r8

    .balign 32
    MATCH 0, 2, 3
    MATCH 1, 3, 4
    MATCH 2, 4, 5
    MATCH 3, 5, 6
    MATCH 4, 6, 7
    MATCH 5, 7, 8
    MATCH 6, 8, 9
    MATCH 7, 9, 10

literals_many:                  ! three and more; then the token's match (r3: 4 times the token)
    mov r0, r3
    mov r7, r0
    extu.b r7, r7
    cmp/eq #-1, r0
    bf.s 2f
    add #3, r7
1:  mov.b @r5+, r0
    cmp/eq #-1, r0
    extu.b r0, r0
    bt.s 1b
    add r0, r7
2:  mov #8, r1
    cmp/hs r1, r7
    bf 3f
    mov r7, r1
    shlr2 r1
    shlr r1
2:
    mov.b @r5+, r0
    mov.b r0, @(0, r4)
    mov.b @r5+, r0
    mov.b r0, @(1, r4)
    mov.b @r5+, r0
    mov.b r0, @(2, r4)
    mov.b @r5+, r0
    mov.b r0, @(3, r4)
    mov.b @r5+, r0
    mov.b r0, @(4, r4)
    mov.b @r5+, r0
    mov.b r0, @(5, r4)
    mov.b @r5+, r0
    mov.b r0, @(6, r4)
    mov.b @r5+, r0
    mov.b r0, @(7, r4)
    dt r1
    bf.s 2b
    add #8, r4
3:  mov r7, r0
    and #7, r0
    add r0, r4
    shll2 r0
    neg r0, r0
    add #(5f - 4f), r0
    mov r4, r1
    braf r0
    add #-16, r1
4:
    mov.b @r5+, r0
    mov.b r0, @(9, r1)
    mov.b @r5+, r0
    mov.b r0, @(10, r1)
    mov.b @r5+, r0
    mov.b r0, @(11, r1)
    mov.b @r5+, r0
    mov.b r0, @(12, r1)
    mov.b @r5+, r0
    mov.b r0, @(13, r1)
    mov.b @r5+, r0
    mov.b r0, @(14, r1)
    mov.b @r5+, r0
    mov.b r0, @(15, r1)
5:  mov r3, r0
    and #252, r0
    mov.l @(r0, r9), r1
    jmp @r1
    mov.b @r5+, r7

long:                           ! a match of 9 and more, of 10
    bra 1f
    mov #9, r3
long_far:
    mov #10, r3
1:  mov.b @r5+, r0
    cmp/eq #-1, r0
    extu.b r0, r0
    bt.s 1b
    add r0, r3
    mov r3, r7
    shlr2 r7
    shlr r7
2:
    mov.b @r1+, r0
    mov.b r0, @(0, r4)
    mov.b @r1+, r0
    mov.b r0, @(1, r4)
    mov.b @r1+, r0
    mov.b r0, @(2, r4)
    mov.b @r1+, r0
    mov.b r0, @(3, r4)
    mov.b @r1+, r0
    mov.b r0, @(4, r4)
    mov.b @r1+, r0
    mov.b r0, @(5, r4)
    mov.b @r1+, r0
    mov.b r0, @(6, r4)
    mov.b @r1+, r0
    mov.b r0, @(7, r4)
    dt r7
    bf.s 2b
    add #8, r4
    mov r3, r0
    and #7, r0
    add r0, r4
    shll2 r0
    neg r0, r0
    add #(5f - 4f), r0
    mov r4, r7
    braf r0
    add #-16, r7
4:
    mov.b @r1+, r0
    mov.b r0, @(9, r7)
    mov.b @r1+, r0
    mov.b r0, @(10, r7)
    mov.b @r1+, r0
    mov.b r0, @(11, r7)
    mov.b @r1+, r0
    mov.b r0, @(12, r7)
    mov.b @r1+, r0
    mov.b r0, @(13, r7)
    mov.b @r1+, r0
    mov.b r0, @(14, r7)
    mov.b @r1+, r0
    mov.b r0, @(15, r7)
5:  NEXT 0

    .balign 4
table:
    .macro ROW l, k
    .long .Lt\l\()_0_\k, .Lt\l\()_1_\k, .Lt\l\()_2_\k, .Lt\l\()_3_\k, .Lt\l\()_4_\k, .Lt\l\()_5_\k, .Lt\l\()_6_\k, .Lt\l\()_7_\k
    .endm
    .macro ROWS l
    .irp k, 0, 1, 2, 3, 4, 5, 6, 7
    ROW \l, \k
    .endr
    .endm
    ROWS 0
    ROWS 1
    ROWS 2
    .rept 64
    .long literals_many
    .endr
