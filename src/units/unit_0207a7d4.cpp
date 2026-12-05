#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021cf6f8(void*, const void*);

extern "C" unsigned char data_1000da44[];

extern "C" void* fn_0207a684(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021cf6f8(storage, a);
    *(const void**)((char*)storage + 12) = data_1000da44;
    *(unsigned*)((char*)storage + 72) = 0;
    *(unsigned*)((char*)storage + 76) = 0;
    return storage;
}

extern "C" void fn_021cf834(void* object, unsigned flags);

extern "C" void fn_0207a6f4(void* object, unsigned flags) {
    teardown::destroy<fn_021cf834, 0, 0>(object, flags);
}

extern "C" unsigned char data_1000da24[];

extern "C" unsigned char data_1000da2c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021cffb4(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0207a758(void* self) {
    SafeString key;
    if (true) {
        fn_021cffb4(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000da24;
        fn_030e9b44(self, (char*)self + 72, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000da2c;
    }
    fn_030e9b44(self, (char*)self + 76, &key);
}

extern "C" unsigned data_1049b918;

extern "C" float data_1049b91c;

extern "C" float data_1049b920;

extern "C" unsigned data_1049b924;

extern "C" const float data_1000da3c;

extern "C" const float data_1000da40;

extern "C" void fn_0207a7d4() {
    data_1049b918 = 0;
    data_1049b91c = data_1000da3c;
    data_1049b920 = data_1000da40;
    data_1049b924 = 0x8004efu;
}

extern "C" bool fn_0207a814(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207a820(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0207a82c(void*) { return false; }

extern "C" bool fn_0207a834(void*) { return false; }

extern "C" bool fn_0207a83c(void*) { return true; }

extern "C" bool fn_0207a844(void*) { return false; }

extern "C" bool fn_0207a84c(void*) { return false; }

extern "C" bool fn_0207a854(void*) { return true; }

extern "C" void fn_0207a85c(void*) {}

extern "C" void* fn_0207a860(void*, void*) { return 0; }

extern "C" int fn_0207a868(const void*) { return 0; }

extern "C" bool fn_0207a870(void*, void*, void*) { return true; }

extern "C" void* fn_0207a878(const void*) { return 0; }

extern "C" bool fn_0207a880(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207a894(void*) {}

extern "C" void* fn_0207a898(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207a8a0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486f24, data_10486f28, data_1000da14, Pointer,
                            data_10486f1c, data_10486f20, data_1000da04, Pointer, data_10485ed4,
                            data_10486d3c, data_1000d9f4, Pointer, data_10485ed0, data_10486d38,
                            data_1000d9e4);

extern "C" bool fn_0207a8a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
