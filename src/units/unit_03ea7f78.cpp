extern "C" unsigned fn_03ea7fa8(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" unsigned fn_03ea7fb0(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_03ea7fb8(void* p, int i) { return *(char**)((char*)p + 0) + i * 48; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03ea8534(const unsigned* value) { return *value; }
