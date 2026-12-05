#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0246982c(void*, const void*);

extern "C" unsigned char data_100bd904[];

extern "C" void* fn_0246a548(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_0246982c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100bd904;
    return storage;
}

extern "C" void fn_024698d8(void* object, unsigned flags);

extern "C" void fn_0246a5ac(void* object, unsigned flags) {
    teardown::destroy<fn_024698d8, 0, 0>(object, flags);
}

extern "C" unsigned data_104c9068;

extern "C" float data_104c906c;

extern "C" float data_104c9070;

extern "C" unsigned data_104c9074;

extern "C" const float data_100bd8fc;

extern "C" const float data_100bd900;

extern "C" void fn_0246a740() {
    data_104c9068 = 0;
    data_104c906c = data_100bd8fc;
    data_104c9070 = data_100bd900;
    data_104c9074 = 0x8004efu;
}

extern "C" bool fn_0246a780(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0246a78c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0246a798(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0246a7a4(void*) { return false; }

extern "C" bool fn_0246a7ac(void*) { return false; }

extern "C" bool fn_0246a7b4(void* p) { return true; }

extern "C" bool fn_0246a7bc(void* p) { return false; }

extern "C" bool fn_0246a7c4(void* p) { return false; }

extern "C" bool fn_0246a7cc(void*) { return true; }

extern "C" void fn_0246a7d4(void*) {}

extern "C" void* fn_0246a7d8(void*, void*) { return 0; }

extern "C" int fn_0246a7e0(const void*) { return 0; }

extern "C" bool fn_0246a7e8(void*, void*, void*) { return true; }

extern "C" void* fn_0246a7f0(const void*) { return 0; }

extern "C" bool fn_0246a7f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0246a80c(void*) {}

extern "C" void* fn_0246a810(const void*, unsigned int) { return 0; }

extern "C" bool fn_0246a818(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b030, data_1048b034, data_100bd8e4, Pointer,
                            data_1048b02c, data_1048b028, data_100bd8d4, Pointer, data_10485ed4,
                            data_10486d3c, data_100bd8c4, Pointer, data_10485ed0, data_10486d38,
                            data_100bd8b4);

extern "C" bool fn_0246a820(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
