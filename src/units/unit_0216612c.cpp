#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003362c[];

extern "C" void* fn_02165fe8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1003362c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02166054(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021660a8(void*, void*) { return true; }

extern "C" void fn_021660b0(void* p) { *(int*)((char*)p + 16) = 0; }

extern "C" int fn_03078030(int);

extern "C" void fn_0307dd2c();

extern "C" void fn_030ea2cc(void*);

namespace {
struct StateCounterOwner {
    char unknown_0[16];
    int state;
};
} // namespace

extern "C" void fn_021660bc(void* object) {
    if (static_cast<StateCounterOwner*>(object)->state == 1) {
        if (fn_03078030(1) != 0) {
            fn_030ea2cc(object);
        }
    }
    if (static_cast<StateCounterOwner*>(object)->state == 0) {
        fn_0307dd2c();
        static_cast<StateCounterOwner*>(object)->state++;
    }
}

extern "C" void fn_02166124(void*) {}

extern "C" bool fn_02166340(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0216634c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02166358(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02166364(void*) { return false; }

extern "C" bool fn_0216636c(void*) { return false; }

extern "C" bool fn_02166374(void* p) { return true; }

extern "C" bool fn_0216637c(void* p) { return false; }

extern "C" bool fn_02166384(void* p) { return false; }

extern "C" bool fn_0216638c(void*) { return true; }

extern "C" void fn_02166394(void*) {}

extern "C" void* fn_02166398(void*, void*) { return 0; }

extern "C" int fn_021663a0(const void*) { return 0; }

extern "C" bool fn_021663a8(void*, void*, void*) { return true; }

extern "C" void* fn_021663b0(const void*) { return 0; }

extern "C" bool fn_021663b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021663cc(void*) {}

extern "C" void* fn_021663d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021663d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f74, data_10487f78, data_10033608, Token,
                            data_10485ed4, data_10486d3c, data_100335f8, Token, data_10485ed0,
                            data_10486d38, data_100335e8);

extern "C" bool fn_021663e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
