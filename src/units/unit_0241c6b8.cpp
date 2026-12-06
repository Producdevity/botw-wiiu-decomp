#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0241bce0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0241bd34(void* p) { return true; }

extern "C" void fn_0241c470(int a0) {}

namespace {
struct Float3 {
    float x;
    float y;
    float z;
};
struct InferredObject {
    unsigned char unknown_0[40];
    const Float3* source;
};
} // namespace

extern "C" void fn_0241c698(const void* context, void* destination) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    *static_cast<Float3*>(destination) = *object->source;
}

extern "C" bool fn_0241c70c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0241c750(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241c75c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0241c768(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0241c774(void* p) { return false; }

extern "C" bool fn_0241c77c(void* p) { return false; }

extern "C" bool fn_0241c784(void* p) { return true; }

extern "C" bool fn_0241c78c(void* p) { return false; }

extern "C" bool fn_0241c794(void* p) { return false; }

extern "C" bool fn_0241c79c(void* p) { return true; }

extern "C" void* fn_0241c7a8(void*, void*) { return 0; }

extern "C" int fn_0241c7b0(const void*) { return 0; }

extern "C" bool fn_0241c7b8(void* p) { return true; }

extern "C" void* fn_0241c7c0(const void*) { return 0; }

extern "C" bool fn_0241c7c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241c7dc(void*) {}

extern "C" void* fn_0241c7e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0241c978(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489c30, data_10489c34, data_100af60c, Token,
                            data_10485ed4, data_10486d3c, data_100af5fc, Token, data_10485ed0,
                            data_10486d38, data_100af5ec);

extern "C" bool fn_0241c980(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
