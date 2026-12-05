#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1029bfb4[];

extern "C" void* fn_0326f1ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1029bfb4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0326f250(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0326f2a4(void*, void*) { return true; }

extern "C" unsigned data_1054c9e0;

extern "C" float data_1054c9e4;

extern "C" float data_1054c9e8;

extern "C" unsigned data_1054c9ec;

extern "C" const float data_1029bfac;

extern "C" const float data_1029bfb0;

extern "C" void fn_0326f364() {
    data_1054c9e0 = 0;
    data_1054c9e4 = data_1029bfac;
    data_1054c9e8 = data_1029bfb0;
    data_1054c9ec = 0x8004efu;
}

extern "C" bool fn_0326f3a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0326f3b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0326f3bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0326f3c8(void*) { return false; }

extern "C" bool fn_0326f3d0(void*) { return false; }

extern "C" bool fn_0326f3d8(void* p) { return true; }

extern "C" bool fn_0326f3e0(void* p) { return false; }

extern "C" bool fn_0326f3e8(void* p) { return false; }

extern "C" bool fn_0326f3f0(void*) { return true; }

extern "C" void fn_0326f3f8(void*) {}

extern "C" void* fn_0326f3fc(void*, void*) { return 0; }

extern "C" int fn_0326f404(const void*) { return 0; }

extern "C" bool fn_0326f40c(void*, void*, void*) { return true; }

extern "C" void* fn_0326f414(const void*) { return 0; }

extern "C" bool fn_0326f41c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0326f430(void*) {}

extern "C" void* fn_0326f434(const void*, unsigned int) { return 0; }

extern "C" bool fn_0326f43c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490148, data_10492940, data_1029bf7c, Token,
                            data_10485ed4, data_10486d3c, data_1029bf6c, Token, data_10485ed0,
                            data_10486d38, data_1029bf5c);

extern "C" bool fn_0326f444(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
