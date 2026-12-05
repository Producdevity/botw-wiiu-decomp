#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0235bc64(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0235bc6c(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_0235af50(void*, const void*);

extern "C" unsigned char data_1008e430[];

extern "C" void* fn_0235bcac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0235af50(storage, a);
    *(const void**)((char*)storage + 12) = data_1008e430;
    *(unsigned*)((char*)storage + 124) = 0;
    return storage;
}

extern "C" bool fn_0235c30c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0235c350(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0235c35c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0235c368(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0235c374(void*) { return false; }

extern "C" bool fn_0235c37c(void*) { return false; }

extern "C" bool fn_0235c384(void* p) { return true; }

extern "C" bool fn_0235c38c(void* p) { return false; }

extern "C" bool fn_0235c394(void* p) { return false; }

extern "C" bool fn_0235c39c(void*) { return true; }

extern "C" void fn_0235c3a4(void*) {}

extern "C" void* fn_0235c3a8(void*, void*) { return 0; }

extern "C" int fn_0235c3b0(const void*) { return 0; }

extern "C" bool fn_0235c3b8(void*, void*, void*) { return true; }

extern "C" void* fn_0235c3c0(const void*) { return 0; }

extern "C" bool fn_0235c3c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0235c3dc(void*) {}

extern "C" void* fn_0235c3e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0235c578(void*, const void*) { return true; }

extern "C" bool fn_0235c580(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a09c, data_1048a0a0, data_1008e3d4, Pointer,
                            data_1048a094, data_1048a098, data_1008e3c4, Pointer, data_10487fcc,
                            data_10487fd0, data_1008e3b4, Token, data_10485ed4, data_10486d3c,
                            data_1008e3a4, Token, data_10485ed0, data_10486d38, data_1008e394);

extern "C" bool fn_0235c588(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
