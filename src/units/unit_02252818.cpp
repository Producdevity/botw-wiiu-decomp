#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02253254(void*, const void*);

extern "C" unsigned char data_100621f4[];

extern "C" void* fn_022526b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_02253254(storage, arg);
    *(const void**)((char*)storage + 12) = data_100621f4;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02252714(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_104afffc;

extern "C" float data_104b0000;

extern "C" float data_104b0004;

extern "C" unsigned data_104b0008;

extern "C" const float data_100621ec;

extern "C" const float data_100621f0;

extern "C" void fn_02252818() {
    data_104afffc = 0;
    data_104b0000 = data_100621ec;
    data_104b0004 = data_100621f0;
    data_104b0008 = 0x8004efu;
}

extern "C" bool fn_02252858(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02252864(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02252870(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225287c(void*) { return false; }

extern "C" bool fn_02252884(void*) { return false; }

extern "C" bool fn_0225288c(void* p) { return true; }

extern "C" bool fn_02252894(void* p) { return false; }

extern "C" bool fn_0225289c(void* p) { return false; }

extern "C" bool fn_022528a4(void*) { return true; }

extern "C" void fn_022528ac(void*) {}

extern "C" void* fn_022528b0(void*, void*) { return 0; }

extern "C" int fn_022528b8(const void*) { return 0; }

extern "C" bool fn_022528c0(void*, void*, void*) { return true; }

extern "C" void* fn_022528c8(const void*) { return 0; }

extern "C" bool fn_022528d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022528e4(void*) {}

extern "C" void* fn_022528e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022528f0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489050, data_10489054, data_100621cc, Pointer,
                            data_10489048, data_1048904c, data_100621bc, Pointer, data_10485ed4,
                            data_10486d3c, data_100621ac, Pointer, data_10485ed0, data_10486d38,
                            data_1006219c);

extern "C" bool fn_022528f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
