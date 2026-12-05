extern "C" void* fn_030c8ec8(void* p) { return (char*)p + 8; }

extern "C" void fn_030c97e8(void* p, unsigned v) { *(unsigned*)((char*)p + 136) = v; }

extern "C" unsigned fn_030c9a34(void* p) { return *(unsigned*)((char*)p + 44); }

extern "C" int fn_030c9a3c(void* object, int value) {
    return *(int*)((char*)object + (value << 2) + 48);
}

extern "C" unsigned char fn_030c9a4c(void* p) { return *((unsigned char*)p + 56); }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_030c9bec(const unsigned* value) { return *value; }

extern "C" unsigned fn_030c9bf4(void* p) { return *(unsigned*)((char*)p + 4); }
