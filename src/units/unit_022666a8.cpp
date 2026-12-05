#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0214e2f4(void*, const void*);

extern "C" unsigned char data_100663f0[];

extern "C" void* fn_02265f8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(84);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0214e2f4(storage, a);
    *(const void**)((char*)storage + 12) = data_100663f0;
    *(unsigned*)((char*)storage + 76) = 0;
    *(unsigned*)((char*)storage + 80) = 0;
    return storage;
}

extern "C" void fn_0214e3f8(void* object, unsigned flags);

extern "C" void fn_02265ffc(void* object, unsigned flags) {
    teardown::destroy<fn_0214e3f8, 0, 0>(object, flags);
}

typedef int s32;

typedef float f32;

extern "C" void fn_0214e454(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_100663a8;

extern "C" s32 data_100663ac;

extern "C" void fn_02266054(void* object) {
    fn_0214e454(object);
    fn_037946f0(object, (s32)&data_100663ac, 0, 0, 0, data_100663a8);
}

extern "C" void fn_0226665c(void* p, unsigned* q) {
    const unsigned* s = *(const unsigned**)((char*)p + 80);
    q[0] = s[0];
    q[1] = s[1];
    q[2] = s[2];
}

extern "C" unsigned data_104b134c;

extern "C" float data_104b1350;

extern "C" float data_104b1354;

extern "C" unsigned data_104b1358;

extern "C" const float data_100663e8;

extern "C" const float data_100663ec;

extern "C" void fn_022666a8() {
    data_104b134c = 0;
    data_104b1350 = data_100663e8;
    data_104b1354 = data_100663ec;
    data_104b1358 = 0x8004efu;
}

extern "C" bool fn_022666e8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0226672c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02266770(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226677c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02266788(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02266794(void*) { return false; }

extern "C" bool fn_0226679c(void*) { return false; }

extern "C" bool fn_022667a4(void* p) { return true; }

extern "C" bool fn_022667ac(void* p) { return false; }

extern "C" bool fn_022667b4(void* p) { return false; }

extern "C" bool fn_022667bc(void*) { return true; }

extern "C" void fn_022667c4(void*) {}

extern "C" void* fn_022667c8(void*, void*) { return 0; }

extern "C" int fn_022667d0(const void*) { return 0; }

extern "C" bool fn_022667d8(void*, void*, void*) { return true; }

extern "C" void* fn_022667e0(const void*) { return 0; }

extern "C" bool fn_022667e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022667fc(void*) {}

extern "C" void* fn_02266800(const void*, unsigned int) { return 0; }

extern "C" bool fn_02266b28(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104891e4, data_104891e8, data_10066398, Pointer,
                            data_10487d74, data_10487d70, data_10066388, Pointer, data_10485ed4,
                            data_10486d3c, data_10066378, Pointer, data_10485ed0, data_10486d38,
                            data_10066368);

extern "C" bool fn_02266b30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
