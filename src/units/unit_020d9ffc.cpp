#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1001af74[];

extern "C" void* fn_020d9f30(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1001af74;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020d9f94(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020d9ff0(void*, void*) { return true; }

extern "C" bool fn_020da210(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020da21c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020da228(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020da234(void*) { return false; }

extern "C" bool fn_020da23c(void*) { return false; }

extern "C" void fn_020da248(void*) {}

extern "C" bool fn_020da24c(void* p) { return false; }

extern "C" bool fn_020da254(void* p) { return false; }

extern "C" bool fn_020da25c(void*) { return true; }

extern "C" void fn_020da264(void*) {}

extern "C" void* fn_020da268(void*, void*) { return 0; }

extern "C" int fn_020da270(const void*) { return 0; }

extern "C" bool fn_020da278(void*, void*, void*) { return true; }

extern "C" void* fn_020da280(const void*) { return 0; }

extern "C" bool fn_020da288(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020da29c(void*) {}

extern "C" void* fn_020da2a0(const void*, unsigned int) { return 0; }

extern "C" bool fn_020da2ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104875ec, data_104875f0, data_1001af50, Token,
                            data_10485ed4, data_10486d3c, data_1001af40, Token, data_10485ed0,
                            data_10486d38, data_1001af30);

extern "C" bool fn_020da2b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
