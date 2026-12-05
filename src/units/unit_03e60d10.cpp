extern "C" void* fn_03e630cc(void* p, int i) { return *(char**)((char*)p + 0) + i * 2; }

extern "C" void* fn_03e630dc(void* p, int i) { return *(char**)((char*)p + 0) + i * 2; }

extern "C" unsigned fn_03e630ec(void* p) { return *(unsigned*)((char*)p + 4); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03e630f4(const unsigned* value) { return *value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03e630fc(const unsigned* value) { return *value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03e63104(const unsigned* value) { return *value; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_03e6310c(unsigned* destination, unsigned value) { *destination = value; }
