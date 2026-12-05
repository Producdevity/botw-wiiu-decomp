extern "C" unsigned fn_0428b804(void* p) { return *(unsigned*)((char*)p + 4); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0428b80c(const unsigned* value) { return *value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0428b814(const unsigned* value) { return *value; }

extern "C" void* fn_0428b81c(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }
