! V210PERF: memcpy, memset and memcmp. The C library's own go byte by byte up to 64 bytes (memcmp always), five instructions for each: a formula's
! record copied for every point of a graph, a key compared for every column. The same here from 12 bytes on in words, and no slower for long ones.
! memcmp says less than, equal or more than 0, as the standard has it, not by how much. tests/v210perftest.py runs them against Python's.
    .text

! void *memcpy(void *to, void const *from, size_t n)
    .global _memcpy
    .type _memcpy, @function
    .align 4
_memcpy:
    mov #12, r1
    cmp/hs r1, r6
    bf/s .Lcpy_bytes
    mov r4, r3
    mov r4, r0
.Lcpy_align:
    tst #3, r0
    bt .Lcpy_even
    mov.b @r5+, r1
    mov.b r1, @r0
    add #1, r0
    bra .Lcpy_align
    add #-1, r6
.Lcpy_even:
    mov r0, r4
    mov r5, r0
    tst #3, r0
    bf/s .Lcpy_odd
    mov #32, r2
    cmp/hs r2, r6
    bf/s .Lcpy_words
    mov #4, r1
.Lcpy_32:
    mov.l @r5+, r0
    mov.l @r5+, r1
    mov.l @r5+, r7
    mov.l r0, @r4
    mov.l r1, @(4, r4)
    mov.l r7, @(8, r4)
    mov.l @r5+, r0
    mov.l @r5+, r1
    mov.l @r5+, r7
    mov.l r0, @(12, r4)
    mov.l r1, @(16, r4)
    mov.l r7, @(20, r4)
    mov.l @r5+, r0
    mov.l @r5+, r1
    add #-32, r6
    mov.l r0, @(24, r4)
    mov.l r1, @(28, r4)
    cmp/hs r2, r6
    bt/s .Lcpy_32
    add #32, r4
    mov #4, r1
.Lcpy_words:
    cmp/hs r1, r6
    bf .Lcpy_bytes
1:  mov.l @r5+, r0
    add #-4, r6
    mov.l r0, @r4
    cmp/hs r1, r6
    bt/s 1b
    add #4, r4
.Lcpy_bytes:
    tst r6, r6
    bt .Lcpy_end
1:  mov.b @r5+, r0
    dt r6
    mov.b r0, @r4
    bf/s 1b
    add #1, r4
.Lcpy_end:
    rts
    mov r3, r0
.Lcpy_odd:
    mov #4, r1
1:  movua.l @r5+, r0
    add #-4, r6
    mov.l r0, @r4
    cmp/hs r1, r6
    bt/s 1b
    add #4, r4
    bra .Lcpy_bytes
    nop
    .size _memcpy, . - _memcpy

! void *memset(void *to, int c, size_t n): from the end back
    .global _memset
    .type _memset, @function
    .align 4
_memset:
    mov r4, r3
    add r6, r4
    mov #12, r1
    cmp/hs r1, r6
    bf/s .Lset_bytes
    extu.b r5, r0
    mov r0, r5
    shll8 r5
    or r5, r0
    mov r0, r5
    shll16 r5
    or r5, r0
    mov #3, r2
1:  tst r2, r4
    bt .Lset_even
    mov.b r0, @-r4
    bra 1b
    add #-1, r6
.Lset_even:
    mov #32, r2
    cmp/hs r2, r6
    bf/s .Lset_words
    mov #4, r1
1:  add #-32, r4
    mov.l r0, @(28, r4)
    mov.l r0, @(24, r4)
    add #-32, r6
    mov.l r0, @(20, r4)
    mov.l r0, @(16, r4)
    mov.l r0, @(12, r4)
    mov.l r0, @(8, r4)
    cmp/hs r2, r6
    mov.l r0, @(4, r4)
    bt/s 1b
    mov.l r0, @r4
.Lset_words:
    cmp/hs r1, r6
    bf .Lset_bytes
1:  add #-4, r6
    cmp/hs r1, r6
    bt/s 1b
    mov.l r0, @-r4
.Lset_bytes:
    tst r6, r6
    bt .Lset_end
1:  dt r6
    bf/s 1b
    mov.b r0, @-r4
.Lset_end:
    rts
    mov r3, r0
    .size _memset, . - _memset

! int memcmp(void const *a, void const *b, size_t n)
    .global _memcmp
    .type _memcmp, @function
    .align 4
_memcmp:
    mov #4, r2
    cmp/hs r2, r6
    bf .Lcmp_bytes
    mov r4, r0
    or r5, r0
    tst #3, r0
    bf .Lcmp_odd
1:  mov.l @r4+, r1
    mov.l @r5+, r0
    cmp/eq r0, r1
    bf/s .Lcmp_differ
    add #-4, r6
    cmp/hs r2, r6
    bt 1b
.Lcmp_bytes:
    tst r6, r6
    bt .Lcmp_same
1:  mov.b @r4+, r1
    mov.b @r5+, r0
    cmp/eq r0, r1
    bf/s .Lcmp_byte
    dt r6
    bf 1b
.Lcmp_same:
    rts
    mov #0, r0
.Lcmp_byte:
    extu.b r1, r1
    extu.b r0, r0
.Lcmp_differ:                           ! (big-endian: the first byte that differs decides)
    cmp/hi r0, r1
    movt r0
    add r0, r0
    rts
    add #-1, r0
.Lcmp_odd:
    movua.l @r4+, r0
    mov r0, r1
    movua.l @r5+, r0
    cmp/eq r0, r1
    bf/s .Lcmp_differ
    add #-4, r6
    cmp/hs r2, r6
    bt .Lcmp_odd
    bra .Lcmp_bytes
    nop
    .size _memcmp, . - _memcmp
