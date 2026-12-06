#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_03bc1f1c(void* self, int v) {
    if (v)
        v = 255;
    *reinterpret_cast<unsigned char*>(static_cast<char*>(self) + 280) = v;
}

struct ListLink {
    ListLink* next;
    ListLink* previous;
};

extern "C" void fn_0308e7e8(ListLink* predecessor, ListLink* link);

namespace {

struct OwnerView {
    unsigned char unknown_0[288];
    ListLink sentinel;
    unsigned count;
    unsigned linkOffset;
};

typedef char OwnerViewSize[sizeof(OwnerView) == 304 ? 1 : -1];

} // namespace

extern "C" void fn_03bc1fa8(void* context, void* object) {
    OwnerView* owner = static_cast<OwnerView*>(context);
    if (!object)
        return;
    unsigned char* storage = static_cast<unsigned char*>(object);
    ListLink* link = reinterpret_cast<ListLink*>(storage + owner->linkOffset);
    fn_0308e7e8(&owner->sentinel, link);
    ++owner->count;
}

extern "C" unsigned fn_03bc2550(void* object) {
    unsigned value = *(unsigned*)((char*)object + 248);
    return (-value & ~value) >> 31;
}

extern "C" void fn_03bc27f0(void* p) { *((unsigned char*)p + 4) = 0; }

extern "C" void fn_03bc286c(unsigned int* output, const unsigned int* input) {
    output[2] = input[0];
    output[3] = input[1];
    output[4] = input[2];
}

extern "C" bool fn_03bc2c48(char* self) { return *(float*)(self + 20) != *(float*)(self + 24); }

extern "C" float fn_03bc2cec(void* p) { return *(float*)((char*)p + 20); }

extern "C" void fn_03bb6048(int);

extern "C" void fn_03bc2e88(int value) { fn_03bb6048(value + 20); }

typedef int s32;

extern "C" void fn_03bc2b84(void*);

extern "C" void fn_03bc2d28(void*);

extern "C" void fn_03bc2f14(void*);

namespace {
struct ValueGateTarget {
    char unknown_0[0x24];
    s32 value;
};
} // namespace

extern "C" void fn_03bc2fa0(void* object) {
    if (static_cast<ValueGateTarget*>(object)->value != 0) {
        fn_03bc2b84(object);
        fn_03bc2d28(object);
        fn_03bc2f14(object);
    }
}

extern "C" void fn_03bc2ff8(void* p) { *(int*)((char*)p + 20) = 0; }

namespace {
struct OutputView {
    unsigned char unknown_0[4];
    float field_4;
    float field_8;
    float field_c;
    unsigned field_10;
    unsigned char unknown_14[24];
    unsigned field_2c;
};
struct InputView {
    float field_0;
    float field_4;
    float field_8;
    unsigned field_c;
};
} // namespace

extern "C" void fn_03bc3004(OutputView* output, const InputView* input) {
    output->field_4 = input->field_0;
    output->field_8 = input->field_4;
    output->field_c = input->field_8;
    const unsigned input_c = input->field_c;
    output->field_10 = input_c;
    output->field_2c = input_c;
}

extern "C" void fn_03bc34c0(unsigned int* output, const unsigned int* input) {
    output[0] = input[0];
    output[1] = input[1];
}

extern "C" void fn_03bc37bc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_03bc38d8() { return 20; }

extern "C" void fn_03bc40d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03bc45e0(void* p, unsigned v) { *(unsigned*)((char*)p + 204) = v; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03bc52d4(void*, unsigned);

extern "C" unsigned char data_103cd9a8[];

extern "C" void fn_03bc4e34(void* self, int flags) {
    unsigned char* vtable = data_103cd9a8;
    if (self != 0) {
        *(unsigned char**)((char*)self + 56) = vtable;
        fn_03bc52d4((char*)self + 80, 2);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void fn_03bc4f74(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03bc4f88(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_03bc505c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_03bc5130(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03bc52d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
