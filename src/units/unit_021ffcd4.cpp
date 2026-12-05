#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021ffeb0(void*, const void*);

extern "C" unsigned char data_1005157c[];

extern "C" void* fn_021ffbd0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    fn_021ffeb0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1005157c;
    return storage;
}

extern "C" void fn_021fffd0(void* object, unsigned flags);

extern "C" void fn_021ffc34(void* object, unsigned flags) {
    teardown::destroy<fn_021fffd0, 0, 0>(object, flags);
}

extern "C" unsigned data_104ac07c;

extern "C" float data_104ac080;

extern "C" float data_104ac084;

extern "C" unsigned data_104ac088;

extern "C" const float data_10051574;

extern "C" const float data_10051578;

extern "C" void fn_021ffcd4() {
    data_104ac07c = 0;
    data_104ac080 = data_10051574;
    data_104ac084 = data_10051578;
    data_104ac088 = 0x8004efu;
}

extern "C" bool fn_021ffd14(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ffd20(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ffd2c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ffd38(void*) { return false; }

extern "C" bool fn_021ffd40(void*) { return false; }

extern "C" bool fn_021ffd48(void* p) { return true; }

extern "C" bool fn_021ffd50(void* p) { return false; }

extern "C" bool fn_021ffd58(void* p) { return false; }

extern "C" bool fn_021ffd60(void*) { return true; }

extern "C" void fn_021ffd68(void*) {}

extern "C" void* fn_021ffd6c(void*, void*) { return 0; }

extern "C" int fn_021ffd74(const void*) { return 0; }

extern "C" bool fn_021ffd7c(void*, void*, void*) { return true; }

extern "C" void* fn_021ffd84(const void*) { return 0; }

extern "C" bool fn_021ffd8c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ffda0(void*) {}

extern "C" void* fn_021ffda4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ffdac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488a74, data_10488a78, data_10051564, Pointer,
                            data_104888cc, data_104888d0, data_10051554, Pointer, data_10485ed4,
                            data_10486d3c, data_10051544, Pointer, data_10485ed0, data_10486d38,
                            data_10051534);

extern "C" bool fn_021ffdb4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
