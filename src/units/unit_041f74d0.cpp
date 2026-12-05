extern "C" unsigned char data_10415200[];

extern "C" void* fn_041d2458() { return data_10415200; }

extern "C" unsigned fn_041d48d8(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_041d48e0(void* object, int value) {
    *(int*)((char*)object + 4) = (*(int*)((char*)object + 4)) - value;
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_041d48f0(const unsigned* value) { return *value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_041e432c(const unsigned* value) { return *value; }

extern "C" void* fn_041e4590(void* p, int i) { return *(char**)((char*)p + 0) + i * 24; }

extern "C" int fn_03e5bdf0(void*, unsigned int, int);

extern "C" int fn_041e45a0(void* table, unsigned int key, int fallback) {
    return fn_03e5bdf0(table, key, fallback);
}

extern "C" int fn_041e46b0(void* object, int value) {
    return *(int*)(*(char**)object + (value << 3));
}

extern "C" int fn_041e46c0(void* object, int value) {
    return *(int*)(*(char**)object + (value << 3) + 4);
}

extern "C" unsigned fn_041e4814(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" unsigned fn_041e481c(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_041e4824(void* p, int i) { return *(char**)((char*)p + 0) + i * 8; }

extern "C" void* fn_041e4834(void* p, int i) { return *(char**)((char*)p + 0) + i * 8; }

extern "C" void* fn_041e4844(void* p, int i) { return *(char**)((char*)p + 0) + i * 52; }

extern "C" unsigned fn_041e4854(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" unsigned fn_041e485c(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_041e4a54(void* p, void* q) {
    unsigned t = *(unsigned*)((char*)p + 0);
    *(unsigned*)((char*)p + 0) = *(unsigned*)((char*)q + 0);
    *(unsigned*)((char*)q + 0) = t;
    unsigned u = *(unsigned*)((char*)p + 4);
    *(unsigned*)((char*)p + 4) = *(unsigned*)((char*)q + 4);
    *(unsigned*)((char*)q + 4) = u;
    unsigned w = *(unsigned*)((char*)p + 8);
    *(unsigned*)((char*)p + 8) = *(unsigned*)((char*)q + 8);
    *(unsigned*)((char*)q + 8) = w;
}

extern "C" void fn_041e4a88(void* p, void* q) {
    unsigned t = *(unsigned*)((char*)p + 0);
    *(unsigned*)((char*)p + 0) = *(unsigned*)((char*)q + 0);
    *(unsigned*)((char*)q + 0) = t;
    unsigned u = *(unsigned*)((char*)p + 4);
    *(unsigned*)((char*)p + 4) = *(unsigned*)((char*)q + 4);
    *(unsigned*)((char*)q + 4) = u;
    unsigned w = *(unsigned*)((char*)p + 8);
    *(unsigned*)((char*)p + 8) = *(unsigned*)((char*)q + 8);
    *(unsigned*)((char*)q + 8) = w;
}

extern "C" void fn_041e4abc(void* p, void* q) {
    unsigned t = *(unsigned*)((char*)p + 0);
    *(unsigned*)((char*)p + 0) = *(unsigned*)((char*)q + 0);
    *(unsigned*)((char*)q + 0) = t;
    unsigned u = *(unsigned*)((char*)p + 4);
    *(unsigned*)((char*)p + 4) = *(unsigned*)((char*)q + 4);
    *(unsigned*)((char*)q + 4) = u;
    unsigned w = *(unsigned*)((char*)p + 8);
    *(unsigned*)((char*)p + 8) = *(unsigned*)((char*)q + 8);
    *(unsigned*)((char*)q + 8) = w;
}

typedef unsigned (*Fn)(void*);

extern "C" unsigned fn_041e56f8(void* p) {
    void* q = *(void**)((char*)p + 0);
    void* const* vt = *(void* const**)q;
    return ((Fn)vt[17])(q);
}

extern "C" unsigned fn_041e655c(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" unsigned fn_041e6564(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_041e656c(void* p, int i) { return *(char**)((char*)p + 0) + i * 16; }

extern "C" int fn_041e8c70(void* object, int value) { return (*(int*)object) + value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_041edfc0(const unsigned* value) { return *value; }
