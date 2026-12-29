/* CG100+ (V210NUMPY): numpy.random's rand and randint. Other numbers at every run, as numpy's without a seed */
#include "np.h"

static uint64_t state;
void np_rand_reset(void) { state = 0; }
static uint32_t next(void)              /* (xorshift64*: its upper half is the good one) */
{
    while(!state) state = (uint64_t)mpy129_seed() * 0x9e3779b97f4a7c15ull ^ 0x2545f491ull;
    state ^= state >> 12;
    state ^= state << 25;
    state ^= state >> 27;
    return (uint32_t)(state * 0x2545f4914f6cdd1dull >> 32);
}
static double unit(void) { uint32_t a = next() >> 5, b = next() >> 6; return (a * 67108864.0 + b) / 9007199254740992.0; }
/* 0 to max, each as likely */
static uint32_t upto(uint32_t max)
{
    uint32_t mask = max, v;
    if(!max) return 0;
    for(int s = 1; s < 32; s *= 2) mask |= mask >> s;
    while((v = next() & mask) > max) { }
    return v;
}
static mp_obj_t rand_(size_t n, mp_obj_t const *v)
{
    int sh[ND], nd = n ? np_shape_arg(mp_obj_new_tuple(n, v), sh) : 0;
    arr_t *r = np_new(T_F64, nd, sh);
    for(int i = 0; i < r->n; i++) { ((double *)r->p)[i] = unit(); if(!(i & 63)) np_tick(1024); }
    return np_ret(r);
}
MP_DEFINE_CONST_FUN_OBJ_VAR(np_rand_obj, 0, rand_);
NPF(r_randint, NPQ(randint), 1, NPQ(low), NPQ(high), NPQ(size), NPQ(dtype))
{
    i64 lo = 0, hi;
    if(GIVEN(a[1])) { lo = np_i64(a[0]); hi = np_i64(a[1]); }
    else hi = np_i64(a[0]);
    if(hi <= lo) VALUE(GIVEN(a[1]) ? "low >= high" : "high <= 0");
    if(hi - lo > 0x100000000LL) VALUE("randint: the range is longer than 2**32");
    int sh[ND], nd = GIVEN(a[2]) ? np_shape_arg(a[2], sh) : 0;
    arr_t *r = np_new(T_I64, nd, sh);
    for(int i = 0; i < r->n; i++) { ((i64 *)r->p)[i] = lo + upto((uint32_t)(hi - lo - 1)); if(!(i & 63)) np_tick(1024); }
    return np_ret(GIVEN(a[3]) ? np_copy_as(r, np_dt_of(a[3])) : r);
}
