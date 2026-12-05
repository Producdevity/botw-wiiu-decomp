#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100604c4[];

extern "C" void* fn_02246788(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100604c4;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022467f4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02246848(void*, void*) { return true; }

extern "C" bool fn_02246e00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02246e0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02246e18(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02246e24(void*) { return false; }

extern "C" bool fn_02246e2c(void*) { return false; }

extern "C" bool fn_02246e34(void* p) { return true; }

extern "C" bool fn_02246e3c(void* p) { return false; }

extern "C" bool fn_02246e44(void* p) { return false; }

extern "C" bool fn_02246e4c(void*) { return true; }

extern "C" void fn_02246e54(void*) {}

extern "C" void* fn_02246e58(void*, void*) { return 0; }

extern "C" int fn_02246e60(const void*) { return 0; }

extern "C" bool fn_02246e68(void*, void*, void*) { return true; }

extern "C" void* fn_02246e70(const void*) { return 0; }

extern "C" bool fn_02246e78(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02246e8c(void*) {}

extern "C" void* fn_02246e90(const void*, unsigned int) { return 0; }

extern "C" bool fn_02246e98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488fb8, data_10488fbc, data_10060414, Token,
                            data_10485ed4, data_10486d3c, data_10060404, Token, data_10485ed0,
                            data_10486d38, data_100603f4);

extern "C" bool fn_02246ea0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
