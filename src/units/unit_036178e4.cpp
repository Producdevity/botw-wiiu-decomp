#include "botw/buffered_safe_string.h"
#include "botw/zeroed_pair.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03616dd4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03616ea8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_03616f7c(void* storage) { return zeroed_pair::construct(storage); }

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_03617164(void);

extern "C" int fn_03617230(void);

extern "C" u8 fn_036172fc(void) {
    s32 result = 1;

    if (fn_03617164() == 0 && fn_03617230() == 0) {
        result = 0;
    }
    return result;
}

extern "C" void fn_0434c270(void*);

extern "C" unsigned char data_102fbce8[];

extern "C" void fn_036178d8() { fn_0434c270(data_102fbce8); }
