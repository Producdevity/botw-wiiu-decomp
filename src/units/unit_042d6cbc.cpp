extern "C" void* fn_042d6df0(void* p, int i) { return *(char**)((char*)p + 0) + i * 16; }

extern "C" unsigned fn_042d6ec8(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" unsigned fn_042d6ed0(void* p) { return *(unsigned*)((char*)p + 4); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_042d6ed8(const unsigned* value) { return *value; }

extern "C" void* fn_042d6ee0(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" void* fn_042d73d0(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_042d73e0(const unsigned* value) { return *value; }

extern "C" void* fn_042d76d8(void* p, int i) { return *(char**)((char*)p + 0) + i * 2; }

extern "C" void* fn_042d76e8(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" unsigned fn_042d7c04(void* p) { return *(unsigned*)((char*)p + 4); }
