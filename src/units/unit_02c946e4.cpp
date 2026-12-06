#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c9457c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c945d0(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cff2c[];

extern "C" void* fn_02c945d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cff2c;
    return storage;
}

extern "C" unsigned int fn_02d82148(const void*);

extern "C" void fn_030ea2cc(void*);

namespace {
struct OwnerCallbackTarget {
    void* owner;
    char unknown_4[8];
    char* table_c;
};
} // namespace

extern "C" void fn_02c94694(void* self) {
    OwnerCallbackTarget* object = static_cast<OwnerCallbackTarget*>(self);
    void (*callback)(void*) = *(void (**)(void*))(object->table_c + 0x104);
    callback(self);
    if (fn_02d82148(object->owner) != 0) {
        fn_030ea2cc(self);
    }
}

extern "C" bool fn_02c9490c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c94918(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c94924(void*) { return false; }

extern "C" bool fn_02c9492c(void*) { return false; }

extern "C" bool fn_02c94934(void* p) { return true; }

extern "C" bool fn_02c9493c(void*, void*) { return true; }

extern "C" bool fn_02c94948(void* p) { return false; }

extern "C" bool fn_02c94950(void* p) { return false; }

extern "C" bool fn_02c94958(void*) { return true; }

extern "C" void fn_02c94960(void*) {}

extern "C" void* fn_02c94964(void*, void*) { return 0; }

extern "C" int fn_02c9496c(const void*) { return 0; }

extern "C" bool fn_02c94974(void*, void*, void*) { return true; }

extern "C" void* fn_02c9497c(const void*) { return 0; }

extern "C" bool fn_02c94984(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c94998(void*) {}

extern "C" void* fn_02c9499c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c949a4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff30, data_10490fd0, data_101cfef8, Pointer,
                            data_1048999c, data_104899a0, data_101cfee8, Pointer, data_10487130,
                            data_10487158, data_101cfed8, Token, data_10485ed4, data_10486d3c,
                            data_101cfec8, Token, data_10485ed0, data_10486d38, data_101cfeb8);

extern "C" bool fn_02c949ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
