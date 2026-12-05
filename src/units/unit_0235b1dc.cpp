#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02357a28(void* object, unsigned flags);

extern "C" void fn_0235aefc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02357a28, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02357934(void*, const void*);

extern "C" unsigned char data_1008e264[];

extern "C" void* fn_0235af50(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(124);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02357934(storage, a);
    *(const void**)((char*)storage + 12) = data_1008e264;
    *(unsigned*)((char*)storage + 120) = 0;
    return storage;
}

extern "C" void fn_0235afbc(void* object, unsigned flags) {
    teardown::destroy<fn_02357a28, 0, 0>(object, flags);
}

extern "C" bool fn_0235b8f4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0235b938(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0235b944(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0235b950(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0235b95c(void*) { return false; }

extern "C" bool fn_0235b964(void*) { return false; }

extern "C" bool fn_0235b96c(void* p) { return true; }

extern "C" bool fn_0235b974(void* p) { return false; }

extern "C" bool fn_0235b97c(void* p) { return false; }

extern "C" bool fn_0235b984(void*) { return true; }

extern "C" void fn_0235b98c(void*) {}

extern "C" void* fn_0235b990(void*, void*) { return 0; }

extern "C" int fn_0235b998(const void*) { return 0; }

extern "C" bool fn_0235b9a0(void*, void*, void*) { return true; }

extern "C" void* fn_0235b9a8(const void*) { return 0; }

extern "C" bool fn_0235b9b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0235b9c4(void*) {}

extern "C" void* fn_0235b9c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0235bb60(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a094, data_1048a098, data_1008e054, Pointer,
                            data_10487fcc, data_10487fd0, data_1008e044, Pointer, data_10485ed4,
                            data_10486d3c, data_1008e034, Pointer, data_10485ed0, data_10486d38,
                            data_1008e024);

extern "C" bool fn_0235bb68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
