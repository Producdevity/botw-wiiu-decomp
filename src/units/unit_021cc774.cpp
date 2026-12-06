#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" void fn_0362a47c(void*, int);

namespace {
struct TwoBlockOwner {
    char unknown_0[0x4];
    char block_4[0x1C];
    char block_20[1];
};
} // namespace

extern "C" void fn_021cbc8c(void* object, int flags) {
    if (object != 0) {
        fn_0362a47c(static_cast<TwoBlockOwner*>(object)->block_20, 2);
        fn_030eb73c(static_cast<TwoBlockOwner*>(object)->block_4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned char data_10045308[];

extern "C" unsigned char data_10045300[];

extern "C" unsigned char data_10045314[];

extern "C" unsigned char data_10045320[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct ExpandSensor {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_021cc6c0(ExpandSensor* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10045308;
    if (true) {
        fn_030e9b44(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10045300;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10045314;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10045320;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" bool fn_021cc7e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021cc7f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021cc800(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021cc80c(void* p) { return false; }

extern "C" bool fn_021cc814(void* p) { return false; }

extern "C" bool fn_021cc81c(void* p) { return true; }

extern "C" bool fn_021cc824(void* p) { return false; }

extern "C" bool fn_021cc82c(void* p) { return false; }

extern "C" bool fn_021cc834(void* p) { return true; }

extern "C" void* fn_021cc840(void*, void*) { return 0; }

extern "C" int fn_021cc848(const void*) { return 0; }

extern "C" bool fn_021cc850(void* p) { return true; }

extern "C" void* fn_021cc858(const void*) { return 0; }

extern "C" bool fn_021cc860(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021cc874(void*) {}

extern "C" void* fn_021cc878(const void*, unsigned int) { return 0; }

extern "C" bool fn_021cc880(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104885f0, data_104885f4, data_1004528c, Token,
                            data_10485ed4, data_10486d3c, data_1004527c, Token, data_10485ed0,
                            data_10486d38, data_1004526c);

extern "C" bool fn_021cc888(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
