#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cc9ecc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cc9f20(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d7014[];

extern "C" void* fn_02cc9f28(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d7014;
    return storage;
}

extern "C" int fn_02d94010(void*);

extern "C" void fn_02ebccb8(void*);

extern "C" void* data_10469978;

namespace {
struct Vtable {
    char unknown_0[0x724];
    void (*handler)(void*, int);
};

struct FlaggedHandlerTarget {
    char unknown_0[0xE8];
    Vtable* vtable;
    char unknown_ec[0x815];
    unsigned char flag;
};
} // namespace

extern "C" void fn_02cca05c(void** self) {
    FlaggedHandlerTarget* object = static_cast<FlaggedHandlerTarget*>(*self);
    if (object->flag != 0) {
        if (fn_02d94010(object) != 0) {
            if (data_10469978 != 0) {
                fn_02ebccb8(data_10469978);
            }
        } else {
            object = static_cast<FlaggedHandlerTarget*>(*self);
            object->vtable->handler(object, 0);
        }
    }
}

extern "C" bool fn_02ccae60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ccae6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ccae78(void*) { return false; }

extern "C" bool fn_02ccae80(void*) { return false; }

extern "C" bool fn_02ccae88(void* p) { return true; }

extern "C" bool fn_02ccae90(void*, void*) { return true; }

extern "C" bool fn_02ccae9c(void* p) { return false; }

extern "C" bool fn_02ccaea4(void* p) { return false; }

extern "C" bool fn_02ccaeac(void*) { return true; }

extern "C" void fn_02ccaeb4(void*) {}

extern "C" void* fn_02ccaeb8(void*, void*) { return 0; }

extern "C" int fn_02ccaec0(const void*) { return 0; }

extern "C" bool fn_02ccaec8(void*, void*, void*) { return true; }

extern "C" void* fn_02ccaed0(const void*) { return 0; }

extern "C" bool fn_02ccaed8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ccaeec(void*) {}

extern "C" void* fn_02ccaef0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ccaef8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fff0, data_10491090, data_101d6fa0, Pointer,
                            data_1048999c, data_104899a0, data_101d6f90, Pointer, data_10487130,
                            data_10487158, data_101d6f50, Token, data_10485ed4, data_10486d3c,
                            data_101d6f40, Token, data_10485ed0, data_10486d38, data_101d6f30);

extern "C" bool fn_02ccaf00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
