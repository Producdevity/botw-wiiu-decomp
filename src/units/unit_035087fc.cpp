#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_102d2e18;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03508374(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102d2e18;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03508408(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03508684(void* p) { return true; }

extern "C" unsigned data_10555a18;

extern "C" float data_10555a1c;

extern "C" float data_10555a20;

extern "C" unsigned data_10555a24;

extern "C" const float data_102d2e10;

extern "C" const float data_102d2e14;

extern "C" void fn_035087fc() {
    data_10555a18 = 0;
    data_10555a1c = data_102d2e10;
    data_10555a20 = data_102d2e14;
    data_10555a24 = 0x8004efu;
}

extern "C" bool fn_0350883c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03508848(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03508854(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03508860(void* p) { return false; }

extern "C" bool fn_03508868(void* p) { return false; }

extern "C" bool fn_03508878(void* p) { return false; }

extern "C" bool fn_03508880(void* p) { return false; }

extern "C" bool fn_03508888(void* p) { return true; }

extern "C" void* fn_03508894(void*, void*) { return 0; }

extern "C" int fn_0350889c(const void*) { return 0; }

extern "C" bool fn_035088a4(void* p) { return true; }

extern "C" void* fn_035088ac(const void*) { return 0; }

extern "C" bool fn_035088b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_035088c8(void*) {}

extern "C" void* fn_035088cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_03508a88(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104900f4, data_10494084, data_102d2dd4, Token,
                            data_10485ed4, data_10486d3c, data_102d2dc4, Token, data_10485ed0,
                            data_10486d38, data_102d2db4);

extern "C" bool fn_03508a90(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
