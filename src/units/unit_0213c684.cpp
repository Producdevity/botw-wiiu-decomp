#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0213c158(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0213c3d8(void* p) { return true; }

extern "C" unsigned data_104a1320;

extern "C" float data_104a1324;

extern "C" float data_104a1328;

extern "C" unsigned data_104a132c;

extern "C" const float data_1002abf8;

extern "C" const float data_1002abfc;

extern "C" void fn_0213c684() {
    data_104a1320 = 0;
    data_104a1324 = data_1002abf8;
    data_104a1328 = data_1002abfc;
    data_104a132c = 0x8004efu;
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0213c7ac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0213c880(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0213c894(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0213c8a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0213c8ac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0213c8b8(void* p) { return false; }

extern "C" bool fn_0213c8c0(void* p) { return false; }

extern "C" bool fn_0213c8d0(void* p) { return false; }

extern "C" bool fn_0213c8d8(void* p) { return false; }

extern "C" bool fn_0213c8e0(void* p) { return true; }

extern "C" void* fn_0213c8ec(void*, void*) { return 0; }

extern "C" int fn_0213c8f4(const void*) { return 0; }

extern "C" bool fn_0213c8fc(void* p) { return true; }

extern "C" void* fn_0213c904(const void*) { return 0; }

extern "C" bool fn_0213c90c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0213c920(void*) {}

extern "C" void* fn_0213c924(const void*, unsigned int) { return 0; }

extern "C" bool fn_0213cae0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487c04, data_10487c08, data_1002ab28, Token,
                            data_10485ed4, data_10486d3c, data_1002ab18, Token, data_10485ed0,
                            data_10486d38, data_1002ab08);

extern "C" bool fn_0213cae8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
