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

extern "C" void* fn_020886d0(void* storage) {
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

extern "C" unsigned char data_1001076c[];

extern "C" void* fn_02088710(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1001076c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02088774(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02088838(void*, void*) { return true; }

extern "C" bool fn_02088898(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020888a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020888b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020888bc(void*) { return false; }

extern "C" bool fn_020888c4(void*) { return false; }

extern "C" void fn_020888d0(void*) {}

extern "C" bool fn_020888d4(void* p) { return false; }

extern "C" bool fn_020888dc(void* p) { return false; }

extern "C" bool fn_020888e4(void*) { return true; }

extern "C" void fn_020888ec(void*) {}

extern "C" void* fn_020888f0(void*, void*) { return 0; }

extern "C" int fn_020888f8(const void*) { return 0; }

extern "C" bool fn_02088900(void*, void*, void*) { return true; }

extern "C" void* fn_02088908(const void*) { return 0; }

extern "C" bool fn_02088910(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02088924(void*) {}

extern "C" void* fn_02088928(const void*, unsigned int) { return 0; }

extern "C" bool fn_02088934(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104870c8, data_104870cc, data_10010754, Token,
                            data_10485ed4, data_10486d3c, data_10010744, Token, data_10485ed0,
                            data_10486d38, data_10010734);

extern "C" bool fn_0208893c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
