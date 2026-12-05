#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1007a0d4[];

extern "C" void* fn_022e7144(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007a0d4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022e71a8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022e71fc(void*, void*) { return true; }

extern "C" void fn_022e726c(void*) {}

extern "C" bool fn_022e748c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e7498(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e74a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e74b0(void*) { return false; }

extern "C" bool fn_022e74b8(void*) { return false; }

extern "C" bool fn_022e74c0(void* p) { return true; }

extern "C" bool fn_022e74c8(void* p) { return false; }

extern "C" bool fn_022e74d0(void* p) { return false; }

extern "C" bool fn_022e74d8(void*) { return true; }

extern "C" void fn_022e74e0(void*) {}

extern "C" void* fn_022e74e4(void*, void*) { return 0; }

extern "C" int fn_022e74ec(const void*) { return 0; }

extern "C" bool fn_022e74f4(void*, void*, void*) { return true; }

extern "C" void* fn_022e74fc(const void*) { return 0; }

extern "C" bool fn_022e7504(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e7518(void*) {}

extern "C" void* fn_022e751c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e7524(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489994, data_10489998, data_1007a0b0, Token,
                            data_10485ed4, data_10486d3c, data_1007a0a0, Token, data_10485ed0,
                            data_10486d38, data_1007a090);

extern "C" bool fn_022e752c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
