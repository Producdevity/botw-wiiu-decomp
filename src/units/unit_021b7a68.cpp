#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100413e0[];

extern "C" void* fn_021b7970(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100413e0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021b79d4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021b7a5c(void*, void*) { return true; }

extern "C" unsigned data_104a9494;

extern "C" float data_104a9498;

extern "C" float data_104a949c;

extern "C" unsigned data_104a94a0;

extern "C" const float data_100413d8;

extern "C" const float data_100413dc;

extern "C" void fn_021b7a68() {
    data_104a9494 = 0;
    data_104a9498 = data_100413d8;
    data_104a949c = data_100413dc;
    data_104a94a0 = 0x8004efu;
}

extern "C" bool fn_021b7aa8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021b7ab4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021b7ac0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021b7acc(void*) { return false; }

extern "C" bool fn_021b7ad4(void*) { return false; }

extern "C" void fn_021b7ae0(void*) {}

extern "C" bool fn_021b7ae4(void* p) { return false; }

extern "C" bool fn_021b7aec(void* p) { return false; }

extern "C" bool fn_021b7af4(void*) { return true; }

extern "C" void fn_021b7afc(void*) {}

extern "C" void* fn_021b7b00(void*, void*) { return 0; }

extern "C" int fn_021b7b08(const void*) { return 0; }

extern "C" bool fn_021b7b10(void*, void*, void*) { return true; }

extern "C" void* fn_021b7b18(const void*) { return 0; }

extern "C" bool fn_021b7b20(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021b7b34(void*) {}

extern "C" void* fn_021b7b38(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b7b44(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048849c, data_104884a0, data_100413c8, Token,
                            data_10485ed4, data_10486d3c, data_100413b8, Token, data_10485ed0,
                            data_10486d38, data_100413a8);

extern "C" bool fn_021b7b4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
