#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02191408(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02194eb0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02194ebc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02194ec8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02194ed4(void* p) { return false; }

extern "C" bool fn_02194edc(void* p) { return false; }

extern "C" bool fn_02194ee4(void* p) { return true; }

extern "C" bool fn_02194eec(void* p) { return true; }

extern "C" bool fn_02194ef4(void* p) { return false; }

extern "C" bool fn_02194efc(void* p) { return false; }

extern "C" bool fn_02194f04(void* p) { return true; }

extern "C" void* fn_02194f10(void*, void*) { return 0; }

extern "C" int fn_02194f18(const void*) { return 0; }

extern "C" bool fn_02194f20(void* p) { return true; }

extern "C" void* fn_02194f28(const void*) { return 0; }

extern "C" bool fn_02194f30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02194f44(void*) {}

extern "C" void* fn_02194f48(const void*, unsigned int) { return 0; }

extern "C" bool fn_02194f50(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488268, data_10488264, data_1003b150, Pointer,
                            data_10486efc, data_10486f00, data_1003b140, Pointer, data_10485ed4,
                            data_10486d3c, data_1003b120, Pointer, data_10485ed0, data_10486d38,
                            data_1003b110);

extern "C" bool fn_02194f58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
