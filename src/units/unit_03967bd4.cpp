#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03966534(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03966548(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0396661c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039666f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const float data_103448a0;

extern "C" float fn_03966cd8(void* p) { return data_103448a0; }

extern "C" int fn_03966ce8(void* p) { return -1; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487434, data_10497364, data_10344880, Pointer,
                            data_10487410, data_10497360, data_10344870, Pointer, data_10487404,
                            data_1049667c, data_10344860, Token, data_104873f8, data_10495dd4,
                            data_10344850, Token, data_10486300, data_10495dac, data_10344840);

extern "C" bool fn_03966cfc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03969784(void*, void*, void*, void*);

extern "C" s32 data_10344a40;

extern "C" s32** fn_03966e3c(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03969784(result, param1, param2, param3);
        *result = &data_10344a40;
    }
    return result;
}

extern "C" const float data_10344a3c;

extern "C" float fn_03966f00(void* p) { return data_10344a3c; }

extern "C" int fn_03966f10(void* p) { return -1; }

extern "C" void fn_03946284(void* object, unsigned flags);

extern "C" void fn_03967064(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" s32 data_10344bec;

extern "C" s32** fn_039670b8(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03969784(result, param1, param2, param3);
        *result = &data_10344bec;
    }
    return result;
}

extern "C" s32 data_10344d34;

extern "C" s32** fn_03967180(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03969784(result, param1, param2, param3);
        *result = &data_10344d34;
    }
    return result;
}

extern "C" const float data_10344be8;

extern "C" float fn_03967248(void* p) { return data_10344be8; }

extern "C" int fn_03967258(void* p) { return -1; }

extern "C" void fn_039673ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" void fn_03967540(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" s32** fn_039651a4(s32**, void*, void*, void*);

extern "C" s32 data_10344ec0;

extern "C" s32** fn_03967594(s32** memory, void* first, void* second, void* third) {
    s32** object = memory;
    if (object != 0 || (object = (s32**)fn_0308e578(0xCU)) != 0) {
        fn_039651a4(object, first, second, third);
        *object = &data_10344ec0;
    }
    return object;
}

extern "C" const float data_10344ebc;

extern "C" float fn_03967694(void* p) { return data_10344ebc; }

extern "C" int fn_039676a4(void* p) { return -1; }

extern "C" void fn_039677b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" s32 data_10345074;

extern "C" s32** fn_03967808(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03969784(result, param1, param2, param3);
        *result = &data_10345074;
    }
    return result;
}

extern "C" unsigned data_105957fc;

extern "C" float data_10595800;

extern "C" float data_10595804;

extern "C" unsigned data_10595808;

extern "C" const float data_10345060;

extern "C" const float data_10345064;

extern "C" void fn_03967bd4() {
    data_105957fc = 0;
    data_10595800 = data_10345060;
    data_10595804 = data_10345064;
    data_10595808 = 0x8004efu;
}

extern "C" const float data_10345068;

extern "C" float fn_03967c14(void* p) { return data_10345068; }

extern "C" int fn_03967c24(void* p) { return -1; }
