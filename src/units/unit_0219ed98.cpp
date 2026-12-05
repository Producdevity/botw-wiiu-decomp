#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0219e23c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0219e290(void* p) { return true; }

extern "C" int fn_02a155e0(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" void* data_10463708;

extern "C" void fn_0219e9a8(void* object) {
    if (((void*)data_10463708 != 0) && (fn_02a155e0(data_10463708) != 0)) {
        fn_030ea2cc(object);
    }
}

extern "C" void fn_0219efd4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0219f0bc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0219f190(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0219f1d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0219f1e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0219f1ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0219f1f8(void* p) { return false; }

extern "C" bool fn_0219f200(void* p) { return false; }

extern "C" bool fn_0219f208(void* p) { return true; }

extern "C" bool fn_0219f210(void* p) { return false; }

extern "C" bool fn_0219f218(void* p) { return false; }

extern "C" bool fn_0219f220(void* p) { return true; }

extern "C" void* fn_0219f22c(void*, void*) { return 0; }

extern "C" int fn_0219f234(const void*) { return 0; }

extern "C" bool fn_0219f23c(void* p) { return true; }

extern "C" void* fn_0219f244(const void*) { return 0; }

extern "C" bool fn_0219f24c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0219f260(void*) {}

extern "C" void* fn_0219f264(const void*, unsigned int) { return 0; }

extern "C" bool fn_0219f5ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048830c, data_10488310, data_1003cd2c, Token,
                            data_10485ed4, data_10486d3c, data_1003cd1c, Token, data_10485ed0,
                            data_10486d38, data_1003cd0c);

extern "C" bool fn_0219f5b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
