#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03961a58(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03961a6c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03961b40(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03961c14(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_03961c28(void* p) { return *(unsigned*)((char*)p + 0); }

extern "C" int fn_03961c30(void* p) { return 27; }

typedef int s32;

extern "C" void* fn_0308e578(unsigned size);

extern "C" s32** fn_03946024(s32** object, void* param1, void* param2, void* param3);

extern "C" s32 data_1034371c;

extern "C" s32** fn_03961c38(s32** object, void* param1, void* param2, void* param3) {
    s32** result;

    result = object;
    if (result == 0) {
        result = (s32**)fn_0308e578(0x4U);
    }
    if (result != 0) {
        fn_03946024(result, param1, param2, param3);
        *result = &data_1034371c;
    }
    return result;
}

extern "C" const float data_10343714;

extern "C" float fn_03961d90(void* p) { return data_10343714; }

extern "C" int fn_03961da0(void* p) { return -1; }

extern "C" bool fn_03961da8(void* p) { return true; }

extern "C" const float data_10343718;

extern "C" float fn_03961dcc(void* p) { return data_10343718; }

extern "C" bool fn_03961dec(void* p) { return true; }

extern "C" bool fn_03961df4(void* p) { return false; }

extern "C" int fn_03961e04(void* p) { return -1; }

extern "C" int fn_03961e0c(void* p) { return -1; }

extern "C" bool fn_03961e14(void* p) { return false; }

extern "C" bool fn_03961e1c(void* p) { return false; }

extern "C" bool fn_03961e28(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104873f4, data_1049733c, data_10343704, Token,
                            data_104873e4, data_10495dc4, data_103436f4, Token, data_10486300,
                            data_10495dac, data_103436e4);

extern "C" bool fn_03961e30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_03961eec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03961f00(void* p) { return false; }

extern "C" void fn_039461dc(void*, void*, void*, void*);

extern "C" s32 data_103438c8;

extern "C" void* fn_03961f08(void* storage, void* first, void* second, void* third) {
    s32** object = (s32**)storage;

    if (object != 0 || (object = (s32**)fn_0308e578(0xCU), object != 0)) {
        fn_039461dc(object, first, second, third);
        *object = &data_103438c8;
    }
    return object;
}

extern "C" unsigned data_105957dc;

extern "C" float data_105957e0;

extern "C" float data_105957e4;

extern "C" unsigned data_105957e8;

extern "C" const float data_103438c0;

extern "C" const float data_103438c4;

extern "C" void fn_039642fc() {
    data_105957dc = 0;
    data_105957e0 = data_103438c0;
    data_105957e4 = data_103438c4;
    data_105957e8 = 0x8004efu;
}

extern "C" const float data_103438b0;

extern "C" float fn_0396433c(void* p) { return data_103438b0; }

extern "C" int fn_0396434c(void* p) { return -1; }

extern "C" bool fn_03964354(void* p) { return false; }

extern "C" void fn_03946284(void* object, unsigned flags);

extern "C" void fn_03964418(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03946284, 0, 0>(object, release_flags);
}

extern "C" const float data_103438b8;

extern "C" float fn_0396446c(void* p) { return data_103438b8; }
