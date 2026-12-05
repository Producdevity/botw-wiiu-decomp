#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/safe_string.h"

extern "C" void fn_029d90c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_029d91a8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_029d927c(void* p) { return false; }

extern "C" bool fn_029d9284(void* p) { return false; }

extern "C" bool fn_029d9290(void* p) { return true; }

extern "C" void fn_029d9378(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" unsigned char data_10181fb0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029d944c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10181fb0;
    }
    fn_030ff7a8(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104fa2d8;

extern "C" float data_104fa2dc;

extern "C" float data_104fa2e0;

extern "C" unsigned data_104fa2e4;

extern "C" const float data_10181fbc;

extern "C" const float data_10181fc0;

extern "C" void fn_029d9540() {
    data_104fa2d8 = 0;
    data_104fa2dc = data_10181fbc;
    data_104fa2e0 = data_10181fc0;
    data_104fa2e4 = 0x8004efu;
}
