extern "C" float fn_03f022d8(void* p) { return *(float*)((char*)p + 24); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03f022e0(const unsigned* value) { return *value; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_03f022e8(unsigned* destination, unsigned value) { *destination = value; }
