#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10035094[];

extern "C" void* fn_0217071c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10035094;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02170780(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021707d4(void*, void*) { return true; }

extern "C" void fn_021708c0(void*) {}

extern "C" bool fn_0217091c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02170928(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02170934(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02170940(void*) { return false; }

extern "C" bool fn_02170948(void*) { return false; }

extern "C" bool fn_02170950(void* p) { return true; }

extern "C" bool fn_02170958(void* p) { return false; }

extern "C" bool fn_02170960(void* p) { return false; }

extern "C" bool fn_02170968(void*) { return true; }

extern "C" void fn_02170970(void*) {}

extern "C" void* fn_02170974(void*, void*) { return 0; }

extern "C" int fn_0217097c(const void*) { return 0; }

extern "C" bool fn_02170984(void*, void*, void*) { return true; }

extern "C" void* fn_0217098c(const void*) { return 0; }

extern "C" bool fn_02170994(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021709a8(void*) {}

extern "C" void* fn_021709ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_021709b4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488040, data_10488044, data_1003507c, Token,
                            data_10485ed4, data_10486d3c, data_1003506c, Token, data_10485ed0,
                            data_10486d38, data_1003505c);

extern "C" bool fn_021709bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
