#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02181994(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_02181ae8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02181b3c(void* p) { return true; }

namespace {
struct InferredInner {
    float value;
};

struct InferredObject {
    unsigned char padding_0[36];
    InferredInner* inner;
};
} // namespace

extern "C" float fn_02182304(const InferredObject* object) { return object->inner->value; }

extern "C" unsigned char* fn_0218233c(unsigned char* object) { return object + 40; }

extern "C" bool fn_02182414(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02182420(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0218242c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02182438(void* p) { return false; }

extern "C" bool fn_02182440(void* p) { return false; }

extern "C" bool fn_02182448(void* p) { return true; }

extern "C" bool fn_02182450(void* p) { return false; }

extern "C" bool fn_02182458(void* p) { return false; }

extern "C" bool fn_02182460(void* p) { return true; }

extern "C" void* fn_0218246c(void*, void*) { return 0; }

extern "C" int fn_02182474(const void*) { return 0; }

extern "C" bool fn_0218247c(void* p) { return true; }

extern "C" void* fn_02182484(const void*) { return 0; }

extern "C" bool fn_0218248c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021824a0(void*) {}

extern "C" void* fn_021824a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021824ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487c38, data_10487c3c, data_10038468, Token,
                            data_10485ed4, data_10486d3c, data_10038458, Token, data_10485ed0,
                            data_10486d38, data_10038448);

extern "C" bool fn_021824b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
