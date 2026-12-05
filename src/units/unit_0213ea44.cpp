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

extern "C" void* fn_0213e928(void* storage) {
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

extern "C" unsigned char data_1002b29c[];

extern "C" void* fn_0213e968(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1002b29c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0213e9cc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_03076cb0(void* context);

extern "C" int fn_0213ea20(void* context) {
    fn_03076cb0(context);
    return true;
}

extern "C" bool fn_0213ec58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0213ec64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0213ec70(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0213ec7c(void*) { return false; }

extern "C" bool fn_0213ec84(void*) { return false; }

extern "C" bool fn_0213ec8c(void*, void*) { return true; }

extern "C" void fn_0213ec98(void*) {}

extern "C" bool fn_0213eca0(void* p) { return false; }

extern "C" bool fn_0213eca8(void* p) { return false; }

extern "C" bool fn_0213ecb0(void*) { return true; }

extern "C" void fn_0213ecb8(void*) {}

extern "C" void* fn_0213ecbc(void*, void*) { return 0; }

extern "C" int fn_0213ecc4(const void*) { return 0; }

extern "C" bool fn_0213eccc(void*, void*, void*) { return true; }

extern "C" void* fn_0213ecd4(const void*) { return 0; }

extern "C" bool fn_0213ecdc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0213ecf0(void*) {}

extern "C" void* fn_0213ecf4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0213ed00(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487c30, data_10487c34, data_1002b278, Token,
                            data_10485ed4, data_10486d3c, data_1002b268, Token, data_10485ed0,
                            data_10486d38, data_1002b258);

extern "C" bool fn_0213ed08(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
