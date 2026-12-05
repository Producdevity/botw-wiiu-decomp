#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_03946284(void* object, unsigned flags);

extern "C" void fn_03967d78(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" void fn_03968910(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const float data_10345290;

extern "C" float fn_03968924(void* p) { return data_10345290; }

extern "C" int fn_03968934(void* p) { return -1; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487420, data_10497380, data_103451fc, Pointer,
                            data_10487404, data_1049667c, data_103451ec, Pointer, data_104873f8,
                            data_10495dd4, data_103451dc, Pointer, data_10486300, data_10495dac,
                            data_103451cc);

extern "C" bool fn_03968948(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03968a5c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03968b30(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03968c04(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03969dcc(void*, void*, void*, void*);

extern "C" s32 data_10345428;

extern "C" s32** fn_03968c18(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03969dcc(result, param1, param2, param3);
        *result = &data_10345428;
    }
    return result;
}

extern "C" const float data_10345424;

extern "C" float fn_03968cdc(void* p) { return data_10345424; }

extern "C" int fn_03968cec(void* p) { return -1; }

extern "C" void fn_03968e40(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" void* fn_03969784(void*, void*, void*, void*);

extern "C" s32 data_103455f0;

extern "C" s32** fn_03968e94(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03969784(result, param1, param2, param3);
        *result = &data_103455f0;
    }
    return result;
}

extern "C" s32** fn_03968e94(s32**, void*, void*, void*);

extern "C" s32 data_10345738;

extern "C" s32** fn_03969024(s32** object, void* param1, void* param2, void* param3) {
    if (object != 0 || (object = (s32**)fn_0308e578(0xCU), object != 0)) {
        fn_03968e94(object, param1, param2, param3);
        *object = &data_10345738;
    }
    return object;
}

extern "C" const float data_103455ec;

extern "C" float fn_039693b4(void* p) { return data_103455ec; }

extern "C" int fn_039693c4(void* p) { return -1; }

extern "C" void fn_03969518(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" void fn_039696ec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" s32** fn_039651a4(s32**, void*, void*, void*);

extern "C" s32 data_103458d4;

extern "C" void* fn_03969784(void* storage, void* first, void* second, void* third) {
    s32** object = (s32**)storage;

    if (object != 0 || (object = (s32**)fn_0308e578(0xCU), object != 0)) {
        fn_039651a4(object, first, second, third);
        *object = &data_103458d4;
    }
    return object;
}

extern "C" const float data_103458d0;

extern "C" float fn_039699d8(void* p) { return data_103458d0; }

extern "C" int fn_039699e8(void* p) { return -1; }

extern "C" void fn_03969af8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" s32 data_10345a78;

extern "C" s32** fn_03969b4c(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03969784(result, param1, param2, param3);
        *result = &data_10345a78;
    }
    return result;
}

extern "C" const float data_10345a74;

extern "C" float fn_03969c14(void* p) { return data_10345a74; }

extern "C" int fn_03969c24(void* p) { return -1; }

extern "C" void fn_03969d78(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" s32 data_10345c14;

extern "C" void* fn_03969dcc(void* storage, void* first, void* second, void* third) {
    s32** object = (s32**)storage;

    if (object != 0 || (object = (s32**)fn_0308e578(0xCU), object != 0)) {
        fn_039651a4(object, first, second, third);
        *object = &data_10345c14;
    }
    return object;
}

extern "C" const float data_10345c10;

extern "C" float fn_0396a030(void* p) { return data_10345c10; }

extern "C" int fn_0396a040(void* p) { return -1; }

extern "C" void fn_0396a150(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" s32 data_10345e7c;

extern "C" s32** fn_0396a1a4(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0xcU);
    }
    if (result != 0) {
        fn_03969dcc(result, param1, param2, param3);
        *result = &data_10345e7c;
    }
    return result;
}

extern "C" unsigned data_1059580c;

extern "C" float data_10595810;

extern "C" float data_10595814;

extern "C" unsigned data_10595818;

extern "C" const float data_10345e70;

extern "C" const float data_10345e74;

extern "C" void fn_0396a518() {
    data_1059580c = 0;
    data_10595810 = data_10345e70;
    data_10595814 = data_10345e74;
    data_10595818 = 0x8004efu;
}

extern "C" void fn_0396a558(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0396a56c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0396a640(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0396a714(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const float data_10345e78;

extern "C" float fn_0396a728(void* p) { return data_10345e78; }

extern "C" int fn_0396a738(void* p) { return -1; }
