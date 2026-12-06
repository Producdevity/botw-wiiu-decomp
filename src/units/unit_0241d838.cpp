#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0241d100(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0241d154(void* p) { return true; }

extern "C" unsigned char data_100afb24[];

extern "C" unsigned char data_100afb34[];

extern "C" unsigned char data_100afb40[];

extern "C" unsigned char data_100afb4c[];

extern "C" unsigned char data_100afb58[];

extern "C" unsigned char data_100afb68[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct TakeoffFromCeilLook {
    unsigned char unknown_0[16];
    void* params[6];
};

extern "C" void fn_0241d744(TakeoffFromCeilLook* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100afb24;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100afb34;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100afb40;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100afb4c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100afb58;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100afb68;
    }
    fn_030e9be0(self, &self->params[5], &key);
}

extern "C" bool fn_0241d88c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241d898(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0241d8a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0241d8b0(void* p) { return false; }

extern "C" bool fn_0241d8b8(void* p) { return false; }

extern "C" bool fn_0241d8c0(void* p) { return true; }

extern "C" bool fn_0241d8c8(void* p) { return false; }

extern "C" bool fn_0241d8d0(void* p) { return false; }

extern "C" bool fn_0241d8d8(void* p) { return true; }

extern "C" void* fn_0241d8e4(void*, void*) { return 0; }

extern "C" int fn_0241d8ec(const void*) { return 0; }

extern "C" bool fn_0241d8f4(void* p) { return true; }

extern "C" void* fn_0241d8fc(const void*) { return 0; }

extern "C" bool fn_0241d904(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241d918(void*) {}

extern "C" void* fn_0241d91c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0241d924(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ab98, data_1048ab94, data_100afaf0, Token,
                            data_10485ed4, data_10486d3c, data_100afae0, Token, data_10485ed0,
                            data_10486d38, data_100afad0);

extern "C" bool fn_0241d92c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
