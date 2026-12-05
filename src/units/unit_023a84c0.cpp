#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1009bf24;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023a8070(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1009bf24;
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

extern "C" void fn_023a8104(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023a8348(void* p) { return true; }

extern "C" unsigned data_104bfa54;

extern "C" float data_104bfa58;

extern "C" float data_104bfa5c;

extern "C" unsigned data_104bfa60;

extern "C" const float data_1009bf1c;

extern "C" const float data_1009bf20;

extern "C" void fn_023a84c0() {
    data_104bfa54 = 0;
    data_104bfa58 = data_1009bf1c;
    data_104bfa5c = data_1009bf20;
    data_104bfa60 = 0x8004efu;
}

extern "C" bool fn_023a8500(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a850c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a8518(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a8524(void* p) { return false; }

extern "C" bool fn_023a852c(void* p) { return false; }

extern "C" bool fn_023a853c(void* p) { return false; }

extern "C" bool fn_023a8544(void* p) { return false; }

extern "C" bool fn_023a854c(void* p) { return true; }

extern "C" void* fn_023a8558(void*, void*) { return 0; }

extern "C" int fn_023a8560(const void*) { return 0; }

extern "C" bool fn_023a8568(void* p) { return true; }

extern "C" void* fn_023a8570(const void*) { return 0; }

extern "C" bool fn_023a8578(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a858c(void*) {}

extern "C" void* fn_023a8590(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a874c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a534, data_1048a538, data_1009bef4, Token,
                            data_10485ed4, data_10486d3c, data_1009bee4, Token, data_10485ed0,
                            data_10486d38, data_1009bed4);

extern "C" bool fn_023a8754(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
