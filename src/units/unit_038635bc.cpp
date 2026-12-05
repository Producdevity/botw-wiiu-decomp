#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03862868(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" float fn_0386287c(void* p) { return *(float*)((char*)p + 8); }

extern "C" short fn_03862884(void* p) { return *(short*)((char*)p + 6); }

extern "C" unsigned data_10580ddc;

extern "C" float data_10580de0;

extern "C" float data_10580de4;

extern "C" unsigned data_10580de8;

extern "C" const float data_10328604;

extern "C" const float data_10328608;

extern "C" void fn_038635bc() {
    data_10580ddc = 0;
    data_10580de0 = data_10328604;
    data_10580de4 = data_10328608;
    data_10580de8 = 0x8004efu;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_038635fc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_038636d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_038638b4(void* p) { return true; }

extern "C" bool fn_038638c8(void* p) { return true; }

extern "C" int fn_038638d8(void* p) { return -1; }

extern "C" bool fn_038638e0(void* p) { return false; }

extern "C" bool fn_038638e8(void* p) { return false; }

extern "C" float fn_038638f4(void* p) { return *(float*)((char*)p + 8); }

extern "C" short fn_038638fc(void* p) { return *(short*)((char*)p + 6); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104873f0, data_10495dd0, data_103284f0, Pointer,
                            data_104873e8, data_10495dc8, data_103284e0, Pointer, data_104873e4,
                            data_10495dc4, data_103284d0, Pointer, data_10486300, data_10495dac,
                            data_103284c0);

extern "C" bool fn_03863904(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
