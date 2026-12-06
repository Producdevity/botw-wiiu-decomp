#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_0312d9e8(int);

extern "C" void fn_0312da60(int value) { fn_0312d9e8(value); }

namespace {
struct MemberBlockResetTarget {
    char unknown_0[0x1F0];
    char member_1f0[0x6C];
    int value_25c;
};
} // namespace

extern "C" void fn_037e6fbc(int);

extern "C" void fn_0312da64(void* object) {
    if (static_cast<MemberBlockResetTarget*>(object)->value_25c != 0) {
        fn_037e6fbc(
            reinterpret_cast<int>(static_cast<MemberBlockResetTarget*>(object)->member_1f0));
        static_cast<MemberBlockResetTarget*>(object)->value_25c = 0;
    }
}

extern "C" unsigned data_1054b2fc;

extern "C" float data_1054b300;

extern "C" float data_1054b304;

extern "C" unsigned data_1054b308;

extern "C" const float data_10284a64;

extern "C" const float data_10284a68;

extern "C" void fn_0312f63c() {
    data_1054b2fc = 0;
    data_1054b300 = data_10284a64;
    data_1054b304 = data_10284a68;
    data_1054b308 = 0x8004efu;
}

extern "C" void fn_0312f67c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0312f690(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0312f764(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0312f838(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
