#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022f6264(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_023fe96c(void*);

extern "C" void fn_022f6920(void* context);

extern "C" void fn_022f6a54(void* context) {
    __schedule_barrier();
    fn_023fe96c(context);
    fn_022f6920(context);
}

extern "C" bool fn_022f6c54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022f6c60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022f6c6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022f6c78(void* p) { return false; }

extern "C" bool fn_022f6c80(void* p) { return false; }

extern "C" bool fn_022f6c88(void* p) { return true; }

extern "C" bool fn_022f6c90(void* p) { return true; }

extern "C" bool fn_022f6c98(void* p) { return false; }

extern "C" bool fn_022f6ca0(void* p) { return false; }

extern "C" bool fn_022f6ca8(void* p) { return true; }

extern "C" void* fn_022f6cb4(void*, void*) { return 0; }

extern "C" int fn_022f6cbc(const void*) { return 0; }

extern "C" bool fn_022f6cc4(void* p) { return true; }

extern "C" void* fn_022f6ccc(const void*) { return 0; }

extern "C" bool fn_022f6cd4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022f6ce8(void*) {}

extern "C" void* fn_022f6cec(const void*, unsigned int) { return 0; }

extern "C" bool fn_022f6cf4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489a90, data_10489a94, data_1007c448, Pointer,
                            data_10487388, data_10487384, data_1007c438, Pointer, data_10487130,
                            data_10487158, data_1007c428, Token, data_10485ed4, data_10486d3c,
                            data_1007c418, Token, data_10485ed0, data_10486d38, data_1007c408);

extern "C" bool fn_022f6cfc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
