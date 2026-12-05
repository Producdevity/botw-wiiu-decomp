#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023e60a4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int fn_023e60f8() { return 1; }

extern "C" void fn_023e6230() {}

namespace {
struct InferredInner {
    unsigned char value;
};

struct InferredObject {
    unsigned char padding_0[32];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned char fn_023e6908(const InferredObject* object) { return object->inner->value; }

extern "C" bool fn_023e75c8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023e760c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<10>(owner, output, key);
}

extern "C" bool fn_023e7650(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023e765c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023e7668(void* p) { return false; }

extern "C" bool fn_023e7670(void* p) { return false; }

extern "C" bool fn_023e7678(void* p) { return true; }

extern "C" bool fn_023e7680(void* p) { return false; }

extern "C" bool fn_023e7688(void* p) { return false; }

extern "C" bool fn_023e7690(void* p) { return true; }

extern "C" void* fn_023e769c(void*, void*) { return 0; }

extern "C" int fn_023e76a4(const void*) { return 0; }

extern "C" bool fn_023e76ac(void* p) { return true; }

extern "C" void* fn_023e76b4(const void*) { return 0; }

extern "C" bool fn_023e76bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023e76d0(void*) {}

extern "C" void* fn_023e76d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023e79fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a814, data_1048a810, data_100a6454, Token,
                            data_10485ed4, data_10486d3c, data_100a6444, Token, data_10485ed0,
                            data_10486d38, data_100a6434);

extern "C" bool fn_023e7a04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
