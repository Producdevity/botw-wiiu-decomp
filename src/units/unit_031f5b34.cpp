#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_031f5840(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_031f5854(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_031f5928(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_031f59fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_1054c308;

extern "C" float data_1054c30c;

extern "C" float data_1054c310;

extern "C" unsigned data_1054c314;

extern "C" const float data_10295748;

extern "C" const float data_1029574c;

extern "C" void fn_031f5b34() {
    data_1054c308 = 0;
    data_1054c30c = data_10295748;
    data_1054c310 = data_1029574c;
    data_1054c314 = 0x8004efu;
}

extern "C" const unsigned char data_10295258[];

extern "C" const unsigned char data_10295268[];

extern "C" const unsigned char data_10295280[];

extern "C" void fn_03796418(void* object, unsigned flags);

extern "C" void fn_031f5b74(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_10295258;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_10295268;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_10295280;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03796418(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" bool fn_031f5bec(void* p) { return true; }

extern "C" bool fn_031f5bf4(void* p) { return true; }

extern "C" bool fn_031f5c38(void* p) { return false; }

extern "C" const float data_10295750;

extern "C" float fn_031f5c7c(void* p) { return data_10295750; }

extern "C" bool fn_031f5c88(void* p) { return false; }

extern "C" bool fn_031f5c90(void* p) { return false; }

extern "C" bool fn_031f5ca0(void* p) { return false; }

extern "C" bool fn_031f5ca8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104928cc, data_104928d0, data_10295298, Token,
                            data_10485cd8, data_10485cdc, data_10295248, Token, data_10485cd0,
                            data_10485cd4, data_10295238);

extern "C" bool fn_031f5e30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
