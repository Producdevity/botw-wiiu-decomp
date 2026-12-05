#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100b8528[];

extern "C" void* fn_0244b974(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b8528;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0244b9d8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0244ba2c(void*, void*) { return true; }

extern "C" void fn_030ea2cc(void*);

extern "C" void fn_030ea2e0(void*);

extern "C" int fn_033161a0(int);

extern "C" int fn_03316214(int);

extern "C" int data_1046d780;

extern "C" void fn_0244ba38(void* object) {
    int handle = data_1046d780;
    if (handle == 0) {
        fn_030ea2e0(object);
        return;
    }
    if (fn_033161a0(handle) == 0) {
        fn_03316214(handle);
        fn_030ea2cc(object);
    }
}

extern "C" void fn_0244bab8(void*) {}

extern "C" unsigned data_104c7e4c;

extern "C" float data_104c7e50;

extern "C" float data_104c7e54;

extern "C" unsigned data_104c7e58;

extern "C" const float data_100b8520;

extern "C" const float data_100b8524;

extern "C" void fn_0244bac0() {
    data_104c7e4c = 0;
    data_104c7e50 = data_100b8520;
    data_104c7e54 = data_100b8524;
    data_104c7e58 = 0x8004efu;
}

extern "C" bool fn_0244bb00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244bb0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244bb18(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244bb24(void*) { return false; }

extern "C" bool fn_0244bb2c(void*) { return false; }

extern "C" bool fn_0244bb34(void* p) { return true; }

extern "C" bool fn_0244bb3c(void* p) { return false; }

extern "C" bool fn_0244bb44(void* p) { return false; }

extern "C" bool fn_0244bb4c(void*) { return true; }

extern "C" void fn_0244bb54(void*) {}

extern "C" void* fn_0244bb58(void*, void*) { return 0; }

extern "C" int fn_0244bb60(const void*) { return 0; }

extern "C" bool fn_0244bb68(void*, void*, void*) { return true; }

extern "C" void* fn_0244bb70(const void*) { return 0; }

extern "C" bool fn_0244bb78(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0244bb8c(void*) {}

extern "C" void* fn_0244bb90(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244bb98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ae6c, data_1048ae70, data_100b8510, Token,
                            data_10485ed4, data_10486d3c, data_100b8500, Token, data_10485ed0,
                            data_10486d38, data_100b84f0);

extern "C" bool fn_0244bba0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
