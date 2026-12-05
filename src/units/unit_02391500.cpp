#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10096e08[];

extern "C" void* fn_02390d58(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10096e08;
    return storage;
}

extern "C" bool fn_02390dbc(void*, void*) { return true; }

extern "C" void fn_02390dc4(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" void fn_02390dd8(void*) {}

extern "C" bool fn_02390de0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02390dec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02390df8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02390e04(void*) { return false; }

extern "C" bool fn_02390e0c(void*) { return false; }

extern "C" bool fn_02390e14(void* p) { return true; }

extern "C" bool fn_02390e1c(void* p) { return false; }

extern "C" bool fn_02390e24(void* p) { return false; }

extern "C" bool fn_02390e2c(void*) { return true; }

extern "C" void fn_02390e34(void*) {}

extern "C" void* fn_02390e38(void*, void*) { return 0; }

extern "C" int fn_02390e40(const void*) { return 0; }

extern "C" bool fn_02390e48(void*, void*, void*) { return true; }

extern "C" void* fn_02390e50(const void*) { return 0; }

extern "C" bool fn_02390e58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02390e6c(void*) {}

extern "C" void* fn_02390e70(const void*, unsigned int) { return 0; }

extern "C" bool fn_02390e78(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a380, data_1048a384, data_10096df8, Token,
                            data_10485ed4, data_10486d3c, data_10096de8, Token, data_10485ed0,
                            data_10486d38, data_10096dd8);

extern "C" bool fn_02390e80(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02390f3c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_02391070(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023910c4(void* p) { return true; }

extern "C" unsigned data_104be2e0;

extern "C" float data_104be2e4;

extern "C" float data_104be2e8;

extern "C" unsigned data_104be2ec;

extern "C" const float data_10096f74;

extern "C" const float data_10096f78;

extern "C" void fn_02391500() {
    data_104be2e0 = 0;
    data_104be2e4 = data_10096f74;
    data_104be2e8 = data_10096f78;
    data_104be2ec = 0x8004efu;
}

extern "C" bool fn_02391540(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239154c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02391558(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02391564(void* p) { return false; }

extern "C" bool fn_0239156c(void* p) { return false; }

extern "C" bool fn_02391574(void* p) { return true; }

extern "C" bool fn_0239157c(void* p) { return false; }

extern "C" bool fn_02391584(void* p) { return false; }

extern "C" bool fn_0239158c(void* p) { return true; }

extern "C" void* fn_02391598(void*, void*) { return 0; }

extern "C" int fn_023915a0(const void*) { return 0; }

extern "C" bool fn_023915a8(void* p) { return true; }

extern "C" void* fn_023915b0(const void*) { return 0; }

extern "C" bool fn_023915b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023915cc(void*) {}

extern "C" void* fn_023915d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023915d8(void*, const void*) { return true; }
