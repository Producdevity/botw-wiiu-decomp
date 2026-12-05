extern "C" void fn_02c0e5a4(void* p) { *(int*)((char*)p + 56) = 2; }

extern "C" void fn_02c0e6e4(void* p) { *((unsigned char*)p + 5) = 0; }

extern "C" bool fn_02c0f15c(int object, int value) {
    int flags = *(int*)object;
    return (flags & value) != 0;
}

extern "C" bool fn_02c0f17c(void* object, int value) {
    int flags = *(int*)object;
    return (flags & value) == 0;
}

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" void fn_02c0f260(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned int>(object->value | bits);
}

struct Opaque_02c0f2d0 {
    unsigned int value;
};

extern "C" void fn_02c0f2d0(Opaque_02c0f2d0* object, unsigned int bits) {
    object->value = static_cast<unsigned int>(object->value & ~bits);
}

struct Opaque_02c0f2d0;

extern "C" void fn_02c0f2d0(Opaque_02c0f2d0* object, unsigned int bits);

extern "C" void fn_02c0f2e0(char* object) {
    fn_02c0f2d0((Opaque_02c0f2d0*)(object + 1896), 0x2000);
}

extern "C" void fn_02c0f444(char* object) {
    fn_02c0f2d0((Opaque_02c0f2d0*)(object + 1896), 0x8000);
}

extern "C" void fn_03172c48(void*, void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void* data_1046ce48;

extern "C" void fn_02c0f850(int base, void* unused) {
    fn_0378da14((void*)(base + 0x1F4));
    if (data_1046ce48 != 0) {
        fn_03172c48(data_1046ce48, (void*)(base + 0x1F4));
    }
}

struct Opaque_02c0fb90 {
    unsigned int value;
};

extern "C" void fn_02c0fb90(Opaque_02c0fb90* object, unsigned int bits) {
    object->value = static_cast<unsigned int>(object->value | bits);
}

extern "C" bool fn_02c0fba0(void* object, int value) {
    int flags = *(int*)object;
    return (flags & value) == 0;
}

extern "C" bool fn_02c0fbb4(void* object, int value) {
    int flags = *(int*)object;
    return (flags & value) != 0;
}

extern "C" void fn_02c10540(void* object) {
    *(unsigned char*)((char*)object + 368) = 0;
    *(unsigned char*)((char*)object + 384) = 0;
}

struct Opaque_02c0fb90;

extern "C" void fn_02c0fb90(Opaque_02c0fb90* object, unsigned int bits);

extern "C" void fn_02c10608(char* object) { fn_02c0fb90((Opaque_02c0fb90*)(object + 1888), 0x20); }

extern "C" const float data_101c014c;

extern "C" void fn_02c10648(void* object) { *(float*)((char*)object + 400) = data_101c014c; }

extern "C" int fn_02c10774(int value) {
    unsigned bits = value;
    return (bits | (bits - 1)) >> 31;
}

extern "C" bool fn_02c107fc(void* p) { return !(*(float*)((char*)p + 1860) == data_101c014c); }

extern "C" float fn_02c10870(void* p) { return *(float*)((char*)p + 1860); }

extern "C" void fn_02c10878(void* object) { *(float*)((char*)object + 1860) = data_101c014c; }

extern "C" void fn_02c108c8(void* object) { *(float*)((char*)object + 1864) = data_101c014c; }

extern "C" bool fn_02c10bc4(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 1904) & bits) != 0;
}

extern "C" bool fn_02c10bdc(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 1904) & bits) == 0;
}

extern "C" void fn_02c10c28(void* p) { *((unsigned char*)p + 1904) = 0; }

extern "C" void fn_02c10c80(void* p) { *(int*)((char*)p + 0) = 0; }

extern "C" void fn_02c10c8c(void* p, const void* q) {
    *(unsigned*)((char*)p + 0) = *(const unsigned*)((const char*)q + 0);
}

extern "C" void fn_02c10c98(void* p, const void* q) {
    *(unsigned*)((char*)p + 0) = *(const unsigned*)((const char*)q + 0);
}

extern "C" bool fn_02c10ca4(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

extern "C" void fn_02c10ccc(void* p) { *((unsigned char*)p + 0) = 0; }

extern "C" bool fn_02c10cd8(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

extern "C" void fn_02c10d00(void* p) { *((unsigned char*)p + 0) = 0; }
