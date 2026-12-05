#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10075ea4[];

extern "C" void* fn_022c838c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10075ea4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022c83f0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022c8444(void*, void*) { return true; }

extern "C" void fn_022c8508(void*) {}

extern "C" unsigned data_104b3cb8;

extern "C" float data_104b3cbc;

extern "C" float data_104b3cc0;

extern "C" unsigned data_104b3cc4;

extern "C" const float data_10075e9c;

extern "C" const float data_10075ea0;

extern "C" void fn_022c8510() {
    data_104b3cb8 = 0;
    data_104b3cbc = data_10075e9c;
    data_104b3cc0 = data_10075ea0;
    data_104b3cc4 = 0x8004efu;
}

extern "C" bool fn_022c8550(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c855c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c8568(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022c8574(void*) { return false; }

extern "C" bool fn_022c857c(void*) { return false; }

extern "C" bool fn_022c8584(void* p) { return true; }

extern "C" bool fn_022c858c(void* p) { return false; }

extern "C" bool fn_022c8594(void* p) { return false; }

extern "C" bool fn_022c859c(void*) { return true; }

extern "C" void fn_022c85a4(void*) {}

extern "C" void* fn_022c85a8(void*, void*) { return 0; }

extern "C" int fn_022c85b0(const void*) { return 0; }

extern "C" bool fn_022c85b8(void*, void*, void*) { return true; }

extern "C" void* fn_022c85c0(const void*) { return 0; }

extern "C" bool fn_022c85c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c85dc(void*) {}

extern "C" void* fn_022c85e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c85e8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489860, data_10489864, data_10075e8c, Token,
                            data_10485ed4, data_10486d3c, data_10075e7c, Token, data_10485ed0,
                            data_10486d38, data_10075e6c);

extern "C" bool fn_022c85f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
