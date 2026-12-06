#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02210e70(void* p) { return false; }

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_02210f58(void* object, unsigned flags) {
    teardown::destroy<fn_0221d998, 0, 0>(object, flags);
}

extern "C" void fn_0221da14(void*);

extern "C" void fn_0221da90(void*);

extern "C" void fn_02b33194(int*);

extern "C" const float data_10055480;

extern "C" void fn_02211144(char* self) {
    fn_0221da14(self);
    if (*(float*)(self + 0x30) < data_10055480) {
        fn_0221da90(self);
        return;
    }
    fn_02b33194((int*)(self + 0x28));
}

extern "C" unsigned char data_10055498[];

extern "C" unsigned char data_100554a4[];

extern "C" unsigned char data_10055490[];

extern "C" unsigned char data_100554b4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0221da1c(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct ForkLodNoCountTimer {
    unsigned char unknown_0[24];
    void* params[4];
};

extern "C" void fn_022111ac(ForkLodNoCountTimer* self) {
    SafeString key;
    const SafeString* k = &key;
    fn_0221da1c(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_10055498;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100554a4;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10055490;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100554b4;
    }
    fn_030e9d18(self, &self->params[3], k);
}

extern "C" unsigned data_104accb8;

extern "C" float data_104accbc;

extern "C" float data_104accc0;

extern "C" unsigned data_104accc4;

extern "C" const float data_100554c0;

extern "C" const float data_100554c4;

extern "C" void fn_02211268() {
    data_104accb8 = 0;
    data_104accbc = data_100554c0;
    data_104accc0 = data_100554c4;
    data_104accc4 = 0x8004efu;
}

extern "C" bool fn_022112a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022112b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022112c0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022112cc(void* p) { return false; }

extern "C" bool fn_022112d4(void* p) { return false; }

extern "C" bool fn_022112dc(void* p) { return true; }

extern "C" bool fn_022112e4(void* p) { return false; }

extern "C" bool fn_022112ec(void* p) { return false; }

extern "C" bool fn_022112f4(void* p) { return true; }

extern "C" void* fn_02211300(void*, void*) { return 0; }

extern "C" int fn_02211308(const void*) { return 0; }

extern "C" bool fn_02211310(void* p) { return true; }

extern "C" void* fn_02211318(const void*) { return 0; }

extern "C" bool fn_02211320(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02211334(void*) {}

extern "C" void* fn_02211338(const void*, unsigned int) { return 0; }

extern "C" bool fn_02211340(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488be8, data_10488bec, data_10055470, Pointer,
                            data_10487c80, data_10487c84, data_10055460, Pointer, data_10485ed4,
                            data_10486d3c, data_10055450, Pointer, data_10485ed0, data_10486d38,
                            data_10055440);

extern "C" bool fn_02211348(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
