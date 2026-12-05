#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02409810(void*, const void*);

extern "C" unsigned char data_100abe2c[];

extern "C" const float data_100abdc0;

extern "C" void* fn_02408ce8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(260);
        if (!storage)
            return storage;
    }
    fn_02409810(storage, arg);
    *(const void**)((char*)storage + 12) = data_100abe2c;
    {
        char* m1 = (char*)storage + 232;
        if (!m1)
            m1 = (char*)fn_0308e578(12);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 244;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_100abdc0;
            *(float*)(m2 + 4) = data_100abdc0;
            *(float*)(m2 + 8) = data_100abdc0;
        }
    }
    *(unsigned char*)((char*)storage + 256) = 0;
    return storage;
}

extern "C" void fn_024099a0(void* object, unsigned flags);

extern "C" void fn_02408da4(void* object, unsigned flags) {
    teardown::destroy<fn_024099a0, 0, 0>(object, flags);
}

extern "C" bool fn_02409630(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0240963c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02409648(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02409654(void* p) { return false; }

extern "C" bool fn_0240965c(void* p) { return false; }

extern "C" bool fn_02409664(void* p) { return true; }

extern "C" bool fn_0240966c(void* p) { return false; }

extern "C" bool fn_02409674(void* p) { return false; }

extern "C" bool fn_0240967c(void* p) { return true; }

extern "C" void* fn_02409688(void*, void*) { return 0; }

extern "C" int fn_02409690(const void*) { return 0; }

extern "C" bool fn_02409698(void* p) { return true; }

extern "C" void* fn_024096a0(const void*) { return 0; }

extern "C" bool fn_024096a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024096bc(void*) {}

extern "C" void* fn_024096c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_024096c8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048aa50, data_1048aa54, data_100abd60, Pointer,
                            data_1048aa48, data_1048aa4c, data_100abd50, Pointer, data_104879ac,
                            data_104879a8, data_100abd40, Token, data_10485ed4, data_10486d3c,
                            data_100abd30, Token, data_10485ed0, data_10486d38, data_100abd20);

extern "C" bool fn_024096d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
