#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c7f350(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c7f3a4(const unsigned char*) { return false; }

extern "C" bool fn_02c81444(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02c81488(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c81494(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c814a0(void* p) { return false; }

extern "C" bool fn_02c814a8(void* p) { return false; }

extern "C" bool fn_02c814b0(void* p) { return true; }

extern "C" bool fn_02c814b8(void* p) { return true; }

extern "C" bool fn_02c814c0(void* p) { return false; }

extern "C" bool fn_02c814c8(void* p) { return false; }

extern "C" bool fn_02c814d0(void* p) { return true; }

extern "C" void* fn_02c814dc(void*, void*) { return 0; }

extern "C" int fn_02c814e4(const void*) { return 0; }

extern "C" bool fn_02c814ec(void* p) { return true; }

extern "C" void* fn_02c814f4(const void*) { return 0; }

extern "C" bool fn_02c814fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c81510(void*) {}

extern "C" void* fn_02c81514(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c816ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe44, data_10490eb8, data_101ccd80, Pointer,
                            data_1048999c, data_104899a0, data_101ccd70, Pointer, data_10487130,
                            data_10487158, data_101ccd60, Token, data_10485ed4, data_10486d3c,
                            data_101ccd50, Token, data_10485ed0, data_10486d38, data_101ccd40);

extern "C" bool fn_02c816b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
