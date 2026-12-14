struct S { int a; int b; short h; unsigned char c; int arr[8]; };
struct V { float x, y, z, w; } __attribute__((aligned(8)));
extern int g_tab[16][4];
extern int g_val;
extern S g_s;
#ifdef B
extern int ext_call(int);
extern int ext_call2(int);
#else
extern int ext_call(int) throw();
extern int ext_call2(int) throw();
#endif
extern void ext_void(int);
extern int ext_int(int);

/* store order */
void p_store(S *p) {
#ifndef B
    p->a = 1; p->b = 2;
#else
    p->b = 2; p->a = 1;
#endif
}
/* conditional move vs branch */
int p_movn(int a, int b) {
#ifndef B
    int r = a > 0 ? a : b; g_val = 0; return r;
#else
    int r = b; if (a > 0) { r = a; g_val = 0; } return r;
#endif
}
/* width: unsigned char member against int */
int p_width(S *p, int x) {
#ifndef B
    return (unsigned char)(p->a + x);
#else
    return p->a + x;
#endif
}
/* signedness */
int p_signed(int a, int b) {
#ifndef B
    return a < b;
#else
    return (unsigned)a < (unsigned)b;
#endif
}
/* tail call */
#ifndef B
int p_tail(int a) { return ext_int(a + 1); }
#else
void p_tail(int a) { ext_void(a + 1); }
#endif
/* switch: jump table vs compare tree */
int p_switch(int k) {
#ifndef B
    switch (k) { case 0: return ext_int(1); case 1: return ext_int(5); case 2: return ext_int(9);
                 case 3: return ext_int(2); case 4: return ext_int(7); case 5: return ext_int(3); default: return 0; }
#else
    if (k == 0) return ext_int(1); if (k == 1) return ext_int(5); if (k == 2) return ext_int(9);
    return 0;
#endif
}
/* loop form */
int p_loop(int *v, int n) {
    int s = 0;
#ifndef B
    for (int i = 0; i < n; i++) s += v[i];
#else
    int i = 0;
    if (n > 0) do { s += v[i]; i++; } while (i < n);
#endif
    return s;
}
/* member array vs offset arithmetic */
int p_addu(S *p, int i, int j) {
#ifndef B
    return p->arr[i] + g_tab[i][j];
#else
    return *(int *)((char *)p + 12 + i * 4) + *(int *)((char *)g_tab + i * 16 + j * 4);
#endif
}
/* frame: a local array */
int p_frame(int a) {
#ifndef B
    int buf[4]; buf[0] = a; ext_void((int)buf); return buf[1];
#else
    int buf[12]; buf[0] = a; ext_void((int)buf); return buf[1];
#endif
}
/* struct copy vs field copy */
void p_copy(V *d, V *s) {
#ifndef B
    *d = *s;
#else
    d->x = s->x; d->y = s->y; d->z = s->z; d->w = s->w;
#endif
}
/* compare made into a value */
int p_compare(int a, int b) {
#ifndef B
    int ok = ext_int(a) == b;
    if (!ok) return 0;
#else
    if (ext_int(a) != b) return 0;
#endif
    return ext_int(b);
}
/* branch likely: the same code; variant A declares the callees throw() */
int p_likely(int a, int b, int *o) {
    int r = ext_call(a);
    if (r != 0 && o != 0) {
        int k = o[4];
        if (b == 0 && ((k >> 23) & 0x1F) == 2) {
            int *p = (int *)ext_call2(k);
            o[4] = a;
            if (ext_call(*p) == 0) ext_void((int)p);
        }
    }
    return r;
}
/* early return vs nesting */
int p_blocks(S *p) {
#ifndef B
    if (p->a == 0) return 0;
    ext_void(p->b);
    if (p->b == 0) return 1;
    return ext_int(2);
#else
    ext_void(p->b);
    return ext_int(2);
#endif
}
/* address materialisation: one global struct against two globals */
void p_hi16(int a) {
#ifndef B
    g_s.a = a; g_s.b = a;
#else
    g_s.a = a; g_val = a;
#endif
}
/* float negate */
float p_float(float a, float b) {
#ifndef B
    return -(a * b);
#else
    return 0.0f - a * b;
#endif
}
/* inline helper vs call */
static inline int helper(S *p) { return p->a * 3 + p->b; }
int p_inline(S *p) {
#ifndef B
    return helper(p) + 1;
#else
    return ext_int((int)p) + 1;
#endif
}
/* register order: two values across a call */
int p_regs(int a, int b) {
#ifndef B
    int x = a * 3; int y = b * 5; ext_void(0); return x - y;
#else
    int y = b * 5; int x = a * 3; ext_void(0); return y - x;
#endif
}
