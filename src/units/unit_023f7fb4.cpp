#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100a8ea0[];

extern "C" void* fn_023f7e34(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100a8ea0;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023f7ea0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023f7ef4(void*, void*) { return true; }

extern "C" void fn_023f7efc(void* p) { *((unsigned char*)p + 16) = 0; }

extern "C" void fn_023f7fac(void*) {}

extern "C" bool fn_023f81c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023f81d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023f81e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023f81ec(void*) { return false; }

extern "C" bool fn_023f81f4(void*) { return false; }

extern "C" bool fn_023f81fc(void* p) { return true; }

extern "C" bool fn_023f8204(void* p) { return false; }

extern "C" bool fn_023f820c(void* p) { return false; }

extern "C" bool fn_023f8214(void*) { return true; }

extern "C" void fn_023f821c(void*) {}

extern "C" void* fn_023f8220(void*, void*) { return 0; }

extern "C" int fn_023f8228(const void*) { return 0; }

extern "C" bool fn_023f8230(void*, void*, void*) { return true; }

extern "C" void* fn_023f8238(const void*) { return 0; }

extern "C" bool fn_023f8240(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023f8254(void*) {}

extern "C" void* fn_023f8258(const void*, unsigned int) { return 0; }

extern "C" bool fn_023f8260(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a948, data_1048a94c, data_100a8e7c, Token,
                            data_10485ed4, data_10486d3c, data_100a8e6c, Token, data_10485ed0,
                            data_10486d38, data_100a8e5c);

extern "C" bool fn_023f8268(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
