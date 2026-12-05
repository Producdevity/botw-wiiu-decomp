#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021578f4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

typedef void (*Action)(void*);

extern "C" bool fn_02157948(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    ((Action)vtable[65])(p);
    return true;
}

extern "C" bool fn_02157978(void* p) { return true; }

extern "C" unsigned data_104a2b88;

extern "C" float data_104a2b8c;

extern "C" float data_104a2b90;

extern "C" unsigned data_104a2b94;

extern "C" const float data_1003036c;

extern "C" const float data_10030370;

extern "C" void fn_02157e94() {
    data_104a2b88 = 0;
    data_104a2b8c = data_1003036c;
    data_104a2b90 = data_10030370;
    data_104a2b94 = 0x8004efu;
}

extern "C" bool fn_02157ed4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02157ee0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02157eec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02157ef8(void* p) { return false; }

extern "C" bool fn_02157f00(void* p) { return false; }

extern "C" bool fn_02157f10(void* p) { return false; }

extern "C" bool fn_02157f18(void* p) { return false; }

extern "C" bool fn_02157f20(void* p) { return true; }

extern "C" void* fn_02157f2c(void*, void*) { return 0; }

extern "C" int fn_02157f34(const void*) { return 0; }

extern "C" bool fn_02157f3c(void* p) { return true; }

extern "C" void* fn_02157f44(const void*) { return 0; }

extern "C" bool fn_02157f4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02157f60(void*) {}

extern "C" void* fn_02157f64(const void*, unsigned int) { return 0; }

extern "C" bool fn_02158120(void*, const void*) { return true; }

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02158210(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_021582e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487e30, data_10487e34, data_100302ac, Token,
                            data_10485ed4, data_10486d3c, data_1003029c, Token, data_10485ed0,
                            data_10486d38, data_1003028c);

extern "C" bool fn_021582f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
