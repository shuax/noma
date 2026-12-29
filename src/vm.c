/* Noma bytecode runtime. No parser, source checker or compiler lives here. */
#include "platform.h"

/* The offline linker replaces this complete region, including its sentinels.
   A nonzero last byte keeps the entire region in the file on all targets. */
#ifndef SLOT
#define SLOT 16384
#endif
static volatile unsigned char image[SLOT] = {
    78, 79, 77, 65, 45, 83, 76, 79, 84, 45, 118, 49, 33, [SLOT-1] = 165
};

typedef struct Obj Obj;
typedef struct { Obj *o; int64_t n; } Val;
struct Obj {
    Obj *next, *gray;
    uint32_t len, cap;
    unsigned char list, mark;
    union { unsigned char *s; Val *v; };
};
typedef struct { uint32_t pc, base, locals; } Frame;

enum { STACK = 32768, DEPTH = 512, LIMIT = 64 * 1024 * 1024 };
static Val stack[STACK];
static Frame frames[DEPTH];
static uint32_t sp, depth, pc, size;
static unsigned char *code, *bundle, *script;
static uint32_t bundle_len;
static int ac;
static char **av;
static Obj *heap, *gray;
static size_t used, threshold = 256 * 1024;

static void mark(Obj *o) {
    if (o && !o->mark) {
        o->mark = 1;
        o->gray = gray;
        gray = o;
    }
}

/* Collection only happens between instructions. All roots are on the stack. */
static void collect(void) {
    for (uint32_t i = 0; i < sp; i++) mark(stack[i].o);
    while (gray) {
        Obj *o = gray;
        gray = o->gray;
        if (o->list)
            for (uint32_t i = 0; i < o->len; i++) mark(o->v[i].o);
    }
    Obj **link = &heap;
    used = 0;
    while (*link) {
        Obj *o = *link;
        if (o->mark) {
            o->mark = 0;
            used += sizeof(Obj) + o->cap;
            link = &o->next;
        } else {
            *link = o->next;
            if (o->list) release(o->v); else release(o->s);
            release(o);
        }
    }
    threshold = used + used / 2 + 256 * 1024;
}

static Val num(int64_t n) { return (Val){ NULL, n }; }
static int64_t integer(Val a) {
    if (a.o) die("expected integer");
    return a.n;
}
static Obj *object(Val a) {
    if (!a.o) die("expected string or list");
    return a.o;
}
static Obj *list(Val a) {
    if (!object(a)->list) die("expected list");
    return a.o;
}
static Obj *string(Val a) {
    if (object(a)->list) die("expected string");
    return a.o;
}
static int truth(Val a) { return a.o ? a.o->len != 0 : a.n != 0; }
static Val make(int is_list, const void *s, size_t n) {
    if (n > LIMIT) die("string too long");
    Obj *o = alloc(sizeof *o);
    o->list = is_list;
    o->next = heap;
    heap = o;
    if (!is_list) {
        o->len = (uint32_t)n;
        o->cap = o->len + 1;
        o->s = alloc(o->cap);
        if (s && n) memcpy(o->s, s, n);
    }
    used += sizeof *o + o->cap;
    return (Val){ o, 0 };
}
static Val bytes(const void *p, size_t n) { return make(0, p, n); }
static Val text(Val a) {
    if (a.o) { string(a); return a; }
    char buf[32];
    unsigned start = sizeof buf;
    uint64_t n = a.n < 0 ? 0 - (uint64_t)a.n : (uint64_t)a.n;
    do {
        uint64_t digit;
        n = quotient(n, 10, &digit);
        buf[--start] = (char)('0' + digit);
    } while (n);
    if (a.n < 0) buf[--start] = '-';
    return bytes(buf + start, sizeof buf - start);
}
static uint32_t indexof(Val a, uint32_t n) {
    int64_t i = integer(a);
    if (i < 0 || (uint64_t)i >= n) die("index out of bounds");
    return (uint32_t)i;
}
static void append(Obj *o, Val a) {
    if (o->len == o->cap / sizeof(Val)) {
        if (o->cap >= LIMIT) die("list too long");
        used -= o->cap;
        o->cap = o->cap ? o->cap * 2 : 8 * sizeof(Val);
        used += o->cap;
        Val *fresh = alloc(o->cap);
        if (o->len) memcpy(fresh, o->v, o->len * sizeof(Val));
        release(o->v);
        o->v = fresh;
    }
    o->v[o->len++] = a;
}
static void push(Val a) {
    if (sp == STACK) die("value stack overflow");
    stack[sp++] = a;
}
static Val pop(void) {
    if (sp <= frames[depth].base + frames[depth].locals) die("value stack underflow");
    return stack[--sp];
}
static uint32_t unpack(const unsigned char *s) {
    return (uint32_t)s[0] | (uint32_t)s[1] << 8 | (uint32_t)s[2] << 16 | (uint32_t)s[3] << 24;
}
static uint32_t fetch(void) {
    if (pc >= size) die("invalid bytecode offset");
    return code[pc++];
}
static uint32_t word(void) {
    if (pc > size || size - pc < 4) die("truncated instruction");
    pc += 4;
    return unpack(code + pc - 4);
}

