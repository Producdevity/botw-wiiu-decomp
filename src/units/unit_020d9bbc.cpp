#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1001ae30[];

extern "C" void* fn_020d9af0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1001ae30;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020d9b54(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020d9bb0(void*, void*) { return true; }

extern "C" bool fn_020d9dd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020d9ddc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020d9de8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020d9df4(void*) { return false; }

extern "C" bool fn_020d9dfc(void*) { return false; }

extern "C" void fn_020d9e08(void*) {}

extern "C" bool fn_020d9e0c(void* p) { return false; }

extern "C" bool fn_020d9e14(void* p) { return false; }

extern "C" bool fn_020d9e1c(void*) { return true; }

extern "C" void fn_020d9e24(void*) {}

extern "C" void* fn_020d9e28(void*, void*) { return 0; }

extern "C" int fn_020d9e30(const void*) { return 0; }

extern "C" bool fn_020d9e38(void*, void*, void*) { return true; }

extern "C" void* fn_020d9e40(const void*) { return 0; }

extern "C" bool fn_020d9e48(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020d9e5c(void*) {}

extern "C" void* fn_020d9e60(const void*, unsigned int) { return 0; }

extern "C" bool fn_020d9e6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104875e4, data_104875e8, data_1001ae0c, Token,
                            data_10485ed4, data_10486d3c, data_1001adfc, Token, data_10485ed0,
                            data_10486d38, data_1001adec);

extern "C" bool fn_020d9e74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
