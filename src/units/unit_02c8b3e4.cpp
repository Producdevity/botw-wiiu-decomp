#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_101ce58c[];

extern "C" void* fn_02c8b14c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101ce58c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c8b1b0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02c8b3d8(void*, void*) { return true; }

extern "C" bool fn_02c8b660(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c8b66c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c8b678(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02c8b684(void*) { return false; }

extern "C" bool fn_02c8b68c(void*) { return false; }

extern "C" void fn_02c8b698(void*) {}

extern "C" bool fn_02c8b69c(void* p) { return false; }

extern "C" bool fn_02c8b6a4(void* p) { return false; }

extern "C" bool fn_02c8b6ac(void*) { return true; }

extern "C" void fn_02c8b6b4(void*) {}

extern "C" void* fn_02c8b6b8(void*, void*) { return 0; }

extern "C" int fn_02c8b6c0(const void*) { return 0; }

extern "C" bool fn_02c8b6c8(void*, void*, void*) { return true; }

extern "C" void* fn_02c8b6d0(const void*) { return 0; }

extern "C" bool fn_02c8b6d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c8b6ec(void*) {}

extern "C" void* fn_02c8b6f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c8b6fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fefc, data_10490f9c, data_101ce4d8, Token,
                            data_10485ed4, data_10486d3c, data_101ce4c8, Token, data_10485ed0,
                            data_10486d38, data_101ce4b8);

extern "C" bool fn_02c8b704(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
