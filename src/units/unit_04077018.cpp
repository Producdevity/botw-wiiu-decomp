extern "C" int fn_0406f8c8(void* object) {
    return (*(unsigned short*)((char*)object + 172)) + (*(int*)((char*)object + 180));
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_04072f30(const unsigned* value) { return *value; }
