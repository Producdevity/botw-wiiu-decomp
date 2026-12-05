#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021d54c0(void* object, unsigned flags);

extern "C" void fn_021d7ce4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_021d54c0, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021d80fc(void*, const void*);

extern "C" unsigned char data_10047f88[];

extern "C" void* fn_021d7d38(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    fn_021d80fc(storage, arg);
    *(const void**)((char*)storage + 12) = data_10047f88;
    return storage;
}

extern "C" void fn_021d81a8(void* object, unsigned flags);

extern "C" void fn_021d7d9c(void* object, unsigned flags) {
    teardown::destroy<fn_021d81a8, 0, 0>(object, flags);
}

typedef int s32;

typedef float f32;

extern "C" void fn_021d830c(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_10047f74;

extern "C" s32 data_10047f78;

extern "C" void fn_021d7df4(void* object) {
    fn_021d830c(object);
    fn_037946f0(object, (s32)&data_10047f78, 0, 0, 0, data_10047f74);
}

extern "C" void fn_021d8494(void*);

extern "C" void fn_021d7ec4(int value) { fn_021d8494((void*)value); }

extern "C" unsigned data_104aa17c;

extern "C" float data_104aa180;

extern "C" float data_104aa184;

extern "C" unsigned data_104aa188;

extern "C" const float data_10047f80;

extern "C" const float data_10047f84;

extern "C" void fn_021d7f1c() {
    data_104aa17c = 0;
    data_104aa180 = data_10047f80;
    data_104aa184 = data_10047f84;
    data_104aa188 = 0x8004efu;
}

extern "C" bool fn_021d7f5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d7f68(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d7f74(void* p) { return false; }

extern "C" bool fn_021d7f7c(void* p) { return false; }

extern "C" bool fn_021d7f84(void* p) { return true; }

extern "C" bool fn_021d7f8c(void* p) { return false; }

extern "C" bool fn_021d7f94(void* p) { return false; }

extern "C" bool fn_021d7f9c(void* p) { return true; }

extern "C" void* fn_021d7fa8(void*, void*) { return 0; }

extern "C" int fn_021d7fb0(const void*) { return 0; }

extern "C" bool fn_021d7fb8(void* p) { return true; }

extern "C" void* fn_021d7fc0(const void*) { return 0; }

extern "C" bool fn_021d7fc8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d7fdc(void*) {}

extern "C" void* fn_021d7fe0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d7fe8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104886bc, data_104886c0, data_10047f64, Pointer,
                            data_10488680, data_1048867c, data_10047f54, Pointer, data_10485ed4,
                            data_10486d3c, data_10047f44, Pointer, data_10485ed0, data_10486d38,
                            data_10047f34);

extern "C" bool fn_021d8000(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
