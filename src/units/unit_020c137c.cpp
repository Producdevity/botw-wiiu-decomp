#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023455c0(void*, const void*);

extern "C" unsigned char data_10016cfc[];

extern "C" void* fn_020c0ff0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_023455c0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10016cfc;
    return storage;
}

extern "C" bool fn_020c1054(void*, void*) { return true; }

extern "C" void fn_02345624(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" float data_10016cf0;

extern "C" int data_10016cf4;

extern "C" void fn_020c105c(void* object, void* context) {
    float value = data_10016cf0;
    fn_037946f0(object, (int)&data_10016cf4, 0, 0, 0, value);
    fn_02345624(object, context);
}

extern "C" bool fn_020c10c8(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_020c10d4(void*) { return false; }

extern "C" bool fn_020c10dc(void*) { return false; }

extern "C" bool fn_020c10e4(void* p) { return true; }

extern "C" bool fn_020c10ec(void* p) { return false; }

extern "C" bool fn_020c10f4(void* p) { return false; }

extern "C" bool fn_020c10fc(void*) { return true; }

extern "C" void fn_020c1104(void*) {}

extern "C" void* fn_020c1108(void*, void*) { return 0; }

extern "C" int fn_020c1110(const void*) { return 0; }

extern "C" bool fn_020c1118(void*, void*, void*) { return true; }

extern "C" void* fn_020c1120(const void*) { return 0; }

extern "C" bool fn_020c1128(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c113c(void*) {}

extern "C" void* fn_020c1140(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c1148(void*, const void*) { return true; }

extern "C" bool fn_020c1320(void* p) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020c1328(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}
