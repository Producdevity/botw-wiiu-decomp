#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10053d88;

extern "C" void* fn_022091d8(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0220be00(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_022091d8(storage, arg);
    *(const void**)((char*)storage + 12) = &data_10053d88;
    void* member = (char*)storage + 44;
    if (!member) {
        member = fn_0308e578(4);
        if (!member)
            return storage;
    }
    {
        *(unsigned*)((char*)member + 0) = 0;
    }
    return storage;
}

extern "C" void fn_0220926c(void* object, unsigned flags);

extern "C" void fn_0220be84(void* object, unsigned flags) {
    teardown::destroy<fn_0220926c, 0, 0>(object, flags);
}

extern "C" unsigned data_104ac8d0;

extern "C" float data_104ac8d4;

extern "C" float data_104ac8d8;

extern "C" unsigned data_104ac8dc;

extern "C" const float data_10053d80;

extern "C" const float data_10053d84;

extern "C" void fn_0220bfa4() {
    data_104ac8d0 = 0;
    data_104ac8d4 = data_10053d80;
    data_104ac8d8 = data_10053d84;
    data_104ac8dc = 0x8004efu;
}

extern "C" bool fn_0220bfe4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220bff0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0220bffc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220c008(void* p) { return false; }

extern "C" bool fn_0220c010(void* p) { return false; }

extern "C" bool fn_0220c018(void* p) { return true; }

extern "C" bool fn_0220c020(void* p) { return false; }

extern "C" bool fn_0220c028(void* p) { return false; }

extern "C" bool fn_0220c030(void* p) { return true; }

extern "C" void* fn_0220c03c(void*, void*) { return 0; }

extern "C" int fn_0220c044(const void*) { return 0; }

extern "C" bool fn_0220c04c(void* p) { return true; }

extern "C" void* fn_0220c054(const void*) { return 0; }

extern "C" bool fn_0220c05c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220c070(void*) {}

extern "C" void* fn_0220c074(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220c07c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488b48, data_10488b4c, data_10053d60, Pointer,
                            data_10488b30, data_10488b34, data_10053d50, Pointer, data_10487c80,
                            data_10487c84, data_10053d30, Token, data_10485ed4, data_10486d3c,
                            data_10053d20, Token, data_10485ed0, data_10486d38, data_10053d10);

extern "C" bool fn_0220c084(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
