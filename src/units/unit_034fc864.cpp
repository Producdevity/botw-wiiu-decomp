#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_034fc3a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034fc414(void* p) { *(int*)((char*)p + 0) = -1; }

extern "C" void fn_037d790c(void* object, unsigned flags);

extern "C" void fn_034fc57c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037d790c, 0, 0>(object, release_flags);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10493fc0, data_10493fc4, data_102d0a5c, Token,
                            data_10486280, data_10492664, data_102d0a0c, Token, data_1048627c,
                            data_10492660, data_102d09fc);

extern "C" bool fn_034fc77c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_034fcb64(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034fcc38(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_034fced8(void* p) { return 20; }

extern "C" int fn_034fcee0(void* p) { return 4; }
