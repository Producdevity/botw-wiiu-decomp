#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004a544[];

extern "C" void* fn_021e07b8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1004a544;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e081c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021e0870(void*, void*) { return true; }

extern "C" void fn_021e09fc(void*) {}

extern "C" bool fn_021e0c2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e0c38(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e0c44(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e0c50(void*) { return false; }

extern "C" bool fn_021e0c58(void*) { return false; }

extern "C" bool fn_021e0c60(void* p) { return true; }

extern "C" bool fn_021e0c68(void* p) { return false; }

extern "C" bool fn_021e0c70(void* p) { return false; }

extern "C" bool fn_021e0c78(void*) { return true; }

extern "C" void fn_021e0c80(void*) {}

extern "C" void* fn_021e0c84(void*, void*) { return 0; }

extern "C" int fn_021e0c8c(const void*) { return 0; }

extern "C" bool fn_021e0c94(void*, void*, void*) { return true; }

extern "C" void* fn_021e0c9c(const void*) { return 0; }

extern "C" bool fn_021e0ca4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e0cb8(void*) {}

extern "C" void* fn_021e0cbc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e0cc4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488794, data_10488798, data_1004a510, Token,
                            data_10485ed4, data_10486d3c, data_1004a500, Token, data_10485ed0,
                            data_10486d38, data_1004a4f0);

extern "C" bool fn_021e0ccc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
