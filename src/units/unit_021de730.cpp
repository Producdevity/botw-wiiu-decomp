#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10049c38[];

extern "C" void* fn_021de4bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10049c38;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021de528(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021de5c0(void*, void*) { return true; }

extern "C" bool fn_021de944(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021de988(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021de994(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021de9a0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021de9ac(void*) { return false; }

extern "C" bool fn_021de9b4(void*) { return false; }

extern "C" void fn_021de9c0(void*) {}

extern "C" bool fn_021de9c4(void* p) { return false; }

extern "C" bool fn_021de9cc(void* p) { return false; }

extern "C" bool fn_021de9d4(void*) { return true; }

extern "C" void fn_021de9dc(void*) {}

extern "C" void* fn_021de9e0(void*, void*) { return 0; }

extern "C" int fn_021de9e8(const void*) { return 0; }

extern "C" bool fn_021de9f0(void*, void*, void*) { return true; }

extern "C" void* fn_021de9f8(const void*) { return 0; }

extern "C" bool fn_021dea00(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021dea14(void*) {}

extern "C" void* fn_021dea18(const void*, unsigned int) { return 0; }

extern "C" bool fn_021debb4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048875c, data_10488760, data_10049c08, Token,
                            data_10485ed4, data_10486d3c, data_10049bf8, Token, data_10485ed0,
                            data_10486d38, data_10049be8);

extern "C" bool fn_021debbc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
