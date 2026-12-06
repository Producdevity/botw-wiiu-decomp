#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022ee518(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022ee56c(void* p) { return true; }

extern "C" unsigned char data_1007b344[];

extern "C" unsigned char data_1007b338[];

extern "C" unsigned char data_1007b354[];

extern "C" unsigned char data_1007b360[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct LynelRodeo {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_022ee7ac(LynelRodeo* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1007b344;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1007b338;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1007b354;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1007b360;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" bool fn_022ee8b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ee8c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ee8cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ee8d8(void* p) { return false; }

extern "C" bool fn_022ee8e0(void* p) { return false; }

extern "C" bool fn_022ee8e8(void* p) { return true; }

extern "C" bool fn_022ee8f0(void* p) { return false; }

extern "C" bool fn_022ee8f8(void* p) { return false; }

extern "C" bool fn_022ee900(void* p) { return true; }

extern "C" void* fn_022ee90c(void*, void*) { return 0; }

extern "C" int fn_022ee914(const void*) { return 0; }

extern "C" bool fn_022ee91c(void* p) { return true; }

extern "C" void* fn_022ee924(const void*) { return 0; }

extern "C" bool fn_022ee92c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ee940(void*) {}

extern "C" void* fn_022ee944(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ee94c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489a10, data_10489a14, data_1007b320, Token,
                            data_10485ed4, data_10486d3c, data_1007b310, Token, data_10485ed0,
                            data_10486d38, data_1007b300);

extern "C" bool fn_022ee954(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
