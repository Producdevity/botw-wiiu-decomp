#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02091988(void*, const void*);

extern "C" unsigned char data_100124ec[];

extern "C" void* fn_02092870(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02091988(storage, arg);
    *(const void**)((char*)storage + 12) = data_100124ec;
    return storage;
}

extern "C" void fn_020919f4(void* object, unsigned flags);

extern "C" void fn_020928d4(void* object, unsigned flags) {
    teardown::destroy<fn_020919f4, 0, 0>(object, flags);
}

extern "C" bool fn_02092cb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02092cc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02092cd0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02092cdc(void*) { return false; }

extern "C" bool fn_02092ce4(void*) { return false; }

extern "C" bool fn_02092cec(void* p) { return false; }

extern "C" bool fn_02092cf4(void* p) { return false; }

extern "C" bool fn_02092cfc(void*) { return true; }

extern "C" void fn_02092d04(void*) {}

extern "C" void* fn_02092d08(void*, void*) { return 0; }

extern "C" int fn_02092d10(const void*) { return 0; }

extern "C" bool fn_02092d18(void*, void*, void*) { return true; }

extern "C" void* fn_02092d20(const void*) { return 0; }

extern "C" bool fn_02092d28(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02092d3c(void*) {}

extern "C" void* fn_02092d40(const void*, unsigned int) { return 0; }

extern "C" bool fn_02092d48(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104871ac, data_104871b0, data_10012498, Pointer,
                            data_10486e14, data_10486e18, data_10012488, Pointer, data_10485ed4,
                            data_10486d3c, data_10012478, Pointer, data_10485ed0, data_10486d38,
                            data_10012468);

extern "C" bool fn_02092d50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
