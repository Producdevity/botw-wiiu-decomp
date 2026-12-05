#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10281428[];

extern "C" void* fn_03112db8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10281428;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03112e24(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_03112f14(void*, void*) { return true; }

extern "C" bool fn_03113148(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0311318c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03113198(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_031131a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_031131b0(void*) { return false; }

extern "C" bool fn_031131b8(void*) { return false; }

extern "C" void fn_031131c4(void*) {}

extern "C" bool fn_031131c8(void* p) { return false; }

extern "C" bool fn_031131d0(void* p) { return false; }

extern "C" bool fn_031131d8(void*) { return true; }

extern "C" void fn_031131e0(void*) {}

extern "C" void* fn_031131e4(void*, void*) { return 0; }

extern "C" int fn_031131ec(const void*) { return 0; }

extern "C" bool fn_031131f4(void*, void*, void*) { return true; }

extern "C" void* fn_031131fc(const void*) { return 0; }

extern "C" bool fn_03113204(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03113218(void*) {}

extern "C" void* fn_0311321c(const void*, unsigned int) { return 0; }

extern "C" bool fn_031133b8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd00, data_104925d4, data_102813f0, Token,
                            data_10485ed4, data_10486d3c, data_102813e0, Token, data_10485ed0,
                            data_10486d38, data_102813d0);

extern "C" bool fn_031133c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
