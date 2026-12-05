#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100a2ae4[];

extern "C" void* fn_023ce1fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100a2ae4;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023ce26c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023ce2c0(void*, void*) { return true; }

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_023ce3a4(void* object) {
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" void fn_023ce3e8(void*) {}

extern "C" bool fn_023ce798(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<10>(owner, output, key);
}

extern "C" bool fn_023ce7dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ce7e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023ce7f4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023ce800(void*) { return false; }

extern "C" bool fn_023ce808(void*) { return false; }

extern "C" bool fn_023ce810(void* p) { return true; }

extern "C" bool fn_023ce818(void* p) { return false; }

extern "C" bool fn_023ce820(void* p) { return false; }

extern "C" bool fn_023ce828(void*) { return true; }

extern "C" void fn_023ce830(void*) {}

extern "C" void* fn_023ce834(void*, void*) { return 0; }

extern "C" int fn_023ce83c(const void*) { return 0; }

extern "C" bool fn_023ce844(void*, void*, void*) { return true; }

extern "C" void* fn_023ce84c(const void*) { return 0; }

extern "C" bool fn_023ce854(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ce868(void*) {}

extern "C" void* fn_023ce86c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023cea04(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a744, data_1048a748, data_100a2a3c, Token,
                            data_10485ed4, data_10486d3c, data_100a2a2c, Token, data_10485ed0,
                            data_10486d38, data_100a2a1c);

extern "C" bool fn_023cea0c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
