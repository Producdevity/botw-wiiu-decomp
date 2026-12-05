#include "botw/ranged_handle.h"

extern "C" void fn_0308e6d0(void*);

struct Opaque_02e295bc_120 {
    unsigned char unknown_0[256];
    RangedHandle handle_100;

    void release() { handle_100.release(); }
};

struct Opaque_02e295bc {
    unsigned char unknown_0[136];
    unsigned char handle_88[4];
    unsigned char unknown_8c[8];
    unsigned char handle_94[4];
    unsigned char unknown_98[8];
    unsigned char handle_a0[4];
    unsigned char unknown_a4[124];
    Opaque_02e295bc_120 member_120;
};

extern "C" void fn_02e295bc(Opaque_02e295bc* self, unsigned flags) {
    if (self) {
        if (&self->member_120) {
            self->member_120.release();
        }
        fn_0378da14(self->handle_a0);
        fn_0378da14(self->handle_94);
        fn_0378da14(self->handle_88);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_02e2a000(void* p) { *((unsigned char*)p + 709) = 1; }

extern "C" void fn_02e2a00c(void* object) {
    *(unsigned char*)((char*)object + 709) = 0;
    *(unsigned char*)((char*)object + 64) = 0;
}

extern "C" unsigned char fn_02e2a0cc(void* p) { return *((unsigned char*)p + 707); }

namespace {
struct Source {
    char padding_0[0xF8];
    float x;
    float y;
};

struct Destination {
    float x;
    float y;
};
} // namespace

extern "C" void fn_02e2a208(void* object, void* out) {
    if (out != 0) {
        Source* source = (Source*)object;
        Destination* destination = (Destination*)out;
        destination->x = source->x;
        destination->y = source->y;
    }
}

extern "C" void fn_02e2a224(float* output, const float* input) {
    output[62] = input[0];
    output[63] = input[1];
}

extern "C" float fn_02e2a238(void* p) { return *(float*)((char*)p + 260); }

extern "C" void fn_02e2a240(void* p, float v) { *(float*)((char*)p + 260) = v; }

extern "C" void fn_02e2a248(void* p, unsigned char v) { *((unsigned char*)p + 700) = v; }

extern "C" float fn_02e2a250(void* p) { return *(float*)((char*)p + 264); }

extern "C" void fn_02e2a258(void* p, float v) { *(float*)((char*)p + 264) = v; }

extern "C" bool fn_02e2a260(void* p, void* q) {
    return *(unsigned*)((char*)q + 80) == *(unsigned*)((char*)p + 276);
}

extern "C" void fn_02e2a278(unsigned int* output, const unsigned int* input) {
    output[0] = input[53];
    output[1] = input[54];
    output[2] = input[55];
}

extern "C" void fn_02e2a294(float* output, const float* input) {
    output[53] = input[0];
    output[54] = input[1];
    output[55] = input[2];
}

extern "C" unsigned char* fn_02e2a2b0(unsigned char* object) { return object + 16; }

extern "C" void fn_02e2a2b8(float* output, const float* input) {
    output[4] = input[0];
    output[5] = input[1];
    output[6] = input[2];
    output[7] = input[3];
    output[8] = input[4];
    output[9] = input[5];
    output[10] = input[6];
    output[11] = input[7];
    output[12] = input[8];
    output[13] = input[9];
}

extern "C" void fn_02e2a30c(void* p, unsigned char v) { *((unsigned char*)p + 707) = v; }

extern "C" void fn_0378da14(void*);

extern "C" void fn_02e2a320(int value) { fn_0378da14((void*)(value + 148)); }

extern "C" void fn_02e2a428(void* p, float v) { *(float*)((char*)p + 268) = v; }

extern "C" void fn_02e2a594(void* p, float v) { *(float*)((char*)p + 272) = v; }

extern "C" bool fn_0378da88(void* context);

extern "C" bool fn_02e2a59c(void* object) { return fn_0378da88((char*)object + 160); }

extern "C" void fn_02e2a5a4(unsigned int* output, const unsigned int* input) {
    output[0] = input[56];
    output[1] = input[57];
    output[2] = input[58];
}

extern "C" unsigned char fn_02e2a5c0(void* p) { return *((unsigned char*)p + 701); }

extern "C" const float data_10212ce8;

extern "C" float fn_02e2ac60(void* p) { return data_10212ce8; }
