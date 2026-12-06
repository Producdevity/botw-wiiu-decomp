#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022be190(void* p) { return true; }

extern "C" unsigned char data_100741dc[];

extern "C" unsigned char data_100741e8[];

extern "C" unsigned char data_100741f8[];

extern "C" unsigned char data_10074208[];

extern "C" unsigned char data_10074218[];

extern "C" unsigned char data_100741d4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

struct JumpMove {
    unsigned char unknown_0[16];
    void* params[6];
};

extern "C" void fn_022bed08(JumpMove* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100741dc;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100741e8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100741f8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10074208;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10074218;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100741d4;
    }
    fn_030e9aa8(self, &self->params[5], &key);
}

extern "C" bool fn_022bee50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022bee5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022bee68(void* p) { return false; }

extern "C" bool fn_022bee70(void* p) { return false; }

extern "C" bool fn_022bee78(void* p) { return true; }

extern "C" bool fn_022bee80(void* p) { return false; }

extern "C" bool fn_022bee88(void* p) { return false; }

extern "C" bool fn_022bee90(void* p) { return true; }

extern "C" void* fn_022bee9c(void*, void*) { return 0; }

extern "C" int fn_022beea4(const void*) { return 0; }

extern "C" bool fn_022beeac(void* p) { return true; }

extern "C" void* fn_022beeb4(const void*) { return 0; }

extern "C" bool fn_022beebc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022beed0(void*) {}

extern "C" void* fn_022beed4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022beedc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104897f0, data_104897ec, data_1007419c, Token,
                            data_10485ed4, data_10486d3c, data_1007418c, Token, data_10485ed0,
                            data_10486d38, data_1007417c);

extern "C" bool fn_022beee4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
