#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" int fn_037e5ec0(void*);

namespace {
struct Object {
    char padding_0[0x10];
    s32 state;
    char member[0x30];
};
} // namespace

extern "C" void* fn_037b9d80(void* memory) {
    Object* object = (Object*)memory;

    if (object != 0 || (object = (Object*)fn_0308e578(0x44U), object != 0)) {
        object->state = 0;
        fn_037e5ec0(object->member);
    }
    return object;
}

extern "C" int fn_037ba4ec(const unsigned* a, const unsigned* b) {
    if (*a < *b)
        return -1;
    return *a > *b;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_037bbb04(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037bbbd8(void* object, unsigned flags) {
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

extern "C" void* fn_037bbbec(void* storage) {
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
