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

extern "C" void* fn_021afff8(void* storage) {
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

extern "C" unsigned char data_1004007c[];

extern "C" void* fn_021b0038(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1004007c;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = -1;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021b00b4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021b0108(void*, void*) { return true; }

extern "C" void fn_021b1394(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_021b13a8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021b13ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021b13f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021b1404(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021b1410(void*) { return false; }

extern "C" bool fn_021b1418(void*) { return false; }

extern "C" bool fn_021b1420(void* p) { return true; }

extern "C" bool fn_021b1428(void* p) { return false; }

extern "C" bool fn_021b1430(void* p) { return false; }

extern "C" bool fn_021b1438(void*) { return true; }

extern "C" void fn_021b1440(void*) {}

extern "C" void* fn_021b1444(void*, void*) { return 0; }

extern "C" int fn_021b144c(const void*) { return 0; }

extern "C" bool fn_021b1454(void*, void*, void*) { return true; }

extern "C" void* fn_021b145c(const void*) { return 0; }

extern "C" bool fn_021b1464(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021b1478(void*) {}

extern "C" void* fn_021b147c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b1614(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488428, data_1048842c, data_1003fd48, Token,
                            data_10485ed4, data_10486d3c, data_1003fd38, Token, data_10485ed0,
                            data_10486d38, data_1003fd28);

extern "C" bool fn_021b161c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
