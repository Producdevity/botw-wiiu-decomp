#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02357a28(void* object, unsigned flags);

extern "C" void fn_02cbe2d4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02357a28, 0, 0>(object, release_flags);
}

extern "C" bool fn_02cbe328(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02cbe330(void* storage) {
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

extern "C" bool fn_02cbfc14(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cbfc20(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cbfc2c(void* p) { return false; }

extern "C" bool fn_02cbfc34(void* p) { return false; }

extern "C" bool fn_02cbfc3c(void* p) { return true; }

extern "C" bool fn_02cbfc44(void* p) { return true; }

extern "C" bool fn_02cbfc4c(void* p) { return false; }

extern "C" bool fn_02cbfc54(void* p) { return false; }

extern "C" bool fn_02cbfc5c(void* p) { return true; }

extern "C" void* fn_02cbfc68(void*, void*) { return 0; }

extern "C" int fn_02cbfc70(const void*) { return 0; }

extern "C" bool fn_02cbfc78(void* p) { return true; }

extern "C" void* fn_02cbfc80(const void*) { return 0; }

extern "C" bool fn_02cbfc88(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cbfc9c(void*) {}

extern "C" void* fn_02cbfca0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cbfca8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffd0, data_10491070, data_101d59d4, Pointer,
                            data_1048999c, data_104899a0, data_101d59c4, Pointer, data_10487130,
                            data_10487158, data_101d5984, Token, data_10485ed4, data_10486d3c,
                            data_101d5974, Token, data_10485ed0, data_10486d38, data_101d5964);

extern "C" bool fn_02cbfcb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
