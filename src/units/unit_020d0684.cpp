#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020cf58c(void* object, unsigned flags);

extern "C" void fn_020d0028(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_020cf58c, 0, 0>(object, release_flags);
}

namespace {
struct Source {
    char unknown_0[0x26C];
    float value_26c;
};

struct SourceViewOwner {
    Source* source;
    char unknown_4[0x3C];
    char member_40[0x24];
    float value_64;
};
} // namespace

extern "C" void fn_020cf5f4(void*);

extern "C" void fn_02b7f998(float*, void*);

extern "C" void fn_020d0080(void* object) {
    SourceViewOwner* view = static_cast<SourceViewOwner*>(object);
    fn_020cf5f4(object);
    fn_02b7f998((float*)view->member_40, view->source);
    view->value_64 = view->source->value_26c;
}

extern "C" bool fn_020d06d8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020d071c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020d0728(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020d0734(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020d0740(void* p) { return false; }

extern "C" bool fn_020d0748(void* p) { return false; }

extern "C" bool fn_020d0750(void* p) { return true; }

extern "C" bool fn_020d0758(void* p) { return false; }

extern "C" bool fn_020d0760(void* p) { return false; }

extern "C" bool fn_020d0768(void* p) { return true; }

extern "C" void* fn_020d0774(void*, void*) { return 0; }

extern "C" int fn_020d077c(const void*) { return 0; }

extern "C" bool fn_020d0784(void* p) { return true; }

extern "C" void* fn_020d078c(const void*) { return 0; }

extern "C" bool fn_020d0794(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020d07a8(void*) {}

extern "C" void* fn_020d07ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_020d0944(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487554, data_10487550, data_100196c8, Pointer,
                            data_10487540, data_10487544, data_100196b8, Pointer, data_10485ed4,
                            data_10486d3c, data_100196a8, Pointer, data_10485ed0, data_10486d38,
                            data_10019698);

extern "C" bool fn_020d094c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
