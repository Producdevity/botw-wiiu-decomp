#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009aad4[];

extern "C" void* fn_023a3264(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009aad4;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a32d4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a33e8(void*, void*) { return true; }

extern "C" bool fn_023a387c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_023a38c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a38cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a38d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a38e4(void*) { return false; }

extern "C" bool fn_023a38ec(void*) { return false; }

extern "C" void fn_023a38f8(void*) {}

extern "C" bool fn_023a38fc(void* p) { return false; }

extern "C" bool fn_023a3904(void* p) { return false; }

extern "C" bool fn_023a390c(void*) { return true; }

extern "C" void fn_023a3914(void*) {}

extern "C" void* fn_023a3918(void*, void*) { return 0; }

extern "C" int fn_023a3920(const void*) { return 0; }

extern "C" bool fn_023a3928(void*, void*, void*) { return true; }

extern "C" void* fn_023a3930(const void*) { return 0; }

extern "C" bool fn_023a3938(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a394c(void*) {}

extern "C" void* fn_023a3950(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a3aec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a4c4, data_1048a4c8, data_1009aa90, Token,
                            data_10485ed4, data_10486d3c, data_1009aa80, Token, data_10485ed0,
                            data_10486d38, data_1009aa70);

extern "C" bool fn_023a3af4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
