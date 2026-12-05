#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_032ca7cc(void*, const void*);

extern "C" unsigned char data_10017ff0[];

extern "C" void* fn_020c7d4c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    fn_032ca7cc(storage, arg);
    *(const void**)((char*)storage + 12) = data_10017ff0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020c7db0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_1049da0c;

extern "C" float data_1049da10;

extern "C" float data_1049da14;

extern "C" unsigned data_1049da18;

extern "C" const float data_10017fe8;

extern "C" const float data_10017fec;

extern "C" void fn_020c7e18() {
    data_1049da0c = 0;
    data_1049da10 = data_10017fe8;
    data_1049da14 = data_10017fec;
    data_1049da18 = 0x8004efu;
}

extern "C" bool fn_020c7e58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c7e64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c7e70(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c7e7c(void*) { return false; }

extern "C" bool fn_020c7e84(void*) { return false; }

extern "C" bool fn_020c7e8c(void* p) { return true; }

extern "C" bool fn_020c7e94(void* p) { return false; }

extern "C" bool fn_020c7e9c(void* p) { return false; }

extern "C" bool fn_020c7ea4(void*) { return true; }

extern "C" void fn_020c7eac(void*) {}

extern "C" void* fn_020c7eb0(void*, void*) { return 0; }

extern "C" int fn_020c7eb8(const void*) { return 0; }

extern "C" bool fn_020c7ec0(void*, void*, void*) { return true; }

extern "C" void* fn_020c7ec8(const void*) { return 0; }

extern "C" bool fn_020c7ed0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c7ee4(void*) {}

extern "C" void* fn_020c7ee8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c7ef0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104874c0, data_104874c4, data_10017fd8, Pointer,
                            data_104874b0, data_104874bc, data_10017fc8, Pointer, data_10485ed4,
                            data_10486d3c, data_10017fb8, Pointer, data_10485ed0, data_10486d38,
                            data_10017fa8);

extern "C" bool fn_020c7ef8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
