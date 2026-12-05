#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003eadc[];

extern "C" void* fn_021a7dd0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1003eadc;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021a7e3c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021a7e90(void* p) { return false; }

extern "C" bool fn_021a7e98(void*, void*) { return true; }

extern "C" bool fn_021a821c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021a8260(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a826c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a8278(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a8284(void*) { return false; }

extern "C" bool fn_021a828c(void*) { return false; }

extern "C" void fn_021a8298(void*) {}

extern "C" bool fn_021a829c(void* p) { return false; }

extern "C" bool fn_021a82a4(void* p) { return false; }

extern "C" bool fn_021a82ac(void*) { return true; }

extern "C" void fn_021a82b4(void*) {}

extern "C" void* fn_021a82b8(void*, void*) { return 0; }

extern "C" int fn_021a82c0(const void*) { return 0; }

extern "C" bool fn_021a82c8(void*, void*, void*) { return true; }

extern "C" void* fn_021a82d0(const void*) { return 0; }

extern "C" bool fn_021a82d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a82ec(void*) {}

extern "C" void* fn_021a82f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a848c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104883c4, data_104883c8, data_1003eaac, Token,
                            data_10485ed4, data_10486d3c, data_1003ea9c, Token, data_10485ed0,
                            data_10486d38, data_1003ea8c);

extern "C" bool fn_021a8494(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
