#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000d0dc[];

extern "C" void* fn_02076ac0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1000d0dc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02076b24(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02076b7c(void*, void*) { return true; }

extern "C" bool fn_02076d9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02076da8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02076db4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02076dc0(void*) { return false; }

extern "C" bool fn_02076dc8(void*) { return false; }

extern "C" void fn_02076dd4(void*) {}

extern "C" bool fn_02076dd8(void*) { return false; }

extern "C" bool fn_02076de0(void*) { return false; }

extern "C" bool fn_02076de8(void*) { return true; }

extern "C" void fn_02076df0(void*) {}

extern "C" void* fn_02076df4(void*, void*) { return 0; }

extern "C" int fn_02076dfc(const void*) { return 0; }

extern "C" bool fn_02076e04(void*, void*, void*) { return true; }

extern "C" void* fn_02076e0c(const void*) { return 0; }

extern "C" bool fn_02076e14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02076e28(void*) {}

extern "C" void* fn_02076e2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02076e38(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486edc, data_10486ee0, data_1000d0b8, Token,
                            data_10485ed4, data_10486d3c, data_1000d0a8, Token, data_10485ed0,
                            data_10486d38, data_1000d098);

extern "C" bool fn_02076e40(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
