#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100722ec[];

extern "C" void* fn_022ab110(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100722ec;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022ab174(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_0307dea4(void* context);

extern "C" int fn_022ab1c8(void* context) {
    fn_0307dea4(context);
    return true;
}

extern "C" bool fn_022ab1ec(void*, void*) { return true; }

extern "C" bool fn_022ab40c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ab418(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ab424(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ab430(void*) { return false; }

extern "C" bool fn_022ab438(void*) { return false; }

extern "C" void fn_022ab444(void*) {}

extern "C" bool fn_022ab448(void* p) { return false; }

extern "C" bool fn_022ab450(void* p) { return false; }

extern "C" bool fn_022ab458(void*) { return true; }

extern "C" void fn_022ab460(void*) {}

extern "C" void* fn_022ab464(void*, void*) { return 0; }

extern "C" int fn_022ab46c(const void*) { return 0; }

extern "C" bool fn_022ab474(void*, void*, void*) { return true; }

extern "C" void* fn_022ab47c(const void*) { return 0; }

extern "C" bool fn_022ab484(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ab498(void*) {}

extern "C" void* fn_022ab49c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ab4a8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489690, data_10489694, data_100722c8, Token,
                            data_10485ed4, data_10486d3c, data_100722b8, Token, data_10485ed0,
                            data_10486d38, data_100722a8);

extern "C" bool fn_022ab4b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
