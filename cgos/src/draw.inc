/* V210PRACT: numbers drawn into a text (x_usual.c has the marks: [2..9] {@1*@2} @1), for x_usual.c and practise.c. Also
     [24.3,100.1]   one of these, as it is written (a number, a formula); [&2,1]  the one in the same place of the list as the last pick
   next(d, n): a number from 0 to n - 1 */
/* a number at *s (strtod takes 2. from 2..9) */
static double number(char const **s)
{
    char t[16];
    int n = 0;
    while(n < 15 && (isdigit((unsigned char)**s) || (**s == '-' && !n) || (**s == '.' && (*s)[1] != '.'))) t[n++] = *(*s)++;
    t[n] = 0;
    return strtod(t, NULL);
}
/* [lo..hi:step] at s: the character after it, or NULL */
static char const *range_at(char const *s, double *lo, double *hi, double *step)
{
    if(*s++ != '[') return NULL;
    *lo = number(&s);
    s += 2;
    *hi = number(&s);
    *step = 1;
    if(*s == ':') { s++; *step = number(&s); }
    return s + 1;
}

typedef struct { uint32_t seed; double v[12]; int n, pick; } draw_t;
static uint32_t next(draw_t *d, uint32_t below) { d->seed = d->seed * 1664525u + 1013904223u; return (uint32_t)((uint64_t)(d->seed >> 8) * below >> 24); }
/* One field, or what is drawn first: from s to its end, into t. false: drawn again (0x, +0) */
static bool fill_text(draw_t *d, char const *s, char const *end, char *t, int size)
{
    int n = 0;
    while(s < end && n < size - 24) {
        double lo, hi, step, v;
        char const *e, *in = *s == '[' ? s + 1 + strcspn(s + 1, ",]") : NULL;
        if(in && *in == ',') {
            int many = 1;
            for(; *in != ']'; in++) many += *in == ',';
            if(s[1] != '&') d->pick = (int)next(d, (uint32_t)many);
            s += s[1] == '&' ? 2 : 1;
            for(int k = d->pick; k && *s != ']'; s++) k -= *s == ',';
            if(d->n < 12) d->v[d->n++] = strtod(s, NULL);
            while(*s != ',' && *s != ']' && n < size - 2) t[n++] = *s++;
            s = in + 1;
            continue;
        }
        e = range_at(s, &lo, &hi, &step);
        if(e) {
            v = lo + step * next(d, (uint32_t)((hi - lo) / step + 1.5));
            if(d->n < 12) d->v[d->n++] = v;
        }
        else if(*s == '@' && s[1] >= '1' && s[1] <= '9') {      /* (alpha's code ends in @) */ v = d->v[s[1] - '1']; e = s + 2; }
        else if(*s == '{') {
            char w[160];
            int k = 0;
            for(e = s + 1; *e != '}' && k < 130; e++) {
                if(*e == '@') k += snprintf(w + k, 24, "(%.10g)", d->v[*++e - '1']);
                else w[k++] = *e;
            }
            w[k] = 0;
            e++;
            if(!ev_value(w, &v)) return false;
        }
        else { t[n++] = *s++; continue; }
        bool const sign = n && (t[n - 1] == '+' || t[n - 1] == '-'), letter = isalpha((unsigned char)*e) && *e != 'E';       /* (3E8 is a number) */
        if(fabs(v) < 1e-9) { if(sign || letter) return false; v = 0; }
        if(sign && v < 0) { t[n - 1] = t[n - 1] == '+' ? '-' : '+'; v = -v; }
        if(fabs(v - 1) > 1e-9 || !letter) n += snprintf(t + n, 24, "%.10g", v);
        s = e;
    }
    t[n] = 0;
    return true;
}
