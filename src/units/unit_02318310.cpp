#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10083f94[];

extern "C" void* fn_02318208(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10083f94;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231826c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void* fn_03076b58(void* self);

extern "C" void fn_0307670c();

extern "C" bool fn_023182c0(void* self) {
    if (!fn_03076b58(self)) {
        fn_0307670c();
        return true;
    }
    return false;
}

extern "C" bool fn_02318304(void*, void*) { return true; }

extern "C" bool fn_02318524(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02318530(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231853c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02318548(void*) { return false; }

extern "C" bool fn_02318550(void*) { return false; }

extern "C" void fn_0231855c(void*) {}

extern "C" bool fn_02318560(void* p) { return false; }

extern "C" bool fn_02318568(void* p) { return false; }

extern "C" bool fn_02318570(void*) { return true; }

extern "C" void fn_02318578(void*) {}

extern "C" void* fn_0231857c(void*, void*) { return 0; }

extern "C" int fn_02318584(const void*) { return 0; }

extern "C" bool fn_0231858c(void*, void*, void*) { return true; }

extern "C" void* fn_02318594(const void*) { return 0; }

extern "C" bool fn_0231859c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023185b0(void*) {}

extern "C" void* fn_023185b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023185c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d40, data_10489d44, data_10083f70, Token,
                            data_10485ed4, data_10486d3c, data_10083f60, Token, data_10485ed0,
                            data_10486d38, data_10083f50);

extern "C" bool fn_023185c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
