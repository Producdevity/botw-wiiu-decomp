#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000feb0[];

extern "C" void* fn_02086758(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1000feb0;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020867c4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02086818(void*, void*) { return true; }

extern "C" bool fn_020869cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020869d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020869e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020869f0(void*) { return false; }

extern "C" bool fn_020869f8(void*) { return false; }

extern "C" bool fn_02086a00(void* p) { return true; }

extern "C" bool fn_02086a08(void* p) { return false; }

extern "C" bool fn_02086a10(void* p) { return false; }

extern "C" bool fn_02086a18(void*) { return true; }

extern "C" void fn_02086a20(void*) {}

extern "C" void* fn_02086a24(void*, void*) { return 0; }

extern "C" int fn_02086a2c(const void*) { return 0; }

extern "C" bool fn_02086a34(void*, void*, void*) { return true; }

extern "C" void* fn_02086a3c(const void*) { return 0; }

extern "C" bool fn_02086a44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02086a58(void*) {}

extern "C" void* fn_02086a5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02086a64(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487094, data_10487098, data_1000fe68, Token,
                            data_10485ed4, data_10486d3c, data_1000fe58, Token, data_10485ed0,
                            data_10486d38, data_1000fe48);

extern "C" bool fn_02086a6c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
