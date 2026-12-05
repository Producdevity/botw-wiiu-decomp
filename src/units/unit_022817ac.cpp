#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02281d44(void*, const void*);

extern "C" unsigned char data_1006c0ec[];

extern "C" void* fn_02281328(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(112);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02281d44(storage, a);
    *(const void**)((char*)storage + 12) = data_1006c0ec;
    *(unsigned*)((char*)storage + 104) = 0;
    *(unsigned*)((char*)storage + 108) = 0;
    return storage;
}

extern "C" void fn_02281e58(void* object, unsigned flags);

extern "C" void fn_02281398(void* object, unsigned flags) {
    teardown::destroy<fn_02281e58, 0, 0>(object, flags);
}

extern "C" unsigned data_104b2898;

extern "C" float data_104b289c;

extern "C" float data_104b28a0;

extern "C" unsigned data_104b28a4;

extern "C" const float data_1006c0e4;

extern "C" const float data_1006c0e8;

extern "C" void fn_022817ac() {
    data_104b2898 = 0;
    data_104b289c = data_1006c0e4;
    data_104b28a0 = data_1006c0e8;
    data_104b28a4 = 0x8004efu;
}

extern "C" bool fn_022817ec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02281830(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02281874(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02281880(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0228188c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02281898(void*) { return false; }

extern "C" bool fn_022818a0(void*) { return false; }

extern "C" bool fn_022818a8(void* p) { return true; }

extern "C" bool fn_022818b0(void* p) { return false; }

extern "C" bool fn_022818b8(void* p) { return false; }

extern "C" bool fn_022818c0(void*) { return true; }

extern "C" void fn_022818c8(void*) {}

extern "C" void* fn_022818cc(void*, void*) { return 0; }

extern "C" int fn_022818d4(const void*) { return 0; }

extern "C" bool fn_022818dc(void*, void*, void*) { return true; }

extern "C" void* fn_022818e4(const void*) { return 0; }

extern "C" bool fn_022818ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02281900(void*) {}

extern "C" void* fn_02281904(const void*, unsigned int) { return 0; }

extern "C" bool fn_02281c2c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489430, data_10489434, data_1006c0b8, Pointer,
                            data_10487478, data_1048747c, data_1006c0a8, Pointer, data_10485ed4,
                            data_10486d3c, data_1006c098, Pointer, data_10485ed0, data_10486d38,
                            data_1006c088);

extern "C" bool fn_02281c34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
