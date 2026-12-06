#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02ecb1b4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02ecb288(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_02ecb5cc(void* p) { return (char*)p + 76; }

extern "C" float data_1021c894;

extern "C" char* data_10463798;

extern "C" unsigned char fn_02a2c0d4(void* p);

extern "C" float fn_02a2c410(void* p);

namespace {
struct ScalarValueTarget {
    char unknown_0[0xC0];
    float value_c0;
};
} // namespace

extern "C" void fn_02ecc30c(void* object) {
    if (fn_02a2c0d4(data_10463798) != 0) {
        static_cast<ScalarValueTarget*>(object)->value_c0 = -fn_02a2c410(data_10463798);
        return;
    }
    static_cast<ScalarValueTarget*>(object)->value_c0 = data_1021c894;
}

extern "C" void* fn_02ece0a0(void* p) { return (char*)p + 76; }

extern "C" const float data_1021c990;

extern "C" float fn_02ece274(void* p) { return data_1021c990; }

extern "C" const float data_1021c998;

extern "C" float fn_02ece280(void* p) { return data_1021c998; }

extern "C" const float data_1021c9a0;

extern "C" float fn_02ece28c(void* p) { return data_1021c9a0; }
