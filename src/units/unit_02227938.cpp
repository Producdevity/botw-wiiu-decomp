#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02226e7c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02226ed0(void* p) { return true; }

extern "C" unsigned char data_1005b270[];

extern "C" unsigned char data_1005b298[];

extern "C" unsigned char data_1005b2a4[];

extern "C" unsigned char data_1005b2b4[];

extern "C" unsigned char data_1005b278[];

extern "C" unsigned char data_1005b284[];

extern "C" unsigned char data_1005b2c4[];

extern "C" unsigned char data_1005b2d4[];

extern "C" unsigned char data_1005b2e4[];

extern "C" unsigned char data_1005b2f4[];

extern "C" unsigned char data_1005b30c[];

extern "C" unsigned char data_1005b31c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct ForkTurn {
    unsigned char unknown_0[16];
    void* params[12];
};

extern "C" void fn_022275cc(ForkTurn* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1005b270;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b298;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b2a4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b2b4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b278;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b284;
    }
    if (true) {
        fn_030e9be0(self, &self->params[5], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b2c4;
    }
    if (true) {
        fn_030e9d18(self, &self->params[6], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b2d4;
    }
    if (true) {
        fn_030e9d18(self, &self->params[7], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b2e4;
    }
    if (true) {
        fn_030e9d18(self, &self->params[8], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b2f4;
    }
    if (true) {
        fn_030e9d18(self, &self->params[9], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b30c;
    }
    if (true) {
        fn_030e9d18(self, &self->params[10], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b31c;
    }
    fn_030e9d18(self, &self->params[11], &key);
}

extern "C" bool fn_022279ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022279b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022279c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022279d0(void* p) { return false; }

extern "C" bool fn_022279d8(void* p) { return false; }

extern "C" bool fn_022279e0(void* p) { return true; }

extern "C" bool fn_022279e8(void* p) { return false; }

extern "C" bool fn_022279f0(void* p) { return false; }

extern "C" bool fn_022279f8(void* p) { return true; }

extern "C" void* fn_02227a04(void*, void*) { return 0; }

extern "C" int fn_02227a0c(const void*) { return 0; }

extern "C" bool fn_02227a14(void* p) { return true; }

extern "C" void* fn_02227a1c(const void*) { return 0; }

extern "C" bool fn_02227a24(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02227a38(void*) {}

extern "C" void* fn_02227a3c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02227a44(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487e58, data_10487e5c, data_1005b24c, Token,
                            data_10485ed4, data_10486d3c, data_1005b23c, Token, data_10485ed0,
                            data_10486d38, data_1005b22c);

extern "C" bool fn_02227a4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
