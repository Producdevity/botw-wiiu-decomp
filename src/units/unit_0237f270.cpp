#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10093f4c[];

extern "C" const float data_10093ef4;

extern "C" void* fn_0237ecdc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10093f4c;
    {
        char* m1 = (char*)storage + 16;
        if (!m1)
            m1 = (char*)fn_0308e578(16);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 32;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_10093ef4;
            *(float*)(m2 + 4) = data_10093ef4;
            *(float*)(m2 + 8) = data_10093ef4;
        }
    }
    *(unsigned char*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0237ed9c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0237edf0(void* p) { return true; }

extern "C" unsigned char data_10093f28[];

extern "C" unsigned char data_10093f34[];

extern "C" unsigned char data_10093f04[];

extern "C" unsigned char data_10093f10[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct RemainsWaterChaseBulletFall {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_0237f0e8(RemainsWaterChaseBulletFall* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10093f28;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10093f34;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10093f04;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10093f10;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" bool fn_0237f2c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0237f2d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0237f2dc(void* p) { return false; }

extern "C" bool fn_0237f2e4(void* p) { return false; }

extern "C" bool fn_0237f2ec(void* p) { return true; }

extern "C" bool fn_0237f2f4(void* p) { return false; }

extern "C" bool fn_0237f2fc(void* p) { return false; }

extern "C" bool fn_0237f304(void* p) { return true; }

extern "C" void* fn_0237f310(void*, void*) { return 0; }

extern "C" int fn_0237f318(const void*) { return 0; }

extern "C" bool fn_0237f320(void* p) { return true; }

extern "C" void* fn_0237f328(const void*) { return 0; }

extern "C" bool fn_0237f330(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0237f344(void*) {}

extern "C" void* fn_0237f348(const void*, unsigned int) { return 0; }

extern "C" bool fn_0237f350(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a298, data_1048a29c, data_10093ee4, Token,
                            data_10485ed4, data_10486d3c, data_10093ed4, Token, data_10485ed0,
                            data_10486d38, data_10093ec4);

extern "C" bool fn_0237f358(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
