#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02187740(void* p) { return false; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_02185210(void* object, unsigned flags);

extern "C" void fn_021878b0(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0xbc);
        fn_02185210(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

typedef unsigned* (*Getter)(void*);

extern "C" bool fn_02187bd4(void* self, void* object) {
    return *((Getter)(*(void* const* const*)object)[11])(object) == 134217885u;
}

extern "C" unsigned data_104a608c;

extern "C" float data_104a6090;

extern "C" float data_104a6094;

extern "C" unsigned data_104a6098;

extern "C" const float data_10039540;

extern "C" const float data_10039544;

extern "C" void fn_02187c1c() {
    data_104a608c = 0;
    data_104a6090 = data_10039540;
    data_104a6094 = data_10039544;
    data_104a6098 = 0x8004efu;
}

extern "C" bool fn_02187c5c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02187ca0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02187cac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02187cb8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02187cc4(void* p) { return false; }

extern "C" bool fn_02187ccc(void* p) { return false; }

extern "C" bool fn_02187cd4(void* p) { return true; }

extern "C" bool fn_02187cdc(void* p) { return true; }

extern "C" void* fn_02187ce8(void*, void*) { return 0; }

extern "C" int fn_02187cf0(const void*) { return 0; }

extern "C" bool fn_02187cf8(void* p) { return true; }

extern "C" void* fn_02187d00(const void*) { return 0; }

extern "C" bool fn_02187d08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02187d1c(void*) {}

extern "C" void* fn_02187d20(const void*, unsigned int) { return 0; }

extern "C" bool fn_02187eb8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488190, data_10488194, data_1003950c, Pointer,
                            data_10488180, data_10488184, data_100394fc, Pointer, data_10485ed4,
                            data_10486d3c, data_100394d4, Pointer, data_10485ed0, data_10486d38,
                            data_100394c4);

extern "C" bool fn_02187ec0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
