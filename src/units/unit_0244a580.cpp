#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100b7d64[];

extern "C" void* fn_0244a220(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b7d64;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0244a284(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0244a2d8(void*, void*) { return true; }

extern "C" void fn_0244a2e8(void*) {}

extern "C" bool fn_0244a2f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244a2fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244a308(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244a314(void*) { return false; }

extern "C" bool fn_0244a31c(void*) { return false; }

extern "C" bool fn_0244a324(void* p) { return true; }

extern "C" bool fn_0244a32c(void* p) { return false; }

extern "C" bool fn_0244a334(void* p) { return false; }

extern "C" bool fn_0244a33c(void*) { return true; }

extern "C" void fn_0244a344(void*) {}

extern "C" void* fn_0244a348(void*, void*) { return 0; }

extern "C" int fn_0244a350(const void*) { return 0; }

extern "C" bool fn_0244a358(void*, void*, void*) { return true; }

extern "C" void* fn_0244a360(const void*) { return 0; }

extern "C" bool fn_0244a368(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0244a37c(void*) {}

extern "C" void* fn_0244a380(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244a388(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ae3c, data_1048ae40, data_100b7d54, Token,
                            data_10485ed4, data_10486d3c, data_100b7d44, Token, data_10485ed0,
                            data_10486d38, data_100b7d34);

extern "C" bool fn_0244a390(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned char data_100b7e9c[];

extern "C" void* fn_0244a44c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b7e9c;
    return storage;
}

extern "C" void fn_0244a4b0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0244a504(void*, void*) { return true; }

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_035fd78c(int);

extern "C" int fn_035fdcac(int);

extern "C" int data_1047b054;

extern "C" void fn_0244a510(void* object) {
    int handle = data_1047b054;
    if (handle != 0 && fn_035fd78c(handle) != 0 && fn_035fdcac(handle) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" void fn_0244a578(void*) {}

extern "C" unsigned data_104c7ba4;

extern "C" float data_104c7ba8;

extern "C" float data_104c7bac;

extern "C" unsigned data_104c7bb0;

extern "C" const float data_100b7e94;

extern "C" const float data_100b7e98;

extern "C" void fn_0244a580() {
    data_104c7ba4 = 0;
    data_104c7ba8 = data_100b7e94;
    data_104c7bac = data_100b7e98;
    data_104c7bb0 = 0x8004efu;
}

extern "C" bool fn_0244a5c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244a5cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244a5d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244a5e4(void*) { return false; }

extern "C" bool fn_0244a5ec(void*) { return false; }

extern "C" bool fn_0244a5f4(void* p) { return true; }

extern "C" bool fn_0244a5fc(void* p) { return false; }

extern "C" bool fn_0244a604(void* p) { return false; }

extern "C" bool fn_0244a60c(void*) { return true; }

extern "C" void fn_0244a614(void*) {}

extern "C" void* fn_0244a618(void*, void*) { return 0; }

extern "C" int fn_0244a620(const void*) { return 0; }

extern "C" bool fn_0244a628(void*, void*, void*) { return true; }

extern "C" void* fn_0244a630(const void*) { return 0; }

extern "C" bool fn_0244a638(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0244a64c(void*) {}

extern "C" void* fn_0244a650(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244a658(void*, const void*) { return true; }
