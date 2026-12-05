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

extern "C" void* fn_021c47f8(void* storage) {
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

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10043cdc[];

extern "C" void* fn_021c4838(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10043cdc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021c489c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021c4918(void*, void*) { return true; }

extern "C" bool fn_021c4b4c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c4b58(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c4b64(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c4b70(void*) { return false; }

extern "C" bool fn_021c4b78(void*) { return false; }

extern "C" void fn_021c4b84(void*) {}

extern "C" bool fn_021c4b88(void* p) { return false; }

extern "C" bool fn_021c4b90(void* p) { return false; }

extern "C" bool fn_021c4b98(void*) { return true; }

extern "C" void fn_021c4ba0(void*) {}

extern "C" void* fn_021c4ba4(void*, void*) { return 0; }

extern "C" int fn_021c4bac(const void*) { return 0; }

extern "C" bool fn_021c4bb4(void*, void*, void*) { return true; }

extern "C" void* fn_021c4bbc(const void*) { return 0; }

extern "C" bool fn_021c4bc4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c4bd8(void*) {}

extern "C" void* fn_021c4bdc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c4be8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488598, data_1048859c, data_10043cb8, Token,
                            data_10485ed4, data_10486d3c, data_10043ca8, Token, data_10485ed0,
                            data_10486d38, data_10043c98);

extern "C" bool fn_021c4bf0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
