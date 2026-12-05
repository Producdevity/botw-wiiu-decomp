#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0221d928(void*, const void*);

extern "C" unsigned char data_10055bf8[];

extern "C" void* fn_02212a94(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_0221d928(storage, arg);
    *(const void**)((char*)storage + 12) = data_10055bf8;
    return storage;
}

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_02212af8(void* object, unsigned flags) {
    teardown::destroy<fn_0221d998, 0, 0>(object, flags);
}

extern "C" unsigned data_104ace4c;

extern "C" float data_104ace50;

extern "C" float data_104ace54;

extern "C" unsigned data_104ace58;

extern "C" const float data_10055bf0;

extern "C" const float data_10055bf4;

extern "C" void fn_02212c08() {
    data_104ace4c = 0;
    data_104ace50 = data_10055bf0;
    data_104ace54 = data_10055bf4;
    data_104ace58 = 0x8004efu;
}

extern "C" bool fn_02212c48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02212c54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02212c60(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02212c6c(void*) { return false; }

extern "C" bool fn_02212c74(void*) { return false; }

extern "C" bool fn_02212c7c(void* p) { return true; }

extern "C" bool fn_02212c84(void* p) { return false; }

extern "C" bool fn_02212c8c(void*) { return true; }

extern "C" void fn_02212c94(void*) {}

extern "C" void* fn_02212c98(void*, void*) { return 0; }

extern "C" int fn_02212ca0(const void*) { return 0; }

extern "C" bool fn_02212ca8(void*, void*, void*) { return true; }

extern "C" void* fn_02212cb0(const void*) { return 0; }

extern "C" bool fn_02212cb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02212ccc(void*) {}

extern "C" void* fn_02212cd0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02212cd8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488c18, data_10488c1c, data_10055be0, Pointer,
                            data_10487c80, data_10487c84, data_10055bd0, Pointer, data_10485ed4,
                            data_10486d3c, data_10055bc0, Pointer, data_10485ed0, data_10486d38,
                            data_10055bb0);

extern "C" bool fn_02212ce0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
