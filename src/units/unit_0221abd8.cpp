#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10058208[];

extern "C" void* fn_0221aab4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10058208;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0221ab18(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0221abc0(void*, void*) { return true; }

extern "C" void fn_0221abd0(void*) {}

extern "C" unsigned data_104ad568;

extern "C" float data_104ad56c;

extern "C" float data_104ad570;

extern "C" unsigned data_104ad574;

extern "C" const float data_10058200;

extern "C" const float data_10058204;

extern "C" void fn_0221abd8() {
    data_104ad568 = 0;
    data_104ad56c = data_10058200;
    data_104ad570 = data_10058204;
    data_104ad574 = 0x8004efu;
}

extern "C" bool fn_0221ac18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221ac24(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221ac30(void*) { return false; }

extern "C" bool fn_0221ac38(void*) { return false; }

extern "C" bool fn_0221ac40(void* p) { return true; }

extern "C" bool fn_0221ac48(void* p) { return false; }

extern "C" bool fn_0221ac50(void* p) { return false; }

extern "C" bool fn_0221ac58(void*) { return true; }

extern "C" void fn_0221ac60(void*) {}

extern "C" void* fn_0221ac64(void*, void*) { return 0; }

extern "C" int fn_0221ac6c(const void*) { return 0; }

extern "C" bool fn_0221ac74(void*, void*, void*) { return true; }

extern "C" void* fn_0221ac7c(const void*) { return 0; }

extern "C" bool fn_0221ac84(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221ac98(void*) {}

extern "C" void* fn_0221ac9c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221aca4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488d38, data_10488d3c, data_100581f0, Token,
                            data_10485ed4, data_10486d3c, data_100581e0, Token, data_10485ed0,
                            data_10486d38, data_100581d0);

extern "C" bool fn_0221acac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
