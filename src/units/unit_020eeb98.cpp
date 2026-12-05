#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_020eeec4(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_020eef98(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_020eefac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020eefb8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020eefc4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020eefd0(void* p) { return false; }

extern "C" bool fn_020eefd8(void* p) { return false; }

extern "C" bool fn_020eefe0(void* p) { return true; }

extern "C" bool fn_020eefe8(void* p) { return false; }

extern "C" bool fn_020eeff0(void* p) { return false; }

extern "C" bool fn_020eeff8(void* p) { return true; }

extern "C" void* fn_020ef004(void*, void*) { return 0; }

extern "C" int fn_020ef00c(const void*) { return 0; }

extern "C" bool fn_020ef014(void* p) { return true; }

extern "C" void* fn_020ef01c(const void*) { return 0; }

extern "C" bool fn_020ef024(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020ef038(void*) {}

extern "C" void* fn_020ef03c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020ef044(void*, const void*) { return true; }

extern "C" void* fn_020ef04c(void* p) { return (char*)p + 16; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_020ef054(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 0x10;
        fn_0378da14(bytes + 0x1c);
        fn_0378da14(handle);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487720, data_1048771c, data_1001dcd8, Token,
                            data_10485ed4, data_10486d3c, data_1001dc20, Token, data_10485ed0,
                            data_10486d38, data_1001dc10);

extern "C" bool fn_020ef0b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
