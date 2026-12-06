#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020ed12c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020ed180(void* p) { return true; }

extern "C" unsigned char data_1001da80[];

extern "C" unsigned char data_1001da90[];

extern "C" unsigned char data_1001da68[];

extern "C" unsigned char data_1001da60[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

struct Fn020ed640Self {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_020ed640(Fn020ed640Self* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1001da80;
    if (true) {
        fn_030e9d18(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001da90;
    }
    if (true) {
        fn_030e9d18(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001da68;
    }
    if (true) {
        fn_030e9d18(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001da60;
    }
    fn_030e9aa8(self, &self->params[3], &key);
}

extern "C" bool fn_020ed91c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020ed928(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020ed934(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020ed940(void* p) { return false; }

extern "C" bool fn_020ed948(void* p) { return false; }

extern "C" bool fn_020ed950(void* p) { return true; }

extern "C" bool fn_020ed958(void* p) { return false; }

extern "C" bool fn_020ed960(void* p) { return false; }

extern "C" bool fn_020ed968(void* p) { return true; }

extern "C" void* fn_020ed974(void*, void*) { return 0; }

extern "C" int fn_020ed97c(const void*) { return 0; }

extern "C" bool fn_020ed984(void* p) { return true; }

extern "C" void* fn_020ed98c(const void*) { return 0; }

extern "C" bool fn_020ed994(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020ed9a8(void*) {}

extern "C" void* fn_020ed9ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_020ed9b4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487700, data_10487704, data_1001da00, Token,
                            data_10485ed4, data_10486d3c, data_1001d9f0, Token, data_10485ed0,
                            data_10486d38, data_1001d9e0);

extern "C" bool fn_020ed9bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
