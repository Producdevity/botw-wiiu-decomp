#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020ea4fc(void*);

extern "C" void fn_03be1738(void*);

namespace {
struct ResourceOwner {
    char unknown_0[0x48];
    void* resource;
};
} // namespace

extern "C" void fn_020ea578(void* object) {
    ResourceOwner* self;
    void* resource;

    self = static_cast<ResourceOwner*>(object);
    fn_020ea4fc(object);
    resource = self->resource;
    if (resource != 0) {
        fn_03be1738(resource);
        self->resource = 0;
    }
}

extern "C" void fn_020ea974(void* context);

extern "C" void fn_020eafcc(void* context);

extern "C" void fn_020eb100(void* context) {
    __schedule_barrier();
    fn_020ea974(context);
    fn_020eafcc(context);
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_1001d4c8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_020eb244(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001d4c8;
    }
    fn_030e9be0(self, (char*)self + 16, &key);
}

extern "C" bool fn_020eb350(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020eb35c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020eb368(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020eb374(void* p) { return false; }

extern "C" bool fn_020eb37c(void* p) { return true; }

extern "C" bool fn_020eb384(void* p) { return false; }

extern "C" bool fn_020eb38c(void* p) { return false; }

extern "C" void* fn_020eb398(void*, void*) { return 0; }

extern "C" int fn_020eb3a0(const void*) { return 0; }

extern "C" bool fn_020eb3a8(void* p) { return true; }

extern "C" void* fn_020eb3b0(const void*) { return 0; }

extern "C" bool fn_020eb3b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020eb3cc(void*) {}

extern "C" void* fn_020eb3d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_020eb3d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486d68, data_10486d6c, data_1001d40c, Token,
                            data_10485ed4, data_10486d3c, data_1001d3fc, Token, data_10485ed0,
                            data_10486d38, data_1001d3ec);

extern "C" bool fn_020eb3e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
