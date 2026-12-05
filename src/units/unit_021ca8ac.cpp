#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10044f20[];

extern "C" void* fn_021ca550(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10044f20;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021ca5bc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021ca610(void*, void*) { return true; }

extern "C" void fn_021ca740(void*) {}

extern "C" unsigned data_104a9a64;

extern "C" float data_104a9a68;

extern "C" float data_104a9a6c;

extern "C" unsigned data_104a9a70;

extern "C" const float data_10044f18;

extern "C" const float data_10044f1c;

extern "C" void fn_021ca8ac() {
    data_104a9a64 = 0;
    data_104a9a68 = data_10044f18;
    data_104a9a6c = data_10044f1c;
    data_104a9a70 = 0x8004efu;
}

extern "C" bool fn_021ca8ec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021ca930(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ca93c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ca948(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ca954(void*) { return false; }

extern "C" bool fn_021ca95c(void*) { return false; }

extern "C" bool fn_021ca964(void* p) { return true; }

extern "C" bool fn_021ca96c(void* p) { return false; }

extern "C" bool fn_021ca974(void* p) { return false; }

extern "C" bool fn_021ca97c(void*) { return true; }

extern "C" void fn_021ca984(void*) {}

extern "C" void* fn_021ca988(void*, void*) { return 0; }

extern "C" int fn_021ca990(const void*) { return 0; }

extern "C" bool fn_021ca998(void*, void*, void*) { return true; }

extern "C" void* fn_021ca9a0(const void*) { return 0; }

extern "C" bool fn_021ca9a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ca9bc(void*) {}

extern "C" void* fn_021ca9c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021cab58(void*, const void*) { return true; }

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_021cac48(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_021cad1c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104885e0, data_104885e4, data_10044e94, Token,
                            data_10485ed4, data_10486d3c, data_10044e84, Token, data_10485ed0,
                            data_10486d38, data_10044e74);

extern "C" bool fn_021cad30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
