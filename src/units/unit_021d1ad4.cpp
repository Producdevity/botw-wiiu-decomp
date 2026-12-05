#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_021d1918(void* storage) {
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

extern "C" void* fn_0216e6e4(void*, const void*);

extern "C" unsigned char data_10046570[];

extern "C" void* fn_021d1958(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    fn_0216e6e4(storage, arg);
    *(const void**)((char*)storage + 12) = data_10046570;
    return storage;
}

extern "C" void fn_0216e754(void* object, unsigned flags);

extern "C" void fn_021d19bc(void* object, unsigned flags) {
    teardown::destroy<fn_0216e754, 0, 0>(object, flags);
}

extern "C" bool fn_021d1cfc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d1d08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d1d14(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d1d20(void*) { return false; }

extern "C" bool fn_021d1d28(void*) { return false; }

extern "C" bool fn_021d1d30(void* p) { return true; }

extern "C" bool fn_021d1d38(void* p) { return false; }

extern "C" bool fn_021d1d40(void* p) { return false; }

extern "C" bool fn_021d1d48(void*) { return true; }

extern "C" void fn_021d1d50(void*) {}

extern "C" void* fn_021d1d54(void*, void*) { return 0; }

extern "C" int fn_021d1d5c(const void*) { return 0; }

extern "C" bool fn_021d1d64(void*, void*, void*) { return true; }

extern "C" void* fn_021d1d6c(const void*) { return 0; }

extern "C" bool fn_021d1d74(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d1d88(void*) {}

extern "C" void* fn_021d1d8c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d1d94(void*, const void*) { return true; }

extern "C" bool fn_021d1d9c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048862c, data_10488630, data_100464fc, Pointer,
                            data_10487fd4, data_10487fd8, data_100464ec, Pointer, data_10487fcc,
                            data_10487fd0, data_100464dc, Token, data_10485ed4, data_10486d3c,
                            data_100464cc, Token, data_10485ed0, data_10486d38, data_100464bc);

extern "C" bool fn_021d1da4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
