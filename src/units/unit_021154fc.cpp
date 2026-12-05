#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0211506c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021150c0(void* p) { return true; }

extern "C" unsigned char data_10025414[];

extern "C" unsigned char data_10025424[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" void fn_02115488(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10025414;
        fn_030e9fac(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10025424;
    }
    fn_030e9fac(self, (char*)self + 24, &key);
}

extern "C" void fn_02115c28(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02115d10(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02115de4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02115df0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02115dfc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02115e08(void* p) { return false; }

extern "C" bool fn_02115e10(void* p) { return false; }

extern "C" bool fn_02115e18(void* p) { return true; }

extern "C" bool fn_02115e20(void* p) { return false; }

extern "C" bool fn_02115e28(void* p) { return false; }

extern "C" bool fn_02115e30(void* p) { return true; }

extern "C" void* fn_02115e3c(void*, void*) { return 0; }

extern "C" int fn_02115e44(const void*) { return 0; }

extern "C" bool fn_02115e4c(void* p) { return true; }

extern "C" void* fn_02115e54(const void*) { return 0; }

extern "C" bool fn_02115e5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02115e70(void*) {}

extern "C" void* fn_02115e74(const void*, unsigned int) { return 0; }

extern "C" bool fn_02115e7c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104879cc, data_104879d0, data_10025184, Token,
                            data_10485ed4, data_10486d3c, data_10025174, Token, data_10485ed0,
                            data_10486d38, data_10025164);

extern "C" bool fn_02115e84(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
