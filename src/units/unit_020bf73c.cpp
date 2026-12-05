#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_020bf62c(void* p) { return (char*)p + 16; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0236ff5c(void*, const void*);

extern "C" unsigned char data_10016920[];

extern "C" void* fn_020bf634(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_0236ff5c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10016920;
    return storage;
}

extern "C" void fn_0236fffc(void* object, unsigned flags);

extern "C" void fn_020bf698(void* object, unsigned flags) {
    teardown::destroy<fn_0236fffc, 0, 0>(object, flags);
}

extern "C" unsigned data_1049d520;

extern "C" float data_1049d524;

extern "C" float data_1049d528;

extern "C" unsigned data_1049d52c;

extern "C" const float data_10016918;

extern "C" const float data_1001691c;

extern "C" void fn_020bf73c() {
    data_1049d520 = 0;
    data_1049d524 = data_10016918;
    data_1049d528 = data_1001691c;
    data_1049d52c = 0x8004efu;
}

extern "C" bool fn_020bf77c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020bf788(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020bf794(void*) { return false; }

extern "C" bool fn_020bf79c(void*) { return false; }

extern "C" bool fn_020bf7a4(void* p) { return true; }

extern "C" bool fn_020bf7ac(void* p) { return false; }

extern "C" bool fn_020bf7b4(void* p) { return false; }

extern "C" bool fn_020bf7bc(void*) { return true; }

extern "C" void fn_020bf7c4(void*) {}

extern "C" void* fn_020bf7c8(void*, void*) { return 0; }

extern "C" int fn_020bf7d0(const void*) { return 0; }

extern "C" bool fn_020bf7d8(void*, void*, void*) { return true; }

extern "C" void* fn_020bf7e0(const void*) { return 0; }

extern "C" bool fn_020bf7e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020bf7fc(void*) {}

extern "C" void* fn_020bf800(const void*, unsigned int) { return 0; }

extern "C" bool fn_020bf808(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048737c, data_10487380, data_10016908, Pointer,
                            data_10487374, data_10487378, data_100168f8, Pointer, data_10485ed4,
                            data_10486d3c, data_100168e8, Pointer, data_10485ed0, data_10486d38,
                            data_100168d8);

extern "C" bool fn_020bf810(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
