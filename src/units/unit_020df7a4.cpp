#include "botw/safe_string.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_020defbc(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" bool fn_020df004(void* p) { return false; }

extern "C" unsigned char data_1001c324[];

extern "C" unsigned char data_1001c318[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" void fn_020df730(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001c324;
        fn_030e9ff4(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001c318;
    }
    fn_030e9fac(self, (char*)self + 20, &key);
}

extern "C" void fn_020df9cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_020df9e0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_020dfab4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_020dfb88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_020dfb9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020dfba8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020dfbb4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020dfbc0(void* p) { return false; }

extern "C" bool fn_020dfbc8(void* p) { return false; }

extern "C" bool fn_020dfbd0(void* p) { return true; }

extern "C" bool fn_020dfbd8(void* p) { return false; }

extern "C" bool fn_020dfbe0(void* p) { return false; }

extern "C" bool fn_020dfbe8(void* p) { return true; }

extern "C" void* fn_020dfbf4(void*, void*) { return 0; }

extern "C" int fn_020dfbfc(const void*) { return 0; }

extern "C" bool fn_020dfc04(void* p) { return true; }

extern "C" void* fn_020dfc0c(const void*) { return 0; }

extern "C" bool fn_020dfc14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020dfc28(void*) {}

extern "C" void* fn_020dfc2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020dfc34(void*, const void*) { return true; }

extern "C" void* fn_020dfc3c(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048765c, data_10487660, data_1001c308, Token,
                            data_10485ed4, data_10486d3c, data_1001c260, Token, data_10485ed0,
                            data_10486d38, data_1001c250);

extern "C" bool fn_020dfc44(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
