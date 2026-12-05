#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0215c38c(void* object, unsigned flags);

extern "C" void fn_0244ed5c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0215c38c, 0, 0>(object, release_flags);
}

extern "C" bool fn_024501cc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02450210(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02450254(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02450260(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0245026c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02450278(void* p) { return false; }

extern "C" bool fn_02450280(void* p) { return false; }

extern "C" bool fn_02450288(void* p) { return true; }

extern "C" bool fn_02450290(void* p) { return false; }

extern "C" bool fn_02450298(void* p) { return false; }

extern "C" bool fn_024502a0(void* p) { return true; }

extern "C" void* fn_024502ac(void*, void*) { return 0; }

extern "C" int fn_024502b4(const void*) { return 0; }

extern "C" bool fn_024502bc(void* p) { return true; }

extern "C" void* fn_024502c4(const void*) { return 0; }

extern "C" bool fn_024502cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024502e0(void*) {}

extern "C" void* fn_024502e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_024507bc(void*, const void*) { return true; }

extern "C" bool fn_024507c4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048aeb0, data_1048aeac, data_100b9004, Pointer,
                            data_10487e98, data_10487e9c, data_100b8ff4, Pointer, data_10485ed4,
                            data_10486d3c, data_100b8fe4, Pointer, data_10485ed0, data_10486d38,
                            data_100b8fd4);

extern "C" bool fn_024507cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
