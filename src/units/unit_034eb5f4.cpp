#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_034ead70(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_034ead84(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034eae58(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034eaf2c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_034eaf40(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

typedef int s32;

extern "C" void fn_0308e6d0(void*);

struct Object;

extern "C" void fn_037e58bc(Object*, unsigned);

extern "C" s32 data_102cf708;

namespace {
struct Layout {
    char padding_0[0x18];
    s32* vtable;
};
} // namespace

extern "C" void fn_034eaf80(struct Object* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_102cf708;
        fn_037e58bc(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" int fn_034eb0a4(void* p) { return 4; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10493c14, data_10493f8c, data_102cf688, Pointer,
                            data_10485f08, data_1048b0d8, data_102cf678, Pointer, data_10485eec,
                            data_104868ec, data_102cf668, Pointer, data_10485ee8, data_10486a8c,
                            data_102cf658);

extern "C" bool fn_034eb0ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_034eb1a8(void* p) { return true; }

extern "C" s32 data_102cf7dc;

extern "C" void fn_034eb1b4(struct Object* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_102cf7dc;
        fn_037e58bc(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned data_10555628;

extern "C" float data_1055562c;

extern "C" float data_10555630;

extern "C" unsigned data_10555634;

extern "C" const float data_102cf764;

extern "C" const float data_102cf768;

extern "C" void fn_034eb5f4() {
    data_10555628 = 0;
    data_1055562c = data_102cf764;
    data_10555630 = data_102cf768;
    data_10555634 = 0x8004efu;
}
