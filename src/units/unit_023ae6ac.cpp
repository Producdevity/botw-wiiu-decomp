#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_023adffc(int a0) {}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023ae054(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_023ae11c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_023ae8d4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023ae918(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_023ae95c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ae968(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023ae974(void*) { return false; }

extern "C" bool fn_023ae97c(void*) { return false; }

extern "C" bool fn_023ae984(void* p) { return true; }

extern "C" bool fn_023ae98c(void*, void*) { return true; }

extern "C" bool fn_023ae994(void* p) { return false; }

extern "C" bool fn_023ae99c(void* p) { return false; }

extern "C" bool fn_023ae9a4(void*) { return true; }

extern "C" void fn_023ae9ac(void*) {}

extern "C" void* fn_023ae9b0(void*, void*) { return 0; }

extern "C" int fn_023ae9b8(const void*) { return 0; }

extern "C" bool fn_023ae9c0(void*, void*, void*) { return true; }

extern "C" void* fn_023ae9c8(const void*) { return 0; }

extern "C" bool fn_023ae9d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ae9e4(void*) {}

extern "C" void* fn_023ae9e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023aed10(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a5d4, data_1048a5d8, data_1009d67c, Pointer,
                            data_1048a5d0, data_1048a5cc, data_1009d66c, Pointer, data_10485ed4,
                            data_10486d3c, data_1009d65c, Pointer, data_10485ed0, data_10486d38,
                            data_1009d64c);

extern "C" bool fn_023aed6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
