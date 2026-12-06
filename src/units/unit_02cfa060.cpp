#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cf9d68(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cf9dbc(const unsigned char*) { return false; }

extern "C" void fn_02d6b514(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" float data_101dd848;

namespace {
struct Inner {
    char unknown_0[0x260];
    float value;
};
} // namespace

extern "C" void fn_02cf9f54(void** handle) {
    fn_02d6b514(*handle);
    if (!(((Inner*)*handle)->value > data_101dd848)) {
        fn_030ea2cc(handle);
    }
}

extern "C" unsigned char data_101dd864[];

extern "C" unsigned char data_101dd870[];

extern "C" unsigned char data_101dd84c[];

extern "C" unsigned char data_101dd87c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct PlayerWaterFallJump {
    unsigned char unknown_0[20];
    void* params[4];
};

extern "C" void fn_02cf9fac(PlayerWaterFallJump* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_101dd864;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101dd870;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101dd84c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101dd87c;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" bool fn_02cfa288(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cfa294(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cfa2a0(void* p) { return false; }

extern "C" bool fn_02cfa2a8(void* p) { return false; }

extern "C" bool fn_02cfa2b0(void* p) { return true; }

extern "C" bool fn_02cfa2b8(void* p) { return true; }

extern "C" bool fn_02cfa2c0(void* p) { return false; }

extern "C" bool fn_02cfa2c8(void* p) { return false; }

extern "C" bool fn_02cfa2d0(void* p) { return true; }

extern "C" void* fn_02cfa2dc(void*, void*) { return 0; }

extern "C" int fn_02cfa2e4(const void*) { return 0; }

extern "C" bool fn_02cfa2ec(void* p) { return true; }

extern "C" void* fn_02cfa2f4(const void*) { return 0; }

extern "C" bool fn_02cfa2fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cfa310(void*) {}

extern "C" void* fn_02cfa314(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cfa31c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900d0, data_10491174, data_101dd820, Pointer,
                            data_1048999c, data_104899a0, data_101dd810, Pointer, data_10487130,
                            data_10487158, data_101dd800, Token, data_10485ed4, data_10486d3c,
                            data_101dd7f0, Token, data_10485ed0, data_10486d38, data_101dd7e0);

extern "C" bool fn_02cfa324(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
