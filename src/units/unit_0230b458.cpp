#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0230b068(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0230b0c4(void* p) { return true; }

extern "C" bool fn_0230b4ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230b4b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230b4c4(void* p) { return false; }

extern "C" bool fn_0230b4cc(void* p) { return false; }

extern "C" bool fn_0230b4d4(void* p) { return true; }

extern "C" bool fn_0230b4dc(void* p) { return false; }

extern "C" bool fn_0230b4e4(void* p) { return false; }

extern "C" bool fn_0230b4ec(void* p) { return true; }

extern "C" void* fn_0230b4f8(void*, void*) { return 0; }

extern "C" int fn_0230b500(const void*) { return 0; }

extern "C" bool fn_0230b508(void* p) { return true; }

extern "C" void* fn_0230b510(const void*) { return 0; }

extern "C" bool fn_0230b518(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230b52c(void*) {}

extern "C" void* fn_0230b530(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230b538(void*, const void*) { return true; }

extern "C" bool fn_0230b540(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487580, data_10487584, data_10081440, Pointer,
                            data_10487578, data_1048757c, data_10081430, Pointer, data_10487130,
                            data_10487158, data_10081420, Token, data_10485ed4, data_10486d3c,
                            data_10081410, Token, data_10485ed0, data_10486d38, data_10081400);

extern "C" bool fn_0230b548(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
