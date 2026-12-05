#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0223b684(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0223b6e0(void* p) { return true; }

extern "C" bool fn_0223c31c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0223c360(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0223c3a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0223c3b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0223c3bc(void* p) { return false; }

extern "C" bool fn_0223c3c4(void* p) { return false; }

extern "C" bool fn_0223c3cc(void* p) { return true; }

extern "C" bool fn_0223c3d4(void* p) { return false; }

extern "C" bool fn_0223c3dc(void* p) { return false; }

extern "C" bool fn_0223c3e4(void* p) { return true; }

extern "C" void* fn_0223c3f0(void*, void*) { return 0; }

extern "C" int fn_0223c3f8(const void*) { return 0; }

extern "C" bool fn_0223c400(void* p) { return true; }

extern "C" void* fn_0223c408(const void*) { return 0; }

extern "C" bool fn_0223c410(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0223c424(void*) {}

extern "C" void* fn_0223c428(const void*, unsigned int) { return 0; }

extern "C" bool fn_0223c750(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0223c7a8, Token, data_10488f58, data_10488f54,
                            data_1005ebec, Token, data_104877bc, data_104877c0, data_1005ebdc,
                            Pointer, data_1048739c, data_104873a0, data_1005ebcc, Token,
                            data_10487388, data_10487384, data_1005ebbc, Token, data_10487130,
                            data_10487158, data_1005ebac, Pointer, data_10485ed4, data_10486d3c,
                            data_1005eb9c, Token, data_10485ed0, data_10486d38, data_1005eb8c);

extern "C" bool fn_0223c7a8(const void*, const RuntimeTag* other) {
    return RuntimeType_0223c7a8::isDerivedFrom(other);
}
