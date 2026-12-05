#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0229b17c(void* p) { return false; }

extern "C" bool fn_0229b184(void* p) { return false; }

extern "C" unsigned fn_0229b18c(void* p) { return *(unsigned*)((char*)p + 16); }

extern "C" void fn_02296800(void* object, unsigned flags);

extern "C" void fn_0229b26c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02296800, 0, 0>(object, release_flags);
}

extern "C" bool fn_0229bddc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0229be20(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229be2c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229be38(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229be44(void* p) { return false; }

extern "C" bool fn_0229be4c(void* p) { return false; }

extern "C" bool fn_0229be54(void* p) { return true; }

extern "C" bool fn_0229be5c(void* p) { return false; }

extern "C" bool fn_0229be64(void* p) { return false; }

extern "C" bool fn_0229be6c(void* p) { return true; }

extern "C" void* fn_0229be78(void*, void*) { return 0; }

extern "C" int fn_0229be80(const void*) { return 0; }

extern "C" bool fn_0229be88(void* p) { return true; }

extern "C" void* fn_0229be90(const void*) { return 0; }

extern "C" bool fn_0229be98(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229beac(void*) {}

extern "C" void* fn_0229beb0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229c048(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048957c, data_10489578, data_1006f060, Pointer,
                            data_104894e0, data_104894e4, data_1006f050, Pointer, data_10485ed4,
                            data_10486d3c, data_1006f040, Pointer, data_10485ed0, data_10486d38,
                            data_1006f030);

extern "C" bool fn_0229c050(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
