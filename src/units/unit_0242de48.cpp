#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0242d55c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0242d5b0(void* p) { return true; }

typedef int s32;

typedef float f32;

extern "C" f32 data_100b3374;

namespace {
struct Resource {
    unsigned char unknown_0[0x58];
    s32 ready;
};

struct Holder {
    unsigned char unknown_0[0x68];
    Resource* resource;
};

struct FloatHolderContext {
    unsigned char unknown_0[0x2C];
    f32 value;
    unsigned char unknown_30[0x84 - 0x30];
    Holder* holder;
};
} // namespace

extern "C" s32 fn_0242d6c0(void* object) {
    Holder* holder;
    Resource* resource;

    if (!(static_cast<FloatHolderContext*>(object)->value > data_100b3374)) {
        holder = static_cast<FloatHolderContext*>(object)->holder;
        if (holder != 0) {
            resource = holder->resource;
            if ((resource != 0) && (resource->ready != 0)) {
                return 1;
            }
        }
    }
    return 0;
}

extern "C" int fn_02c19940(void*);

extern "C" int fn_0242d708(void* object) { return fn_02c19940(*(void**)object); }

extern "C" bool fn_03485c18(const void*);

extern "C" void fn_03485f68(void*);

namespace {
struct Owner {
    unsigned char unknown_0[0x84];
    void* resource;
};
} // namespace

extern "C" void fn_0242dce4(void* object) {
    Owner* self = static_cast<Owner*>(object);
    void* resource = self->resource;
    if ((resource != 0) && (fn_03485c18(resource) != 0)) {
        fn_03485f68(self->resource);
        self->resource = 0;
    }
}

extern "C" bool fn_0242dea8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242deb4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0242dec0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242decc(void* p) { return false; }

extern "C" bool fn_0242ded4(void* p) { return false; }

extern "C" bool fn_0242dedc(void* p) { return true; }

extern "C" bool fn_0242dee4(void* p) { return false; }

extern "C" bool fn_0242deec(void* p) { return false; }

extern "C" bool fn_0242def4(void* p) { return true; }

extern "C" void* fn_0242df00(void*, void*) { return 0; }

extern "C" int fn_0242df08(const void*) { return 0; }

extern "C" bool fn_0242df10(void* p) { return true; }

extern "C" void* fn_0242df18(const void*) { return 0; }

extern "C" bool fn_0242df20(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0242df34(void*) {}

extern "C" void* fn_0242df38(const void*, unsigned int) { return 0; }

extern "C" bool fn_0242df40(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ad00, data_1048acfc, data_100b3358, Token,
                            data_10485ed4, data_10486d3c, data_100b3348, Token, data_10485ed0,
                            data_10486d38, data_100b3338);

extern "C" bool fn_0242df48(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
