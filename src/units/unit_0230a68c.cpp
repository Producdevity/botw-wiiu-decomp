#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10081260[];

extern "C" void* fn_0230a590(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10081260;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0230a5f4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0230a680(void*, void*) { return true; }

extern "C" bool fn_0230ada4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230adb0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230adbc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0230adc8(void*) { return false; }

extern "C" bool fn_0230add0(void*) { return false; }

extern "C" void fn_0230addc(void*) {}

extern "C" bool fn_0230ade0(void* p) { return false; }

extern "C" bool fn_0230ade8(void* p) { return false; }

extern "C" bool fn_0230adf0(void*) { return true; }

extern "C" void fn_0230adf8(void*) {}

extern "C" void* fn_0230adfc(void*, void*) { return 0; }

extern "C" int fn_0230ae04(const void*) { return 0; }

extern "C" bool fn_0230ae0c(void*, void*, void*) { return true; }

extern "C" void* fn_0230ae14(const void*) { return 0; }

extern "C" bool fn_0230ae1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230ae30(void*) {}

extern "C" void* fn_0230ae34(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230ae40(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489c48, data_10489c4c, data_1008105c, Token,
                            data_10485ed4, data_10486d3c, data_1008104c, Token, data_10485ed0,
                            data_10486d38, data_1008103c);

extern "C" bool fn_0230ae48(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
