extern "C" void fn_040c6f6c(void* p, float v) { *(float*)((char*)p + 0) = v; }

extern "C" float fn_040c6f74(void* p) { return *(float*)((char*)p + 0); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_040c6f7c(const unsigned* value) { return *value; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_040c6f84(unsigned* destination, unsigned value) { *destination = value; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_040c7108(unsigned* destination, unsigned value) { *destination = value; }

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_040c7110(unsigned* destination, unsigned value) { *destination = value; }

extern "C" int fn_040c71fc(void* object) {
    return (*(int*)((char*)object + 4)) + (*(int*)((char*)object + 8));
}

extern "C" void* fn_040c720c(void* p, int i) { return *(char**)((char*)p + 0) + i * 48; }
