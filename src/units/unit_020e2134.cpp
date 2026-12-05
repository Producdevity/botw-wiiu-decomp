#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020e12e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_020e2188(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020e21cc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_020e2210(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020e221c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020e2228(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020e2234(void* p) { return false; }

extern "C" bool fn_020e223c(void* p) { return false; }

extern "C" bool fn_020e2244(void* p) { return true; }

extern "C" bool fn_020e224c(void* p) { return true; }

extern "C" bool fn_020e2254(void* p) { return false; }

extern "C" bool fn_020e225c(void* p) { return false; }

extern "C" bool fn_020e2264(void* p) { return true; }

extern "C" void* fn_020e2270(void*, void*) { return 0; }

extern "C" int fn_020e2278(const void*) { return 0; }

extern "C" bool fn_020e2280(void* p) { return true; }

extern "C" void* fn_020e2288(const void*) { return 0; }

extern "C" bool fn_020e2290(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020e22a4(void*) {}

extern "C" void* fn_020e22a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020e25d0(void*, const void*) { return true; }

extern "C" const float data_1001c9a0;

extern "C" float fn_020e25d8(void* p) { return data_1001c9a0; }

extern "C" bool fn_020e25e4(void* p) { return false; }

extern "C" const float data_1001c954;

extern "C" float fn_020e25f0(void* p) { return data_1001c954; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104876ac, data_104876a8, data_1001c924, Pointer,
                            data_104876a4, data_104876a0, data_1001c904, Pointer, data_10485ed4,
                            data_10486d3c, data_1001c8f4, Pointer, data_10485ed0, data_10486d38,
                            data_1001c8e4);

extern "C" bool fn_020e2600(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
