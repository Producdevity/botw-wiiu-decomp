#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02448734(void* storage) {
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

extern "C" unsigned char data_100b76ec[];

extern "C" void* fn_02448774(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100b76ec;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_024487e0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02448834(void*, void*) { return true; }

extern "C" void fn_02448918(void*) {}

extern "C" bool fn_02448ac4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02448b08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02448b14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02448b20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02448b2c(void*) { return false; }

extern "C" bool fn_02448b34(void*) { return false; }

extern "C" bool fn_02448b3c(void* p) { return true; }

extern "C" bool fn_02448b44(void* p) { return false; }

extern "C" bool fn_02448b4c(void* p) { return false; }

extern "C" bool fn_02448b54(void*) { return true; }

extern "C" void fn_02448b5c(void*) {}

extern "C" void* fn_02448b60(void*, void*) { return 0; }

extern "C" int fn_02448b68(const void*) { return 0; }

extern "C" bool fn_02448b70(void*, void*, void*) { return true; }

extern "C" void* fn_02448b78(const void*) { return 0; }

extern "C" bool fn_02448b80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02448b94(void*) {}

extern "C" void* fn_02448b98(const void*, unsigned int) { return 0; }

extern "C" bool fn_02448d30(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ae0c, data_1048ae10, data_100b76c8, Token,
                            data_10485ed4, data_10486d3c, data_100b76b8, Token, data_10485ed0,
                            data_10486d38, data_100b76a8);

extern "C" bool fn_02448d38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
