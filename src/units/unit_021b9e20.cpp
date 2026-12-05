#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10041dc0[];

extern "C" void* fn_021b9ae8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10041dc0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021b9b4c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021b9e14(void*, void*) { return true; }

extern "C" bool fn_021ba538(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ba544(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ba550(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ba55c(void*) { return false; }

extern "C" bool fn_021ba564(void*) { return false; }

extern "C" void fn_021ba570(void*) {}

extern "C" bool fn_021ba574(void* p) { return false; }

extern "C" bool fn_021ba57c(void* p) { return false; }

extern "C" bool fn_021ba584(void*) { return true; }

extern "C" void fn_021ba58c(void*) {}

extern "C" void* fn_021ba590(void*, void*) { return 0; }

extern "C" int fn_021ba598(const void*) { return 0; }

extern "C" bool fn_021ba5a0(void*, void*, void*) { return true; }

extern "C" void* fn_021ba5a8(const void*) { return 0; }

extern "C" bool fn_021ba5b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ba5c4(void*) {}

extern "C" void* fn_021ba5c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ba5d4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104884d8, data_104884dc, data_10041bac, Token,
                            data_10485ed4, data_10486d3c, data_10041b9c, Token, data_10485ed0,
                            data_10486d38, data_10041b8c);

extern "C" bool fn_021ba5dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_021ba698(void* storage) {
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
