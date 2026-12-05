#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000cef0[];

extern "C" void* fn_02076788(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1000cef0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020767ec(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02076840(void*, void*) { return true; }

extern "C" void fn_0207685c(void*) {}

extern "C" unsigned data_1049b5e0;

extern "C" float data_1049b5e4;

extern "C" float data_1049b5e8;

extern "C" unsigned data_1049b5ec;

extern "C" const float data_1000cee8;

extern "C" const float data_1000ceec;

extern "C" void fn_02076864() {
    data_1049b5e0 = 0;
    data_1049b5e4 = data_1000cee8;
    data_1049b5e8 = data_1000ceec;
    data_1049b5ec = 0x8004efu;
}

extern "C" bool fn_020768a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020768b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020768bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020768c8(void*) { return false; }

extern "C" bool fn_020768d0(void*) { return false; }

extern "C" bool fn_020768d8(void*) { return true; }

extern "C" bool fn_020768e0(void*) { return false; }

extern "C" bool fn_020768e8(void*) { return false; }

extern "C" bool fn_020768f0(void*) { return true; }

extern "C" void fn_020768f8(void*) {}

extern "C" void* fn_020768fc(void*, void*) { return 0; }

extern "C" int fn_02076904(const void*) { return 0; }

extern "C" bool fn_0207690c(void*, void*, void*) { return true; }

extern "C" void* fn_02076914(const void*) { return 0; }

extern "C" bool fn_0207691c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02076930(void*) {}

extern "C" void* fn_02076934(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207693c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486ebc, data_10486ec0, data_1000ced8, Token,
                            data_10485ed4, data_10486d3c, data_1000cec8, Token, data_10485ed0,
                            data_10486d38, data_1000ceb8);

extern "C" bool fn_02076944(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
