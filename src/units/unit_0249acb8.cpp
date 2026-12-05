#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0249ae20(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0249aef4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0249af08(void* p) { return true; }

extern "C" bool fn_0249af44(void* p) { return false; }

extern "C" const float data_100c4508;

extern "C" float fn_0249af88(void* p) { return data_100c4508; }

extern "C" bool fn_0249af94(void* p) { return false; }

extern "C" bool fn_0249af9c(void* p) { return false; }

extern "C" bool fn_0249afac(void* p) { return false; }

extern "C" bool fn_0249afb4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b11c, data_1048b120, data_100c44a8, Pointer,
                            data_104870dc, data_1048b0e0, data_100c4498, Pointer, data_104870d8,
                            data_1048b0dc, data_100c4488, Token, data_10485cd8, data_10485cdc,
                            data_100c4478, Token, data_10485cd0, data_10485cd4, data_100c4400);

extern "C" bool fn_0249b130(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
