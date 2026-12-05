extern "C" int fn_04083040(int value) { return value - 20; }

extern "C" unsigned fn_04089c58(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_04089d20(void* p, float v) { *(float*)((char*)p + 0) = v; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_04089d28(const unsigned* value) { return *value; }
