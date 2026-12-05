#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct Opaque_021866a8;

extern "C" void fn_021866a8(Opaque_021866a8* object, unsigned flags);

extern "C" void fn_02184c00(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0xa4);
        fn_021866a8(static_cast<Opaque_021866a8*>(object), 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_104a5f0c;

extern "C" float data_104a5f10;

extern "C" float data_104a5f14;

extern "C" unsigned data_104a5f18;

extern "C" const float data_10038e24;

extern "C" const float data_10038e28;

extern "C" void fn_02184f74() {
    data_104a5f0c = 0;
    data_104a5f10 = data_10038e24;
    data_104a5f14 = data_10038e28;
    data_104a5f18 = 0x8004efu;
}

extern "C" bool fn_02184fb4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02184fc0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02184fcc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02184fd8(void* p) { return false; }

extern "C" bool fn_02184fe0(void* p) { return false; }

extern "C" bool fn_02184fe8(void* p) { return true; }

extern "C" bool fn_02184ff0(void* p) { return true; }

extern "C" void* fn_02184ffc(void*, void*) { return 0; }

extern "C" int fn_02185004(const void*) { return 0; }

extern "C" bool fn_0218500c(void* p) { return true; }

extern "C" void* fn_02185014(const void*) { return 0; }

extern "C" bool fn_0218501c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02185030(void*) {}

extern "C" void* fn_02185034(const void*, unsigned int) { return 0; }

extern "C" bool fn_0218503c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488170, data_10488174, data_10038dfc, Pointer,
                            data_10488168, data_1048816c, data_10038dec, Pointer, data_10485ed4,
                            data_10486d3c, data_10038db4, Pointer, data_10485ed0, data_10486d38,
                            data_10038da4);

extern "C" bool fn_02185044(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
