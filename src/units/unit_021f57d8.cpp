#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021f53cc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021f5420(void* p) { return true; }

extern "C" void fn_021f5428(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" void fn_021f548c(void*);

struct Owner;

extern "C" bool fn_02953498(void*, int, int, int, int);

extern "C" void fn_021f5624(struct Owner** handle) {
    if (fn_02953498(*handle, 0x46, 0, 0, 0) != 0) {
        fn_021f548c(handle);
    }
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_021f5ae8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_021f5bbc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_021f5bd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f5bdc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f5be8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f5bf4(void* p) { return false; }

extern "C" bool fn_021f5bfc(void* p) { return false; }

extern "C" bool fn_021f5c04(void* p) { return true; }

extern "C" bool fn_021f5c0c(void* p) { return false; }

extern "C" bool fn_021f5c14(void* p) { return false; }

extern "C" bool fn_021f5c1c(void* p) { return true; }

extern "C" void* fn_021f5c28(void*, void*) { return 0; }

extern "C" int fn_021f5c30(const void*) { return 0; }

extern "C" bool fn_021f5c38(void* p) { return true; }

extern "C" void* fn_021f5c40(const void*) { return 0; }

extern "C" bool fn_021f5c48(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f5c5c(void*) {}

extern "C" void* fn_021f5c60(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f5c68(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488970, data_10488974, data_1004edb4, Token,
                            data_10485ed4, data_10486d3c, data_1004eda4, Token, data_10485ed0,
                            data_10486d38, data_1004ed94);

extern "C" bool fn_021f5c70(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedValueHolder {
    unsigned value;
};
} // namespace

extern "C" void* fn_021f5d2c(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedValueHolder));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedValueHolder*>(storage)->value = 0;
    return storage;
}
