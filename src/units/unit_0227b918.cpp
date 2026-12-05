#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0227b3e8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0227b96c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0227b978(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0227b984(void* p) { return false; }

extern "C" bool fn_0227b98c(void* p) { return false; }

extern "C" bool fn_0227b994(void* p) { return true; }

extern "C" bool fn_0227b99c(void* p) { return true; }

extern "C" bool fn_0227b9a4(void* p) { return false; }

extern "C" bool fn_0227b9ac(void* p) { return false; }

extern "C" bool fn_0227b9b4(void* p) { return true; }

extern "C" void* fn_0227b9c0(void*, void*) { return 0; }

extern "C" int fn_0227b9c8(const void*) { return 0; }

extern "C" bool fn_0227b9d0(void* p) { return true; }

extern "C" void* fn_0227b9d8(const void*) { return 0; }

extern "C" bool fn_0227b9e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0227b9f4(void*) {}

extern "C" void* fn_0227b9f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0227ba00(void*, const void*) { return true; }

extern "C" bool fn_0227ba08(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104893d0, data_104893d4, data_1006ae10, Pointer,
                            data_104872b4, data_104872b8, data_1006ae00, Pointer, data_10487130,
                            data_10487158, data_1006adf0, Token, data_10485ed4, data_10486d3c,
                            data_1006ade0, Token, data_10485ed0, data_10486d38, data_1006add0);

extern "C" bool fn_0227ba10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
