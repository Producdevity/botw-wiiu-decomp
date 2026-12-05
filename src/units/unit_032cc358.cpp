#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032cbfb4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032cc3ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032cc3b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032cc3c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032cc3d0(void* p) { return false; }

extern "C" bool fn_032cc3d8(void* p) { return false; }

extern "C" bool fn_032cc3e0(void* p) { return true; }

extern "C" bool fn_032cc3e8(void* p) { return false; }

extern "C" bool fn_032cc3f0(void* p) { return false; }

extern "C" bool fn_032cc3f8(void* p) { return true; }

extern "C" void* fn_032cc404(void*, void*) { return 0; }

extern "C" int fn_032cc40c(const void*) { return 0; }

extern "C" bool fn_032cc414(void* p) { return true; }

extern "C" void* fn_032cc41c(const void*) { return 0; }

extern "C" bool fn_032cc424(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032cc438(void*) {}

extern "C" void* fn_032cc43c(const void*, unsigned int) { return 0; }

extern "C" bool fn_032cc444(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fddc, data_10492cf0, data_102a85c0, Pointer,
                            data_104874b0, data_104874bc, data_102a85b0, Pointer, data_10485ed4,
                            data_10486d3c, data_102a85a0, Pointer, data_10485ed0, data_10486d38,
                            data_102a8590);

extern "C" bool fn_032cc44c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
