#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000af14[];

extern "C" void* fn_0206ac24(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1000af14;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0206ac90(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0206acf4(void*, void*) { return true; }

extern "C" bool fn_0206b078(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0206b0bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0206b0c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0206b0d4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0206b0e0(void*) { return false; }

extern "C" bool fn_0206b0e8(void*) { return false; }

extern "C" void fn_0206b0f4(void*) {}

extern "C" bool fn_0206b0f8(void*) { return false; }

extern "C" bool fn_0206b100(void*) { return false; }

extern "C" bool fn_0206b108(void*) { return true; }

extern "C" void fn_0206b110(void*) {}

extern "C" void* fn_0206b114(void*, void*) { return 0; }

extern "C" int fn_0206b11c(const void*) { return 0; }

extern "C" bool fn_0206b124(void*, void*, void*) { return true; }

extern "C" void* fn_0206b12c(const void*) { return 0; }

extern "C" bool fn_0206b134(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0206b148(void*) {}

extern "C" void* fn_0206b14c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0206b2e8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486d60, data_10486d64, data_1000aee0, Token,
                            data_10485ed4, data_10486d3c, data_1000aed0, Token, data_10485ed0,
                            data_10486d38, data_1000aec0);

extern "C" bool fn_0206b2f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
