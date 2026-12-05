#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009a970[];

extern "C" void* fn_023a28cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009a970;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a293c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a2a9c(void*, void*) { return true; }

extern "C" bool fn_023a2f30(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_023a2f74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a2f80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a2f8c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a2f98(void*) { return false; }

extern "C" bool fn_023a2fa0(void*) { return false; }

extern "C" void fn_023a2fac(void*) {}

extern "C" bool fn_023a2fb0(void* p) { return false; }

extern "C" bool fn_023a2fb8(void* p) { return false; }

extern "C" bool fn_023a2fc0(void*) { return true; }

extern "C" void fn_023a2fc8(void*) {}

extern "C" void* fn_023a2fcc(void*, void*) { return 0; }

extern "C" int fn_023a2fd4(const void*) { return 0; }

extern "C" bool fn_023a2fdc(void*, void*, void*) { return true; }

extern "C" void* fn_023a2fe4(const void*) { return 0; }

extern "C" bool fn_023a2fec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a3000(void*) {}

extern "C" void* fn_023a3004(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a31a0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a4bc, data_1048a4c0, data_1009a928, Token,
                            data_10485ed4, data_10486d3c, data_1009a918, Token, data_10485ed0,
                            data_10486d38, data_1009a908);

extern "C" bool fn_023a31a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
