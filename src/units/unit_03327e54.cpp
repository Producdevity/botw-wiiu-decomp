#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_033277f0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03327988(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned data_1054df84;

extern "C" float data_1054df88;

extern "C" float data_1054df8c;

extern "C" unsigned data_1054df90;

extern "C" const float data_102b10b4;

extern "C" const float data_102b10b8;

extern "C" void fn_03327e54() {
    data_1054df84 = 0;
    data_1054df88 = data_102b10b4;
    data_1054df8c = data_102b10b8;
    data_1054df90 = 0x8004efu;
}

extern "C" bool fn_03327e94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03327ea0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03327eac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03327eb8(void* p) { return false; }

extern "C" bool fn_03327ec0(void* p) { return false; }

extern "C" bool fn_03327ec8(void* p) { return true; }

extern "C" bool fn_03327ed8(void* p) { return false; }

extern "C" bool fn_03327ee0(void* p) { return false; }

extern "C" bool fn_03327ee8(void* p) { return true; }

extern "C" void* fn_03327ef4(void*, void*) { return 0; }

extern "C" int fn_03327efc(const void*) { return 0; }

extern "C" bool fn_03327f04(void* p) { return true; }

extern "C" void* fn_03327f0c(const void*) { return 0; }

extern "C" bool fn_03327f14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03327f28(void*) {}

extern "C" void* fn_03327f2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_033280e8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe28, data_10492e3c, data_102b106c, Token,
                            data_10485ed4, data_10486d3c, data_102b105c, Token, data_10485ed0,
                            data_10486d38, data_102b104c);

extern "C" bool fn_033280f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
