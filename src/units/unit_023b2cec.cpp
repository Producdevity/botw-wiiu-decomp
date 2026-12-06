#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009df30[];

extern "C" const float data_1009de0c;

extern "C" void* fn_023b1d24(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009df30;
    {
        char* m1 = (char*)storage + 16;
        if (!m1)
            m1 = (char*)fn_0308e578(24);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
            *(unsigned*)(m1 + 16) = 0;
            *(unsigned*)(m1 + 20) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 40;
        if (!m2)
            m2 = (char*)fn_0308e578(16);
        if (m2) {
            *(unsigned*)(m2) = 0;
            *(unsigned*)(m2 + 4) = 0;
            *(unsigned*)(m2 + 8) = 0;
            *(unsigned*)(m2 + 12) = 0;
        }
    }
    *(float*)((char*)storage + 56) = data_1009de0c;
    *(float*)((char*)storage + 60) = data_1009de0c;
    *(float*)((char*)storage + 64) = data_1009de0c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023b1df8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023b1e4c(void* p) { return true; }

extern "C" unsigned char data_1009df00[];

extern "C" unsigned char data_1009df14[];

extern "C" unsigned char data_1009dedc[];

extern "C" unsigned char data_1009decc[];

extern "C" unsigned char data_1009def0[];

extern "C" unsigned char data_1009dec4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct ShootingStartFlying {
    unsigned char unknown_0[16];
    void* params[6];
};

extern "C" void fn_023b2bf8(ShootingStartFlying* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1009df00;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009df14;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009dedc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009decc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009def0;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009dec4;
    }
    fn_030e9be0(self, &self->params[5], &key);
}

extern "C" bool fn_023b2d40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b2d4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b2d58(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023b2d64(void* p) { return false; }

extern "C" bool fn_023b2d6c(void* p) { return false; }

extern "C" bool fn_023b2d74(void* p) { return true; }

extern "C" bool fn_023b2d7c(void* p) { return false; }

extern "C" bool fn_023b2d84(void* p) { return false; }

extern "C" bool fn_023b2d8c(void* p) { return true; }

extern "C" void* fn_023b2d98(void*, void*) { return 0; }

extern "C" int fn_023b2da0(const void*) { return 0; }

extern "C" bool fn_023b2da8(void* p) { return true; }

extern "C" void* fn_023b2db0(const void*) { return 0; }

extern "C" bool fn_023b2db8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b2dcc(void*) {}

extern "C" void* fn_023b2dd0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b2dd8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a5f0, data_1048a5ec, data_1009de30, Token,
                            data_10485ed4, data_10486d3c, data_1009de20, Token, data_10485ed0,
                            data_10486d38, data_1009de10);

extern "C" bool fn_023b2de0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
