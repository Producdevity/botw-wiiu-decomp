extern "C" void fn_040d7d48(void* p, float v) { *(float*)((char*)p + 0) = v; }

extern "C" float fn_040d7d50(void* p) { return *(float*)((char*)p + 0); }

extern "C" int fn_040d7d58(void* object, int value) { return (*(int*)object) + value; }

extern "C" unsigned char fn_040d7db8(void* p) { return *((unsigned char*)p + 0); }

extern "C" unsigned fn_040d7dc0(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_040d7dc8(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" unsigned fn_040d7dd8(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_040d7f50(void* p, int i) { return *(char**)((char*)p + 0) + i * 48; }

extern "C" unsigned fn_040d7f60(void* p) { return *(unsigned*)((char*)p + 4); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_040d7f68(const unsigned* value) { return *value; }

extern "C" void* fn_040d7f70(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_040d7f80(const unsigned* value) { return *value; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_040d7f88(unsigned* destination, unsigned value) { *destination = value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_040d7f90(const unsigned* value) { return *value; }

extern "C" unsigned fn_040d7f98(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" unsigned short fn_040d80e4(void* p) { return *(unsigned short*)((char*)p + 4); }

extern "C" unsigned fn_040d816c(void* p) { return *(unsigned*)((char*)p + 4); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_040d82c8(const unsigned* value) { return *value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_040d8424(const unsigned* value) { return *value; }

extern "C" void* fn_040d842c(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" void fn_040d8720(void* p) { *(int*)((char*)p + 4) = 0; }

extern "C" unsigned char fn_040d89a8(void* p) { return *((unsigned char*)p + 0); }

extern "C" void fn_03f98204(int);

extern "C" void fn_040d8c2c(int value) { fn_03f98204(value); }
