#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0239a0ec(void*, const void*);

extern "C" unsigned char data_10099444[];

extern "C" void* fn_0239c8c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0239a0ec(storage, a);
    *(const void**)((char*)storage + 12) = data_10099444;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_0239a158(void* object, unsigned flags);

extern "C" void fn_0239c92c(void* object, unsigned flags) {
    teardown::destroy<fn_0239a158, 0, 0>(object, flags);
}

extern "C" unsigned data_104befd4;

extern "C" float data_104befd8;

extern "C" float data_104befdc;

extern "C" unsigned data_104befe0;

extern "C" const float data_1009943c;

extern "C" const float data_10099440;

extern "C" void fn_0239cb68() {
    data_104befd4 = 0;
    data_104befd8 = data_1009943c;
    data_104befdc = data_10099440;
    data_104befe0 = 0x8004efu;
}

extern "C" bool fn_0239cba8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0239cbec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239cbf8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0239cc04(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239cc10(void* p) { return false; }

extern "C" bool fn_0239cc18(void* p) { return false; }

extern "C" bool fn_0239cc20(void* p) { return true; }

extern "C" bool fn_0239cc28(void* p) { return false; }

extern "C" bool fn_0239cc30(void* p) { return false; }

extern "C" bool fn_0239cc38(void* p) { return true; }

extern "C" void* fn_0239cc44(void*, void*) { return 0; }

extern "C" int fn_0239cc4c(const void*) { return 0; }

extern "C" bool fn_0239cc54(void* p) { return true; }

extern "C" void* fn_0239cc5c(const void*) { return 0; }

extern "C" bool fn_0239cc64(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239cc78(void*) {}

extern "C" void* fn_0239cc7c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239ce14(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a454, data_1048a458, data_10099420, Pointer,
                            data_1048a41c, data_1048a420, data_10099410, Pointer, data_10485ed4,
                            data_10486d3c, data_10099400, Pointer, data_10485ed0, data_10486d38,
                            data_100993f0);

extern "C" bool fn_0239ce1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
