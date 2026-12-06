#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c6e6a0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c6e6f4(void* p) { return *((unsigned char*)p + 16); }

extern "C" unsigned char data_101ca620[];

extern "C" unsigned char data_101ca62c[];

extern "C" unsigned char data_101ca5d8[];

extern "C" unsigned char data_101ca5f0[];

extern "C" unsigned char data_101ca608[];

extern "C" unsigned char data_101ca5bc[];

extern "C" unsigned char data_101ca640[];

extern "C" unsigned char data_101ca5a4[];

extern "C" unsigned char data_101ca65c[];

extern "C" unsigned char data_101ca668[];

extern "C" unsigned char data_101ca678[];

extern "C" unsigned char data_101ca688[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

struct PlayerCutHorseJump {
    unsigned char unknown_0[20];
    void* params[12];
};

extern "C" void fn_02c6f0dc(PlayerCutHorseJump* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_101ca620;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ca62c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ca5d8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ca5f0;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ca608;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ca5bc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[5], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ca640;
    }
    if (true) {
        fn_030e9be0(self, &self->params[6], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ca5a4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[7], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ca65c;
    }
    if (true) {
        fn_030e9b44(self, &self->params[8], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ca668;
    }
    if (true) {
        fn_030e9be0(self, &self->params[9], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ca678;
    }
    if (true) {
        fn_030e9be0(self, &self->params[10], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ca688;
    }
    fn_030e9be0(self, &self->params[11], &key);
}

extern "C" bool fn_02c6f4b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c6f4c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c6f4d0(void* p) { return false; }

extern "C" bool fn_02c6f4d8(void* p) { return false; }

extern "C" bool fn_02c6f4e0(void* p) { return true; }

extern "C" bool fn_02c6f4e8(void* p) { return true; }

extern "C" bool fn_02c6f4f0(void* p) { return false; }

extern "C" bool fn_02c6f4f8(void* p) { return false; }

extern "C" bool fn_02c6f500(void* p) { return true; }

extern "C" void* fn_02c6f50c(void*, void*) { return 0; }

extern "C" int fn_02c6f514(const void*) { return 0; }

extern "C" bool fn_02c6f51c(void* p) { return true; }

extern "C" void* fn_02c6f524(const void*) { return 0; }

extern "C" bool fn_02c6f52c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c6f540(void*) {}

extern "C" void* fn_02c6f544(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c6f54c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe94, data_10490f08, data_101ca540, Pointer,
                            data_1048999c, data_104899a0, data_101ca530, Pointer, data_10487130,
                            data_10487158, data_101ca4f0, Token, data_10485ed4, data_10486d3c,
                            data_101ca4e0, Token, data_10485ed0, data_10486d38, data_101ca4d0);

extern "C" bool fn_02c6f554(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
