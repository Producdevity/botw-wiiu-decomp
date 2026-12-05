#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003de88[];

extern "C" void* fn_021a3e88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003de88;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021a3eec(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" int fn_021a3f40(void* self) {
    char* obj = *(char**)self;
    *(unsigned int*)(obj + 868) &= ~0x20u;
    return 1;
}

extern "C" bool fn_021a3f58(void*, void*) { return true; }

extern "C" unsigned data_104a8018;

extern "C" float data_104a801c;

extern "C" float data_104a8020;

extern "C" unsigned data_104a8024;

extern "C" const float data_1003de80;

extern "C" const float data_1003de84;

extern "C" void fn_021a3f64() {
    data_104a8018 = 0;
    data_104a801c = data_1003de80;
    data_104a8020 = data_1003de84;
    data_104a8024 = 0x8004efu;
}

extern "C" bool fn_021a3fa4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a3fb0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a3fbc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a3fc8(void*) { return false; }

extern "C" bool fn_021a3fd0(void*) { return false; }

extern "C" void fn_021a3fdc(void*) {}

extern "C" bool fn_021a3fe0(void* p) { return false; }

extern "C" bool fn_021a3fe8(void* p) { return false; }

extern "C" bool fn_021a3ff0(void*) { return true; }

extern "C" void fn_021a3ff8(void*) {}

extern "C" void* fn_021a3ffc(void*, void*) { return 0; }

extern "C" int fn_021a4004(const void*) { return 0; }

extern "C" bool fn_021a400c(void*, void*, void*) { return true; }

extern "C" void* fn_021a4014(const void*) { return 0; }

extern "C" bool fn_021a401c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a4030(void*) {}

extern "C" void* fn_021a4034(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a4040(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488378, data_1048837c, data_1003de70, Token,
                            data_10485ed4, data_10486d3c, data_1003de60, Token, data_10485ed0,
                            data_10486d38, data_1003de50);

extern "C" bool fn_021a4048(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
