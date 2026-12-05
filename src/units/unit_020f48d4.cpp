#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020f51a0(void* object, unsigned flags);

extern "C" void fn_020f4538(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_020f51a0, 0, 0>(object, release_flags);
}

extern "C" bool fn_020f4928(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020f4934(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020f4940(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020f494c(void* p) { return false; }

extern "C" bool fn_020f4954(void* p) { return false; }

extern "C" bool fn_020f495c(void* p) { return true; }

extern "C" bool fn_020f4964(void* p) { return false; }

extern "C" bool fn_020f496c(void* p) { return false; }

extern "C" bool fn_020f4974(void* p) { return true; }

extern "C" void* fn_020f4980(void*, void*) { return 0; }

extern "C" int fn_020f4988(const void*) { return 0; }

extern "C" bool fn_020f4990(void* p) { return true; }

extern "C" void* fn_020f4998(const void*) { return 0; }

extern "C" bool fn_020f49a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020f49b4(void*) {}

extern "C" void* fn_020f49b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f49c0(void*, const void*) { return true; }

extern "C" bool fn_020f49c8(void* p) { return false; }

extern "C" bool fn_020f49d0(void* p) { return false; }

extern "C" float fn_020f49d8(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104877a8, data_104877a4, data_1001f050, Pointer,
                            data_104877a0, data_1048779c, data_1001f040, Pointer, data_10485ed4,
                            data_10486d3c, data_1001f030, Pointer, data_10485ed0, data_10486d38,
                            data_1001f020);

extern "C" bool fn_020f49e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
