#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02296800(void* object, unsigned flags);

extern "C" void fn_02299118(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02296800, 0, 0>(object, release_flags);
}

extern "C" int fn_0294feb8(int, int);

extern "C" void fn_02299364(void* object) {
    fn_0294feb8(*(int*)object, *(int*)(*(char**)((char*)object + 28)));
}

extern "C" bool fn_0229978c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02299798(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022997a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022997b0(void* p) { return false; }

extern "C" bool fn_022997b8(void* p) { return false; }

extern "C" bool fn_022997c0(void* p) { return true; }

extern "C" bool fn_022997c8(void* p) { return false; }

extern "C" bool fn_022997d0(void* p) { return false; }

extern "C" bool fn_022997d8(void* p) { return true; }

extern "C" void* fn_022997e4(void*, void*) { return 0; }

extern "C" int fn_022997ec(const void*) { return 0; }

extern "C" bool fn_022997f4(void* p) { return true; }

extern "C" void* fn_022997fc(const void*) { return 0; }

extern "C" bool fn_02299804(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02299818(void*) {}

extern "C" void* fn_0229981c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02299824(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489548, data_1048954c, data_1006e558, Pointer,
                            data_104894e0, data_104894e4, data_1006e548, Pointer, data_10485ed4,
                            data_10486d3c, data_1006e538, Pointer, data_10485ed0, data_10486d38,
                            data_1006e528);

extern "C" bool fn_0229982c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
