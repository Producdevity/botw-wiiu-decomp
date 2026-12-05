#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022e75e8(void*, const void*);

extern "C" unsigned char data_1007a474[];

extern "C" void* fn_022e7f14(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(132);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022e75e8(storage, a);
    *(const void**)((char*)storage + 12) = data_1007a474;
    *(unsigned*)((char*)storage + 128) = 0;
    return storage;
}

extern "C" void fn_022e764c(void* object, unsigned flags);

extern "C" void fn_022e7f80(void* object, unsigned flags) {
    teardown::destroy<fn_022e764c, 0, 0>(object, flags);
}

extern "C" bool fn_022e8a30(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_022e8a74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e8a80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e8a8c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e8a98(void*) { return false; }

extern "C" bool fn_022e8aa0(void*) { return false; }

extern "C" bool fn_022e8aa8(void* p) { return false; }

extern "C" bool fn_022e8ab0(void* p) { return false; }

extern "C" bool fn_022e8ab8(void*) { return true; }

extern "C" void fn_022e8ac0(void*) {}

extern "C" void* fn_022e8ac4(void*, void*) { return 0; }

extern "C" int fn_022e8acc(const void*) { return 0; }

extern "C" bool fn_022e8ad4(void*, void*, void*) { return true; }

extern "C" void* fn_022e8adc(const void*) { return 0; }

extern "C" bool fn_022e8ae4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e8af8(void*) {}

extern "C" void* fn_022e8afc(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e8c94(void*, const void*) { return true; }

extern "C" unsigned fn_022e8ca0(void* p) { return *(unsigned*)((char*)p + 124); }

DECLARE_RUNTIME_TYPE_CHAIN7(LookAtObjectSeachAwarenessRuntimeType, Token, data_104899b8,
                            data_104899b4, data_1007a428, Token, data_104899ac, data_104899b0,
                            data_1007a418, Pointer, data_104899a4, data_104899a8, data_1007a408,
                            Token, data_1048999c, data_104899a0, data_1007a3f8, Token,
                            data_10487130, data_10487158, data_1007a3d8, Pointer, data_10485ed4,
                            data_10486d3c, data_1007a3c8, Token, data_10485ed0, data_10486d38,
                            data_1007a3b8);

extern "C" bool fn_022e8ca8(const void*, const RuntimeTag* other) {
    return LookAtObjectSeachAwarenessRuntimeType::isDerivedFrom(other);
}
