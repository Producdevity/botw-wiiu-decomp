#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021cc944(void*, const void*);

extern "C" unsigned char data_1003793c[];

extern "C" void* fn_0217df34(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021cc944(storage, a);
    *(const void**)((char*)storage + 12) = data_1003793c;
    *(unsigned*)((char*)storage + 76) = 0;
    return storage;
}

extern "C" void fn_021cca40(void* object, unsigned flags);

extern "C" void fn_0217dfa0(void* object, unsigned flags) {
    teardown::destroy<fn_021cca40, 0, 0>(object, flags);
}

extern "C" unsigned data_104a5950;

extern "C" float data_104a5954;

extern "C" float data_104a5958;

extern "C" unsigned data_104a595c;

extern "C" const float data_10037934;

extern "C" const float data_10037938;

extern "C" void fn_0217e300() {
    data_104a5950 = 0;
    data_104a5954 = data_10037934;
    data_104a5958 = data_10037938;
    data_104a595c = 0x8004efu;
}

extern "C" bool fn_0217e340(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0217e384(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0217e390(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0217e39c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0217e3a8(void* p) { return false; }

extern "C" bool fn_0217e3b0(void* p) { return false; }

extern "C" bool fn_0217e3b8(void* p) { return true; }

extern "C" bool fn_0217e3c0(void* p) { return false; }

extern "C" bool fn_0217e3c8(void* p) { return false; }

extern "C" bool fn_0217e3d0(void* p) { return true; }

extern "C" void* fn_0217e3dc(void*, void*) { return 0; }

extern "C" int fn_0217e3e4(const void*) { return 0; }

extern "C" bool fn_0217e3ec(void* p) { return true; }

extern "C" void* fn_0217e3f4(const void*) { return 0; }

extern "C" bool fn_0217e3fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0217e410(void*) {}

extern "C" void* fn_0217e414(const void*, unsigned int) { return 0; }

extern "C" bool fn_0217e5ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104880c8, data_104880cc, data_100378d0, Pointer,
                            data_104880c0, data_104880c4, data_100378c0, Pointer, data_10485ed4,
                            data_10486d3c, data_100378b0, Pointer, data_10485ed0, data_10486d38,
                            data_100378a0);

extern "C" bool fn_0217e5b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
