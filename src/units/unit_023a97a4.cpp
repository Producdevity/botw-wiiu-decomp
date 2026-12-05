#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009c528[];

extern "C" void* fn_023a95b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009c528;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a9614(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a9798(void*, void*) { return true; }

extern "C" bool fn_023a99b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a99c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a99d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a99dc(void*) { return false; }

extern "C" bool fn_023a99e4(void*) { return false; }

extern "C" void fn_023a99f0(void*) {}

extern "C" bool fn_023a99f4(void* p) { return false; }

extern "C" bool fn_023a99fc(void* p) { return false; }

extern "C" bool fn_023a9a04(void*) { return true; }

extern "C" void fn_023a9a0c(void*) {}

extern "C" void* fn_023a9a10(void*, void*) { return 0; }

extern "C" int fn_023a9a18(const void*) { return 0; }

extern "C" bool fn_023a9a20(void*, void*, void*) { return true; }

extern "C" void* fn_023a9a28(const void*) { return 0; }

extern "C" bool fn_023a9a30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a9a44(void*) {}

extern "C" void* fn_023a9a48(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a9a54(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a55c, data_1048a560, data_1009c4f4, Token,
                            data_10485ed4, data_10486d3c, data_1009c4e4, Token, data_10485ed0,
                            data_10486d38, data_1009c4d4);

extern "C" bool fn_023a9a5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
