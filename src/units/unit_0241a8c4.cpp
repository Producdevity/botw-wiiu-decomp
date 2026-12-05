#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02419aa0(void*, const void*);

extern "C" unsigned char data_100af058[];

extern "C" void* fn_0241a620(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02419aa0(storage, a);
    *(const void**)((char*)storage + 12) = data_100af058;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_02419b50(void* object, unsigned flags);

extern "C" void fn_0241a68c(void* object, unsigned flags) {
    teardown::destroy<fn_02419b50, 0, 0>(object, flags);
}

extern "C" unsigned data_104c6008;

extern "C" float data_104c600c;

extern "C" float data_104c6010;

extern "C" unsigned data_104c6014;

extern "C" const float data_100af050;

extern "C" const float data_100af054;

extern "C" void fn_0241a8c4() {
    data_104c6008 = 0;
    data_104c600c = data_100af050;
    data_104c6010 = data_100af054;
    data_104c6014 = 0x8004efu;
}

extern "C" bool fn_0241a904(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0241a948(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241a954(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0241a960(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0241a96c(void*) { return false; }

extern "C" bool fn_0241a974(void*) { return false; }

extern "C" bool fn_0241a97c(void* p) { return true; }

extern "C" bool fn_0241a984(void* p) { return false; }

extern "C" bool fn_0241a98c(void* p) { return false; }

extern "C" bool fn_0241a994(void*) { return true; }

extern "C" void fn_0241a99c(void*) {}

extern "C" void* fn_0241a9a0(void*, void*) { return 0; }

extern "C" int fn_0241a9a8(const void*) { return 0; }

extern "C" bool fn_0241a9b0(void*, void*, void*) { return true; }

extern "C" void* fn_0241a9b8(const void*) { return 0; }

extern "C" bool fn_0241a9c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241a9d4(void*) {}

extern "C" void* fn_0241a9d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0241ab70(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489014, data_10489018, data_100af034, Pointer,
                            data_1048900c, data_10489010, data_100af024, Pointer, data_10485ed4,
                            data_10486d3c, data_100af014, Pointer, data_10485ed0, data_10486d38,
                            data_100af004);

extern "C" bool fn_0241ab78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
