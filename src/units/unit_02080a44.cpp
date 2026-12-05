#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000eed4[];

extern "C" void* fn_020805c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1000eed4;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02080630(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02080684(void*, void*) { return true; }

extern "C" void fn_020807dc(void*) {}

extern "C" bool fn_02080cb4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02080cf8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02080d04(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02080d10(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02080d1c(void*) { return false; }

extern "C" bool fn_02080d24(void*) { return false; }

extern "C" bool fn_02080d2c(void* p) { return true; }

extern "C" bool fn_02080d34(void* p) { return false; }

extern "C" bool fn_02080d3c(void* p) { return false; }

extern "C" bool fn_02080d44(void*) { return true; }

extern "C" void fn_02080d4c(void*) {}

extern "C" void* fn_02080d50(void*, void*) { return 0; }

extern "C" int fn_02080d58(const void*) { return 0; }

extern "C" bool fn_02080d60(void*, void*, void*) { return true; }

extern "C" void* fn_02080d68(const void*) { return 0; }

extern "C" bool fn_02080d70(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02080d84(void*) {}

extern "C" void* fn_02080d88(const void*, unsigned int) { return 0; }

extern "C" bool fn_02080f20(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048701c, data_10487020, data_1000ee38, Token,
                            data_10485ed4, data_10486d3c, data_1000ee28, Token, data_10485ed0,
                            data_10486d38, data_1000ee18);

extern "C" bool fn_02080f28(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
