extern "C" void* fn_042e2fa0(void* p) { return (char*)p + 48; }

extern "C" void fn_042e2fa8() {}

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_042e2fac(unsigned* destination, unsigned value) { *destination = value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_042e2fb4(const unsigned* value) { return *value; }
