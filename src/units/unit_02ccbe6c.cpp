#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_101d74e8[];

extern "C" void* fn_02ccbaec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d74e8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ccbb50(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02ccbe60(void*, void*) { return true; }

extern "C" bool fn_02ccc584(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ccc590(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ccc59c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02ccc5a8(void*) { return false; }

extern "C" bool fn_02ccc5b0(void*) { return false; }

extern "C" void fn_02ccc5bc(void*) {}

extern "C" bool fn_02ccc5c0(void* p) { return false; }

extern "C" bool fn_02ccc5c8(void* p) { return false; }

extern "C" bool fn_02ccc5d0(void*) { return true; }

extern "C" void fn_02ccc5d8(void*) {}

extern "C" void* fn_02ccc5dc(void*, void*) { return 0; }

extern "C" int fn_02ccc5e4(const void*) { return 0; }

extern "C" bool fn_02ccc5ec(void*, void*, void*) { return true; }

extern "C" void* fn_02ccc5f4(const void*) { return 0; }

extern "C" bool fn_02ccc5fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ccc610(void*) {}

extern "C" void* fn_02ccc614(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ccc620(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fff8, data_10491098, data_101d72c8, Token,
                            data_10485ed4, data_10486d3c, data_101d72b8, Token, data_10485ed0,
                            data_10486d38, data_101d72a8);

extern "C" bool fn_02ccc628(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
