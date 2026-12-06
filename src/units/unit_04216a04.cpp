#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030deb2c(int);

namespace {
typedef int (*Method)(void*, int, int);

struct VtableSlotFieldTarget {
    char unknown_0[0xC];
    Method* vtable;
    char unknown_10[0xD4];
    char field_e4;
};
} // namespace

extern "C" void fn_04214168(void* object, int value) {
    VtableSlotFieldTarget* self = static_cast<VtableSlotFieldTarget*>(object);
    fn_030deb2c((int)&self->field_e4);
    self->vtable[7](object, value + 1, 0);
}

extern "C" void fn_04214734(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_1041842c[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bbd6c(void*, void*);

extern "C" void fn_030dea80(void* object, unsigned flags);

extern "C" void fn_042147cc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        {
            const void* const table = data_1041842c;
            (*(const void**)((char*)object + 24)) = table;
        }
        fn_030dea80((char*)object + 228, 2U);
        fn_030dea80((char*)object + 176, 2U);
        fn_030bbd6c(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_04214844(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_04214918(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_042149ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030b7184(void* object, unsigned flags);

extern "C" void fn_04214ad4(void* object, unsigned flags) {
    teardown::destroy<fn_030b7184, 0, 0>(object, flags);
}

extern "C" int fn_04215320(void* p) { return 128; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486f8c, data_1049265c, data_10418570, Pointer,
                            data_104867c8, data_1049160c, data_10418560, Pointer, data_10485eec,
                            data_104868ec, data_10418550, Pointer, data_10485ee8, data_10486a8c,
                            data_10418540);

extern "C" bool fn_04215328(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_04215424(void* p) { return true; }

extern "C" void fn_04216228(float* output, const float* input) {
    output[0] = input[0];
    output[1] = input[4];
    output[2] = input[8];
    output[3] = input[1];
    output[4] = input[5];
    output[5] = input[9];
    output[6] = input[2];
    output[7] = input[6];
    output[8] = input[10];
    output[9] = input[3];
    output[10] = input[7];
    output[11] = input[11];
}

extern "C" void fn_04216830(void* p, unsigned v) { *(unsigned*)((char*)p + 4) = v; }

extern "C" void fn_04216838(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_04216840(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

struct ListLink {
    ListLink* next;
    ListLink* previous;
};

extern "C" void fn_0308e7e8(ListLink* predecessor, ListLink* link);

namespace {

struct OwnerView {
    unsigned char unknown_0[20];
    ListLink sentinel;
    unsigned count;
    unsigned linkOffset;
};

typedef char OwnerViewSize[sizeof(OwnerView) == 36 ? 1 : -1];

} // namespace

extern "C" void fn_04216848(void* context, void* object) {
    OwnerView* owner = static_cast<OwnerView*>(context);
    __schedule_barrier();
    unsigned char* storage = static_cast<unsigned char*>(object);
    ListLink* link = reinterpret_cast<ListLink*>(storage + owner->linkOffset);
    fn_0308e7e8(&owner->sentinel, link);
    ++owner->count;
}
