#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100540a4[];

extern "C" void* fn_0220c5c4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100540a4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0220c628(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0220c67c(void*, void*) { return true; }

extern "C" bool fn_0220c9d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220c9e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0220c9f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220c9fc(void*) { return false; }

extern "C" bool fn_0220ca04(void*) { return false; }

extern "C" bool fn_0220ca0c(void* p) { return true; }

extern "C" bool fn_0220ca14(void* p) { return false; }

extern "C" bool fn_0220ca1c(void* p) { return false; }

extern "C" bool fn_0220ca24(void*) { return true; }

extern "C" void fn_0220ca2c(void*) {}

extern "C" void* fn_0220ca30(void*, void*) { return 0; }

extern "C" int fn_0220ca38(const void*) { return 0; }

extern "C" bool fn_0220ca40(void*, void*, void*) { return true; }

extern "C" void* fn_0220ca48(const void*) { return 0; }

extern "C" bool fn_0220ca50(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220ca64(void*) {}

extern "C" void* fn_0220ca68(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220ca70(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488b58, data_10488b5c, data_10054030, Token,
                            data_10485ed4, data_10486d3c, data_10054020, Token, data_10485ed0,
                            data_10486d38, data_10054010);

extern "C" bool fn_0220ca78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
