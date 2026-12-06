#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

struct Opaque_022072b0 {
    unsigned char unknown_00[4];
    unsigned char base[32];
    RangedHandle handle;
};

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022072b0(Opaque_022072b0* self, unsigned flags) {
    if (self) {
        self->handle.release();
        fn_030eb73c(self->base, 2);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_02b85948(void*, int, int, int);

namespace {
struct Provider {
    char unknown_0[0x1C];
    int (*callback)(void*);
};
struct ProviderValueSource {
    char unknown_0[0x10];
    int* source;
    int value;
    Provider* provider;
};
} // namespace

extern "C" int fn_02207330(void* object, int count) {
    static_cast<ProviderValueSource*>(object)->provider->callback(static_cast<char*>(object) + 20);
    fn_02b85948(static_cast<char*>(object) + 28, count,
                static_cast<ProviderValueSource*>(object)->value,
                *static_cast<ProviderValueSource*>(object)->source);
    return 1;
}

extern "C" unsigned char data_10052f7c[];

extern "C" unsigned char data_10052f84[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_0220740c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10052f7c;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10052f84;
    }
    fn_030e9aa8(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104ac448;

extern "C" float data_104ac44c;

extern "C" float data_104ac450;

extern "C" unsigned data_104ac454;

extern "C" const float data_10052f98;

extern "C" const float data_10052f9c;

extern "C" void fn_02207518() {
    data_104ac448 = 0;
    data_104ac44c = data_10052f98;
    data_104ac450 = data_10052f9c;
    data_104ac454 = 0x8004efu;
}

extern "C" bool fn_02207558(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02207564(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02207570(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220757c(void* p) { return false; }

extern "C" bool fn_02207584(void* p) { return true; }

extern "C" bool fn_0220758c(void* p) { return false; }

extern "C" void* fn_02207598(void*, void*) { return 0; }

extern "C" int fn_022075a0(const void*) { return 0; }

extern "C" bool fn_022075a8(void* p) { return true; }

extern "C" void* fn_022075b0(const void*) { return 0; }

extern "C" bool fn_022075b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022075cc(void*) {}

extern "C" void* fn_022075d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022075d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488af0, data_10488af4, data_10052f6c, Token,
                            data_10485ed4, data_10486d3c, data_10052f3c, Token, data_10485ed0,
                            data_10486d38, data_10052f2c);

extern "C" bool fn_022075e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
