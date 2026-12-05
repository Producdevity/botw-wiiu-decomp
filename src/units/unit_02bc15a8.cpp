#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02bc1460(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_101b7da8[];

extern "C" void* fn_02bc14b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101b7da8;
    return storage;
}

extern "C" unsigned data_1050e770;

extern "C" float data_1050e774;

extern "C" float data_1050e778;

extern "C" unsigned data_1050e77c;

extern "C" const float data_101b7da0;

extern "C" const float data_101b7da4;

extern "C" void fn_02bc15a8() {
    data_1050e770 = 0;
    data_1050e774 = data_101b7da0;
    data_1050e778 = data_101b7da4;
    data_1050e77c = 0x8004efu;
}

extern "C" bool fn_02bc15e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bc15f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bc1600(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bc160c(void*) { return false; }

extern "C" bool fn_02bc1614(void*) { return false; }

extern "C" bool fn_02bc161c(void*, void*) { return true; }

extern "C" void fn_02bc1628(void*) {}

extern "C" bool fn_02bc1630(void* p) { return false; }

extern "C" bool fn_02bc1638(void* p) { return false; }

extern "C" bool fn_02bc1640(void*) { return true; }

extern "C" void fn_02bc1648(void*) {}

extern "C" void* fn_02bc164c(void*, void*) { return 0; }

extern "C" int fn_02bc1654(const void*) { return 0; }

extern "C" bool fn_02bc165c(void*, void*, void*) { return true; }

extern "C" void* fn_02bc1664(const void*) { return 0; }

extern "C" bool fn_02bc166c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bc1680(void*) {}

extern "C" void* fn_02bc1684(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bc1690(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fc54, data_104905b8, data_101b7d70, Token,
                            data_10485ed4, data_10486d3c, data_101b7d60, Token, data_10485ed0,
                            data_10486d38, data_101b7d50);

extern "C" bool fn_02bc1698(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
