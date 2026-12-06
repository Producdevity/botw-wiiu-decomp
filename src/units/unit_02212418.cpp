#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022120f0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02212144(void* p) { return true; }

extern "C" unsigned char data_10055930[];

extern "C" unsigned char data_1005593c[];

extern "C" unsigned char data_10055914[];

extern "C" unsigned char data_10055948[];

extern "C" unsigned char data_10055924[];

extern "C" unsigned char data_1005591c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

struct ForkLynelDrawWeapon {
    unsigned char unknown_0[16];
    void* params[6];
};

extern "C" void fn_02212324(ForkLynelDrawWeapon* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10055930;
    if (true) {
        fn_030e9b44(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005593c;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10055914;
    }
    if (true) {
        fn_030e9b44(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10055948;
    }
    if (true) {
        fn_030e9b44(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10055924;
    }
    if (true) {
        fn_030e9b44(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005591c;
    }
    fn_030e9aa8(self, &self->params[5], &key);
}

extern "C" bool fn_02212640(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221264c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02212658(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02212664(void* p) { return false; }

extern "C" bool fn_0221266c(void* p) { return false; }

extern "C" bool fn_02212674(void* p) { return true; }

extern "C" bool fn_0221267c(void* p) { return false; }

extern "C" bool fn_02212684(void* p) { return false; }

extern "C" bool fn_0221268c(void* p) { return true; }

extern "C" void* fn_02212698(void*, void*) { return 0; }

extern "C" int fn_022126a0(const void*) { return 0; }

extern "C" bool fn_022126a8(void* p) { return true; }

extern "C" void* fn_022126b0(const void*) { return 0; }

extern "C" bool fn_022126b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022126cc(void*) {}

extern "C" void* fn_022126d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022126d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488c08, data_10488c0c, data_10055900, Token,
                            data_10485ed4, data_10486d3c, data_100558f0, Token, data_10485ed0,
                            data_10486d38, data_100558e0);

extern "C" bool fn_022126e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
