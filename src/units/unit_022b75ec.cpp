#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022b5be0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022b5c34(void* p) { return true; }

extern "C" void* fn_022b78c8(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 4;
    return base;
}

extern "C" bool fn_022b78e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022b78f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022b78fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022b7908(void* p) { return false; }

extern "C" bool fn_022b7910(void* p) { return false; }

extern "C" bool fn_022b7918(void* p) { return true; }

extern "C" bool fn_022b7920(void* p) { return false; }

extern "C" bool fn_022b7928(void* p) { return false; }

extern "C" bool fn_022b7930(void* p) { return true; }

extern "C" void* fn_022b793c(void*, void*) { return 0; }

extern "C" int fn_022b7944(const void*) { return 0; }

extern "C" bool fn_022b794c(void* p) { return true; }

extern "C" void* fn_022b7954(const void*) { return 0; }

extern "C" bool fn_022b795c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022b7970(void*) {}

extern "C" void* fn_022b7974(const void*, unsigned int) { return 0; }

extern "C" bool fn_022b797c(void*, const void*) { return true; }

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_022b82bc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_022b8390(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104897c4, data_104897c8, data_100733f0, Token,
                            data_10485ed4, data_10486d3c, data_100733e0, Token, data_10485ed0,
                            data_10486d38, data_100733d0);

extern "C" bool fn_022b83a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
