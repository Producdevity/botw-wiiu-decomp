#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02ed15c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02ed169c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_02ed1d84(int value) {
    if (value == 12)
        return 8;
    if (value != 13)
        return value;
    return 9;
}

extern "C" bool fn_02ed1e0c(int value) { return value == 0x2e; }

namespace {}

extern "C" bool fn_02ed2778(int value) { return value == 8 || value == 9; }

typedef int s32;

extern "C" bool fn_02ed2778(int);

extern "C" void fn_02ed27bc(void*, void*);

extern "C" int fn_03079898(void*);

namespace {
struct ValueQueryGate {
    char unknown_0[0xBC];
    s32 value;
};
} // namespace

extern "C" void fn_02ed2850(void* object) {
    if (fn_03079898(0) != 0 && fn_02ed2778(static_cast<ValueQueryGate*>(object)->value) != 0) {
        fn_02ed27bc(object, 0);
    }
}
