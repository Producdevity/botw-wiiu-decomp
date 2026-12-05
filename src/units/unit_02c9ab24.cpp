#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_101d0e30;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02c6430c(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02c998dc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = &data_101d0e30;
    *(int*)((char*)storage + 20) = 0;
    void* field = (char*)storage + 20;
    void* member = (char*)field + 4;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" bool fn_02c9ad4c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02c9ad90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c9ad9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c9ada8(void* p) { return false; }

extern "C" bool fn_02c9adb0(void* p) { return false; }

extern "C" bool fn_02c9adb8(void* p) { return true; }

extern "C" bool fn_02c9adc0(void* p) { return true; }

extern "C" bool fn_02c9adc8(void* p) { return false; }

extern "C" bool fn_02c9add0(void* p) { return false; }

extern "C" bool fn_02c9add8(void* p) { return true; }

extern "C" void* fn_02c9ade4(void*, void*) { return 0; }

extern "C" int fn_02c9adec(const void*) { return 0; }

extern "C" bool fn_02c9adf4(void* p) { return true; }

extern "C" void* fn_02c9adfc(const void*) { return 0; }

extern "C" bool fn_02c9ae04(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c9ae18(void*) {}

extern "C" void* fn_02c9ae1c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c9b164(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff4c, data_10490fec, data_101d0de0, Pointer,
                            data_1048999c, data_104899a0, data_101d0dd0, Pointer, data_10487130,
                            data_10487158, data_101d0dc0, Token, data_10485ed4, data_10486d3c,
                            data_101d0db0, Token, data_10485ed0, data_10486d38, data_101d0da0);

extern "C" bool fn_02c9b16c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
