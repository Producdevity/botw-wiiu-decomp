#include "botw/ranged_handle.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

struct Opaque_02330884 {
    unsigned char unknown_00[4];
    unsigned char base[112];
    RangedHandle handle;
};

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02330884(Opaque_02330884* self, unsigned flags) {
    if (self) {
        self->handle.release();
        fn_030eb73c(self->base, 2);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_02330904(void* p) { return true; }

extern "C" bool fn_023321ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023321f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02332204(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02332210(void* p) { return false; }

extern "C" bool fn_02332218(void* p) { return false; }

extern "C" bool fn_02332220(void* p) { return true; }

extern "C" bool fn_02332228(void* p) { return false; }

extern "C" bool fn_02332230(void* p) { return true; }

extern "C" void* fn_0233223c(void*, void*) { return 0; }

extern "C" int fn_02332244(const void*) { return 0; }

extern "C" bool fn_0233224c(void* p) { return true; }

extern "C" void* fn_02332254(const void*) { return 0; }

extern "C" bool fn_0233225c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02332270(void*) {}

extern "C" void* fn_02332274(const void*, unsigned int) { return 0; }

extern "C" bool fn_0233227c(void*, const void*) { return true; }

extern "C" void fn_02332288(void* p) { *((unsigned char*)p + 40) = 0; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489ea0, data_10489e9c, data_10087054, Token,
                            data_10485ed4, data_10486d3c, data_10087004, Token, data_10485ed0,
                            data_10486d38, data_10086ff4);

extern "C" bool fn_02332294(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
