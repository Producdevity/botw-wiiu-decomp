#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0237ddd8(void* object, unsigned flags);

extern "C" void fn_0237bf54(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0237ddd8, 0, 0>(object, release_flags);
}

extern "C" void fn_0237de68(void* context);

extern "C" void fn_0237c22c(void* context);

extern "C" void fn_0237c27c(void* context) {
    __schedule_barrier();
    fn_0237de68(context);
    fn_0237c22c(context);
}

extern "C" void fn_0237de6c(void*);

extern "C" void fn_02b63234(void*, void*, int);

extern "C" void fn_0348799c(void*);

namespace {
struct Owner {
    unsigned char unknown_0[0xF4];
    void* resource;
};
} // namespace

extern "C" void fn_0237c2b0(void** object) {
    void* resource;
    Owner* owner;

    fn_0237de6c(object);
    owner = static_cast<Owner*>(*object);
    fn_02b63234(owner, 0, 0);
    resource = owner->resource;
    if (resource != 0) {
        fn_0348799c(resource);
    }
}

extern "C" bool fn_0237c4e0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0237c524(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0237c530(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0237c53c(void* p) { return false; }

extern "C" bool fn_0237c544(void* p) { return false; }

extern "C" bool fn_0237c54c(void* p) { return true; }

extern "C" bool fn_0237c554(void* p) { return false; }

extern "C" bool fn_0237c55c(void* p) { return false; }

extern "C" bool fn_0237c564(void* p) { return true; }

extern "C" void* fn_0237c570(void*, void*) { return 0; }

extern "C" int fn_0237c578(const void*) { return 0; }

extern "C" bool fn_0237c580(void* p) { return true; }

extern "C" void* fn_0237c588(const void*) { return 0; }

extern "C" bool fn_0237c590(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0237c5a4(void*) {}

extern "C" void* fn_0237c5a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0237c740(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a284, data_1048a280, data_10093908, Pointer,
                            data_1048a27c, data_1048a278, data_100938f8, Pointer, data_1048a274,
                            data_1048a270, data_100938e8, Token, data_10485ed4, data_10486d3c,
                            data_100938d8, Token, data_10485ed0, data_10486d38, data_100938c8);

extern "C" bool fn_0237c748(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
