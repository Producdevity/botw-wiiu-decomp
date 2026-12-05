#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02226da4(void*, const void*);

extern "C" unsigned char data_1004bfe8[];

extern "C" void* fn_021e6fd0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02226da4(storage, a);
    *(const void**)((char*)storage + 12) = data_1004bfe8;
    *(unsigned*)((char*)storage + 124) = 0;
    return storage;
}

extern "C" void fn_02226e7c(void* object, unsigned flags);

extern "C" void fn_021e703c(void* object, unsigned flags) {
    teardown::destroy<fn_02226e7c, 0, 0>(object, flags);
}

extern "C" unsigned data_104aabf0;

extern "C" float data_104aabf4;

extern "C" float data_104aabf8;

extern "C" unsigned data_104aabfc;

extern "C" const float data_1004bfe0;

extern "C" const float data_1004bfe4;

extern "C" void fn_021e720c() {
    data_104aabf0 = 0;
    data_104aabf4 = data_1004bfe0;
    data_104aabf8 = data_1004bfe4;
    data_104aabfc = 0x8004efu;
}

extern "C" bool fn_021e724c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_021e7290(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e729c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e72a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e72b4(void*) { return false; }

extern "C" bool fn_021e72bc(void*) { return false; }

extern "C" bool fn_021e72c4(void* p) { return true; }

extern "C" bool fn_021e72cc(void* p) { return false; }

extern "C" bool fn_021e72d4(void* p) { return false; }

extern "C" bool fn_021e72dc(void*) { return true; }

extern "C" void fn_021e72e4(void*) {}

extern "C" void* fn_021e72e8(void*, void*) { return 0; }

extern "C" int fn_021e72f0(const void*) { return 0; }

extern "C" bool fn_021e72f8(void*, void*, void*) { return true; }

extern "C" void* fn_021e7300(const void*) { return 0; }

extern "C" bool fn_021e7308(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e731c(void*) {}

extern "C" void* fn_021e7320(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e74b8(void*, const void*) { return true; }

extern "C" bool fn_021e74c0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488804, data_10488808, data_1004bfc4, Pointer,
                            data_10487e58, data_10487e5c, data_1004bfb4, Pointer, data_10485ed4,
                            data_10486d3c, data_1004bfa4, Pointer, data_10485ed0, data_10486d38,
                            data_1004bf94);

extern "C" bool fn_021e74cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
