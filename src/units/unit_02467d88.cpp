#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02467690(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_024676e4(void* p) { return true; }

extern "C" int fn_02c1b6c0(void*, void*);

extern "C" void fn_030ea2cc(void*);

extern "C" float data_100bd0bc;

namespace {
struct Owner {
    char unknown_0[0x260];
    float value;
};

struct FlagGateTarget {
    char unknown_0[0x28];
    unsigned char flag;
};
} // namespace

inline int checkOwner(void* object) { return fn_02c1b6c0(object, 0); }

extern "C" void fn_02467b1c(void* self) {
    Owner* owner = *(Owner**)self;
    if (owner->value < data_100bd0bc) {
        static_cast<FlagGateTarget*>(self)->flag = 1;
        if (checkOwner(*(void**)self) != 0) {
            fn_030ea2cc(self);
        }
    } else if (static_cast<FlagGateTarget*>(self)->flag != 0 && checkOwner(owner) != 0) {
        fn_030ea2cc(self);
    }
}

extern "C" bool fn_02467dfc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02467e40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02467e4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02467e58(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02467e64(void* p) { return false; }

extern "C" bool fn_02467e6c(void* p) { return false; }

extern "C" bool fn_02467e74(void* p) { return true; }

extern "C" bool fn_02467e7c(void* p) { return false; }

extern "C" bool fn_02467e84(void* p) { return false; }

extern "C" bool fn_02467e8c(void* p) { return true; }

extern "C" void* fn_02467e98(void*, void*) { return 0; }

extern "C" int fn_02467ea0(const void*) { return 0; }

extern "C" bool fn_02467ea8(void* p) { return true; }

extern "C" void* fn_02467eb0(const void*) { return 0; }

extern "C" bool fn_02467eb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02467ecc(void*) {}

extern "C" void* fn_02467ed0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02468068(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b01c, data_1048b018, data_100bd0a0, Token,
                            data_10485ed4, data_10486d3c, data_100bd090, Token, data_10485ed0,
                            data_10486d38, data_100bd080);

extern "C" bool fn_02468070(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
