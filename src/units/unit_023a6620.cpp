#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009b5d0[];

extern "C" void* fn_023a6540(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009b5d0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a65a4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a6614(void*, void*) { return true; }

extern "C" unsigned data_104bf894;

extern "C" float data_104bf898;

extern "C" float data_104bf89c;

extern "C" unsigned data_104bf8a0;

extern "C" const float data_1009b5c8;

extern "C" const float data_1009b5cc;

extern "C" void fn_023a6620() {
    data_104bf894 = 0;
    data_104bf898 = data_1009b5c8;
    data_104bf89c = data_1009b5cc;
    data_104bf8a0 = 0x8004efu;
}

extern "C" bool fn_023a6660(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a666c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a6678(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a6684(void*) { return false; }

extern "C" bool fn_023a668c(void*) { return false; }

extern "C" void fn_023a6698(void*) {}

extern "C" bool fn_023a669c(void* p) { return false; }

extern "C" bool fn_023a66a4(void* p) { return false; }

extern "C" bool fn_023a66ac(void*) { return true; }

extern "C" void fn_023a66b4(void*) {}

extern "C" void* fn_023a66b8(void*, void*) { return 0; }

extern "C" int fn_023a66c0(const void*) { return 0; }

extern "C" bool fn_023a66c8(void*, void*, void*) { return true; }

extern "C" void* fn_023a66d0(const void*) { return 0; }

extern "C" bool fn_023a66d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a66ec(void*) {}

extern "C" void* fn_023a66f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a66fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a4f4, data_1048a4f8, data_1009b5b8, Token,
                            data_10485ed4, data_10486d3c, data_1009b5a8, Token, data_10485ed0,
                            data_10486d38, data_1009b598);

extern "C" bool fn_023a6704(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