static const char *path(Val a) {
    Obj *o = string(a);
    if (length((const char *)o->s) != o->len) die("invalid path");
    return (const char *)o->s;
}

static Val readfile(const char *name) {
    File f = open_file(name, 0, 0);
    int64_t n = file_size(f);
    if (n < 0 || n > LIMIT) die("invalid file size");
    Val s = bytes(NULL, (size_t)n);
    transfer_all(f, s.o->s, s.o->len, 0);
    close_file(f);
    return s;
}
static void writefile(const char *name, Obj *o) {
    int executable = o->len >= 4 && !different(o->s, "\177ELF", 4);
    File f = open_file(name, 1, executable);
    transfer_all(f, o->s, o->len, 1);
    close_file(f);
}

static int utf8(Obj *o) {
    for (uint32_t i = 0; i < o->len;) {
        unsigned b = o->s[i++];
        if (b < 128) continue;
        if (b < 194 || b > 244) return 0;
        int n = b < 224 ? 1 : b < 240 ? 2 : 3;
        unsigned cp = b & (127 >> (n + 1));
        for (int j = 0; j < n; j++) {
            if (i >= o->len || (o->s[i] & 192) != 128) return 0;
            cp = cp * 64 + (o->s[i++] & 63);
        }
        if ((n == 2 && cp < 2048) || (n == 3 && cp < 65536) ||
            (cp >= 55296 && cp <= 57343) || cp > 1114111) return 0;
    }
    return 1;
}

static Val builtin(unsigned id) {
    static const uint8_t counts[] = {1,1,0,2,3,1,2,1,3,1,1,1,2,1,0,1,1,2,3,0,1,1,2,1};
    if (id >= sizeof counts) die("unknown builtin");
    Val a = num(0), b = num(0), c = num(0);
    if (counts[id] >= 3) c = pop();
    if (counts[id] >= 2) b = pop();
    if (counts[id] >= 1) a = pop();
    Obj *o, *p;
    uint32_t i, j;
    switch (id) {
    case 0: /* print */
    case 15: /* error */
    case 23: { /* output */
        int fd = id == 15 ? 2 : 1;
        o = text(a).o;
        output(fd, o->s, o->len);
        if (id != 23) output(fd, "\n", 1);
        if (id == 15) quit(1);
        break;
    }
    case 1: return num(object(a)->len);
    case 2: return make(1, NULL, 0);
    case 3: append(list(a), b); break;
    case 4: o = list(a); o->v[indexof(b, o->len)] = c; break;
    case 5: { /* join */
        o = list(a);
        size_t n = 0;
        for (i = 0; i < o->len; i++) {
            n += string(o->v[i])->len;
            if (n > LIMIT) die("result too long");
        }
        Val result = bytes(NULL, n);
        for (i = j = 0; i < o->len; i++) {
            p = o->v[i].o;
            memcpy(result.o->s + j, p->s, p->len);
            j += p->len;
        }
        return result;
    }
    case 6: o = string(a); return num(o->s[indexof(b, o->len)]);
    case 7: i = indexof(a, 256); return bytes(&(unsigned char){(unsigned char)i}, 1);
    case 8: /* part, half-open interval */
        o = string(a);
        i = indexof(b, o->len + 1);
        j = indexof(c, o->len + 1);
        if (i > j) die("invalid slice");
        return bytes(o->s + i, j - i);
    case 9: return text(a);
    case 10: { /* int */
        if (!a.o) return a;
        o = string(a);
        int64_t n = 0;
        if (!o->len) die("expected decimal digits");
        for (i = 0; i < o->len; i++) {
            int d = o->s[i] - '0';
            if (d < 0 || d > 9 || n > INT64_MAX / 10 || (n == INT64_MAX / 10 && d > 7)) die("invalid decimal integer");
            n = n * 10 + d;
        }
        return num(n);
    }
    case 11: return readfile(path(a));
    case 12: writefile(path(a), string(b)); break;
    case 13: i = indexof(a, ac); return bytes(av[i], length(av[i]));
    case 14: return num(ac);
    case 16: { /* pack */
        uint32_t n = (uint32_t)integer(a);
        unsigned char v[4] = {n, n >> 8, n >> 16, n >> 24};
        return bytes(v, 4);
    }
    case 17:
        o = string(a);
        i = indexof(b, o->len);
        if (o->len - i < 4) die("short word");
        return num(unpack(o->s + i));
    case 18: /* find */
        o = string(a); p = string(b);
        i = indexof(c, o->len + 1);
        for (; i + p->len <= o->len; i++)
            if (!different(o->s + i, p->s, p->len)) return num(i);
        return num(-1);
    case 19: return bytes(bundle, bundle_len);
    case 20: return num(utf8(string(a)));
    case 21: { /* start a bytecode program with the remaining arguments */
        o = string(a);
        release(script);
        script = alloc(o->len);
        memcpy(script, o->s, o->len);
        code = script; size = o->len;
        if (ac < 3) die("missing script argument");
        ac -= 2; av += 2;
        sp = pc = depth = 0;
        frames[0] = (Frame){0};
        /* Keep the runtime templates available when running the compiler source. */
        collect();
        break;
    }
    case 22: { /* repeat */
        o = string(a);
        uint32_t times = indexof(b, LIMIT + 1);
        if (!o->len) return bytes(NULL, 0);
        if ((uint64_t)times * o->len > LIMIT) die("result too long");
        Val r = bytes(NULL, o->len * times);
        if (o->len == 1) memset(r.o->s, o->s[0], times);
        else for (i = 0; i < times; i++) memcpy(r.o->s + i * o->len, o->s, o->len);
        return r;
    }
    }
    return num(0);
}

