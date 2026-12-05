#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008d318[];

extern "C" void* fn_02355b60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008d318;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02355bc4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02355c18(void*, void*) { return true; }

extern "C" bool fn_02355e8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02355e98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02355ea4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02355eb0(void*) { return false; }

extern "C" bool fn_02355eb8(void*) { return false; }

extern "C" bool fn_02355ec0(void* p) { return true; }

extern "C" bool fn_02355ec8(void* p) { return false; }

extern "C" bool fn_02355ed0(void* p) { return false; }

extern "C" bool fn_02355ed8(void*) { return true; }

extern "C" void fn_02355ee0(void*) {}

extern "C" void* fn_02355ee4(void*, void*) { return 0; }

extern "C" int fn_02355eec(const void*) { return 0; }

extern "C" bool fn_02355ef4(void*, void*, void*) { return true; }

extern "C" void* fn_02355efc(const void*) { return 0; }

extern "C" bool fn_02355f04(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02355f18(void*) {}

extern "C" void* fn_02355f1c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02355f24(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a054, data_1048a058, data_1008d2f4, Token,
                            data_10485ed4, data_10486d3c, data_1008d2e4, Token, data_10485ed0,
                            data_10486d38, data_1008d2d4);

extern "C" bool fn_02355f2c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
