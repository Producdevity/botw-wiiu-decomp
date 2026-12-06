#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0x30, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_020d37f0(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_020d3850(void* p) { return true; }

extern "C" unsigned char data_10019fc8[];

extern "C" unsigned char data_10019fd8[];

extern "C" unsigned char data_10019fe8[];

extern "C" unsigned char data_10019fc0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

struct Fn020d3e54Self {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_020d3e54(Fn020d3e54Self* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10019fc8;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10019fd8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10019fe8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10019fc0;
    }
    fn_030e9aa8(self, &self->params[3], &key);
}

extern "C" bool fn_020d3f5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020d3f68(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020d3f74(void* p) { return false; }

extern "C" bool fn_020d3f7c(void* p) { return false; }

extern "C" bool fn_020d3f84(void* p) { return true; }

extern "C" bool fn_020d3f8c(void* p) { return false; }

extern "C" bool fn_020d3f94(void* p) { return false; }

extern "C" bool fn_020d3f9c(void* p) { return true; }

extern "C" void* fn_020d3fa8(void*, void*) { return 0; }

extern "C" int fn_020d3fb0(const void*) { return 0; }

extern "C" bool fn_020d3fb8(void* p) { return true; }

extern "C" void* fn_020d3fc0(const void*) { return 0; }

extern "C" bool fn_020d3fc8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020d3fdc(void*) {}

extern "C" void* fn_020d3fe0(const void*, unsigned int) { return 0; }

extern "C" bool fn_020d3fe8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104875a0, data_104875a4, data_10019fa4, Token,
                            data_10485ed4, data_10486d3c, data_10019f94, Token, data_10485ed0,
                            data_10486d38, data_10019f84);

extern "C" bool fn_020d3ff0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
