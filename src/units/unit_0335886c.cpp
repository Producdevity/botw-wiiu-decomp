extern "C" void fn_03351788(void* object, int value) {
    *(unsigned char*)(*(char**)((char*)object + 8) + 8) = value;
}

extern "C" unsigned char fn_033518d8(void* p) { return *((unsigned char*)p + 324); }

extern "C" void fn_03458474(void*);

extern "C" void fn_033518e0(void* object) { fn_03458474(*(void**)((char*)object + 4)); }

extern "C" void* fn_03357bc8(void* p) { return (char*)p + 84; }

extern "C" void* fn_03357bd0(void* p) { return (char*)p + 96; }

extern "C" void fn_03357bd8(void* p) { *((unsigned char*)p + 324) = 1; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_033588dc(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}