static Val binary(unsigned op, Val a, Val b) {
    if (op == 10 || op == 11) {
        int eq = a.o == b.o && a.n == b.n;
        if (a.o && b.o && !a.o->list && !b.o->list)
            eq = a.o->len == b.o->len && !different(a.o->s, b.o->s, a.o->len);
        return num(op == 10 ? eq : !eq);
    }
    if (op == 5 && a.o) {
        Obj *l = string(a), *r = string(b);
        Val v = bytes(NULL, l->len + r->len);
        memcpy(v.o->s, l->s, l->len);
        memcpy(v.o->s + l->len, r->s, r->len);
        return v;
    }
    int64_t x = integer(a), y = integer(b);
    switch (op) {
    case 5: return num((uint64_t)x + (uint64_t)y);
    case 6: return num((uint64_t)x - (uint64_t)y);
    case 7: return num((uint64_t)x * (uint64_t)y);
    case 8: case 9: {
        if (!y) die("division by zero");
        if (x == INT64_MIN && y == -1) die("division overflow");
        uint64_t left = x < 0 ? 0 - (uint64_t)x : (uint64_t)x;
        uint64_t right = y < 0 ? 0 - (uint64_t)y : (uint64_t)y;
        uint64_t rem;
        uint64_t q = quotient(left, right, &rem);
        if (op == 9) return num(x < 0 ? 0 - rem : rem);
        return num((x < 0) != (y < 0) ? 0 - q : q);
    }
    case 12: return num(x < y);
    case 13: return num(x <= y);
    case 14: return num(x > y);
    case 15: return num(x >= y);
    default: die("invalid operator");
    }
    return num(0);
}

static void execute(void) {
    for (;;) {
        if (used > threshold) collect();
        unsigned op = fetch(), i, n;
        Frame *f = &frames[depth];
        Val a, b;
        switch (op) {
        case 0: return;
        case 1: push(num(word())); break;
        case 2:
            n = word();
            if (n > size - pc) die("truncated string");
            push(bytes(code + pc, n)); pc += n;
            break;
        case 3: case 4:
            i = fetch();
            if (i >= f->locals) die("invalid local");
            if (op == 3) push(stack[f->base + i]);
            else stack[f->base + i] = pop();
            break;
        case 5: case 6: case 7: case 8: case 9: case 10:
        case 11: case 12: case 13: case 14: case 15:
            b = pop(); a = pop(); push(binary(op, a, b)); break;
        case 16: push(num(0 - (uint64_t)integer(pop()))); break;
        case 17: push(num(!truth(pop()))); break;
        case 18: pc = word(); break;
        case 19: i = word(); if (!truth(pop())) pc = i; break;
        case 20: /* call */
            i = word(); n = fetch();
            if (sp < f->base + f->locals + n) die("missing arguments");
            if (++depth >= DEPTH) die("call depth exceeded");
            frames[depth] = (Frame){pc, sp - n, n};
            pc = i;
            break;
        case 21: /* return */
            if (!depth) die("unexpected return");
            a = pop(); sp = f->base; pc = f->pc; depth--; push(a);
            break;
        case 22:
            i = fetch(); a = builtin(i);
            if (i != 21) push(a);
            break;
        case 23: pop(); break;
        case 24: /* enter */
            n = fetch();
            if (n < f->locals || sp != f->base + f->locals) die("invalid frame");
            while (f->locals < n) { push(num(0)); f->locals++; }
            break;
        case 25:
            b = pop(); a = pop(); i = indexof(b, object(a)->len);
            push(a.o->list ? a.o->v[i] : bytes(a.o->s + i, 1));
            break;
        case 26: /* keep the left operand for short-circuit expressions */
            a = pop(); push(a); push(a); break;
        default: die("invalid opcode");
        }
    }
}

static void vm_main(int argc, char **argv) {
    ac = argc; av = argv;
    unsigned char *data = alloc(SLOT);
    for (unsigned i = 0; i < SLOT; i++) data[i] = image[i];
    if (different(data, "NBC1", 4)) die("unlinked runtime");
    size = unpack(data + 4);
    bundle_len = unpack(data + 8);
    if (size > SLOT - 12 || bundle_len > SLOT - 12 - size) die("invalid image");
    code = data + 12;
    bundle = code + size;
    execute();
}
