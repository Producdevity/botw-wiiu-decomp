#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cfb7cc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cfb820(const unsigned char*) { return false; }

extern "C" void fn_02d6b514(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" float data_101ddc54;

namespace {
struct Inner {
    char unknown_0[0x260];
    float value;
};
} // namespace

extern "C" void fn_02cfbd24(void** handle) {
    fn_02d6b514(*handle);
    if (!(((Inner*)*handle)->value > data_101ddc54)) {
        fn_030ea2cc(handle);
    }
}

extern "C" bool fn_02cfc140(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02cfc184(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cfc190(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cfc19c(void* p) { return false; }

extern "C" bool fn_02cfc1a4(void* p) { return false; }

extern "C" bool fn_02cfc1ac(void* p) { return true; }

extern "C" bool fn_02cfc1b4(void* p) { return true; }

extern "C" bool fn_02cfc1bc(void* p) { return false; }

extern "C" bool fn_02cfc1c4(void* p) { return false; }

extern "C" bool fn_02cfc1cc(void* p) { return true; }

extern "C" void* fn_02cfc1d8(void*, void*) { return 0; }

extern "C" int fn_02cfc1e0(const void*) { return 0; }

extern "C" bool fn_02cfc1e8(void* p) { return true; }

extern "C" void* fn_02cfc1f0(const void*) { return 0; }

extern "C" bool fn_02cfc1f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cfc20c(void*) {}

extern "C" void* fn_02cfc210(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cfc3a8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900d8, data_1049117c, data_101ddc2c, Pointer,
                            data_1048999c, data_104899a0, data_101ddc1c, Pointer, data_10487130,
                            data_10487158, data_101ddc0c, Token, data_10485ed4, data_10486d3c,
                            data_101ddbfc, Token, data_10485ed0, data_10486d38, data_101ddbec);

extern "C" bool fn_02cfc3b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
