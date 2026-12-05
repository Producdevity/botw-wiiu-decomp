#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022c5128(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c5134(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c5140(void* p) { return false; }

extern "C" bool fn_022c5148(void* p) { return false; }

extern "C" bool fn_022c5150(void* p) { return true; }

extern "C" bool fn_022c5158(void* p) { return true; }

extern "C" bool fn_022c5164(void* p) { return false; }

extern "C" bool fn_022c516c(void* p) { return false; }

extern "C" bool fn_022c5174(void* p) { return true; }

extern "C" void* fn_022c5180(void*, void*) { return 0; }

extern "C" int fn_022c5188(const void*) { return 0; }

extern "C" bool fn_022c5190(void* p) { return true; }

extern "C" void* fn_022c5198(const void*) { return 0; }

extern "C" bool fn_022c51a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c51b4(void*) {}

extern "C" void* fn_022c51b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c51c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487520, data_10487524, data_10075268, Pointer,
                            data_10487130, data_10487158, data_10075258, Pointer, data_10485ed4,
                            data_10486d3c, data_10075248, Pointer, data_10485ed0, data_10486d38,
                            data_10075238);

extern "C" bool fn_022c51c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
