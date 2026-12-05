#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022e4748(void*, const void*);

extern "C" unsigned char data_10078e7c[];

extern "C" void* fn_022e0c68(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_022e4748(storage, arg);
    *(const void**)((char*)storage + 12) = data_10078e7c;
    return storage;
}

extern "C" void fn_022e48b4(void* object, unsigned flags);

extern "C" void fn_022e0ccc(void* object, unsigned flags) {
    teardown::destroy<fn_022e48b4, 0, 0>(object, flags);
}

extern "C" unsigned data_104b5200;

extern "C" float data_104b5204;

extern "C" float data_104b5208;

extern "C" unsigned data_104b520c;

extern "C" const float data_10078e74;

extern "C" const float data_10078e78;

extern "C" void fn_022e0d8c() {
    data_104b5200 = 0;
    data_104b5204 = data_10078e74;
    data_104b5208 = data_10078e78;
    data_104b520c = 0x8004efu;
}

extern "C" bool fn_022e0dcc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e0dd8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e0de4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e0df0(void*) { return false; }

extern "C" bool fn_022e0df8(void*) { return false; }

extern "C" bool fn_022e0e00(void* p) { return true; }

extern "C" bool fn_022e0e08(void* p) { return false; }

extern "C" bool fn_022e0e10(void* p) { return false; }

extern "C" bool fn_022e0e18(void*) { return true; }

extern "C" void fn_022e0e20(void*) {}

extern "C" void* fn_022e0e24(void*, void*) { return 0; }

extern "C" int fn_022e0e2c(const void*) { return 0; }

extern "C" bool fn_022e0e34(void*, void*, void*) { return true; }

extern "C" void* fn_022e0e3c(const void*) { return 0; }

extern "C" bool fn_022e0e44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e0e58(void*) {}

extern "C" void* fn_022e0e5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e0e64(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489954, data_10489958, data_10078e64, Pointer,
                            data_1048994c, data_10489950, data_10078e54, Pointer, data_10485ed4,
                            data_10486d3c, data_10078e44, Pointer, data_10485ed0, data_10486d38,
                            data_10078e34);

extern "C" bool fn_022e0e6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
