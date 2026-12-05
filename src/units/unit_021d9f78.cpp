#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021d81a8(void* object, unsigned flags);

extern "C" void fn_021d9bf0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_021d81a8, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021d9458(void*, const void*);

extern "C" unsigned char data_10048880[];

extern "C" void* fn_021d9c44(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    fn_021d9458(storage, arg);
    *(const void**)((char*)storage + 12) = data_10048880;
    return storage;
}

extern "C" void fn_021d9ca8(void* object, unsigned flags) {
    teardown::destroy<fn_021d81a8, 0, 0>(object, flags);
}

extern "C" unsigned data_104aa314;

extern "C" float data_104aa318;

extern "C" float data_104aa31c;

extern "C" unsigned data_104aa320;

extern "C" const float data_10048878;

extern "C" const float data_1004887c;

extern "C" void fn_021d9f78() {
    data_104aa314 = 0;
    data_104aa318 = data_10048878;
    data_104aa31c = data_1004887c;
    data_104aa320 = 0x8004efu;
}

extern "C" bool fn_021d9fb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d9fc4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d9fd0(void*) { return false; }

extern "C" bool fn_021d9fd8(void*) { return false; }

extern "C" bool fn_021d9fe0(void* p) { return true; }

extern "C" bool fn_021d9fe8(void* p) { return false; }

extern "C" bool fn_021d9ff0(void* p) { return false; }

extern "C" bool fn_021d9ff8(void*) { return true; }

extern "C" void fn_021da000(void*) {}

extern "C" void* fn_021da004(void*, void*) { return 0; }

extern "C" int fn_021da00c(const void*) { return 0; }

extern "C" bool fn_021da014(void*, void*, void*) { return true; }

extern "C" void* fn_021da01c(const void*) { return 0; }

extern "C" bool fn_021da024(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021da038(void*) {}

extern "C" void* fn_021da03c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021da044(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104886dc, data_104886e0, data_10048830, Pointer,
                            data_104886d4, data_104886d8, data_10048820, Pointer, data_10488680,
                            data_1048867c, data_10048810, Token, data_10485ed4, data_10486d3c,
                            data_10048800, Token, data_10485ed0, data_10486d38, data_100487f0);

extern "C" bool fn_021da05c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
