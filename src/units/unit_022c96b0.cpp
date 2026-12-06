#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_100762dc;

namespace {
struct Triple {
    int first;
    int second;
    int third;
};

struct TripleListOwner {
    char unknown_0[0xC];
    int* vtable;
    Triple list;
    int flag;
};
} // namespace

extern "C" void* fn_022c9080(void* self, const void* source) {
    if (self != 0 || (self = fn_0308e578(0x20)) != 0) {
        fn_0379468c(self, source);
        Triple* list = &static_cast<TripleListOwner*>(self)->list;
        static_cast<TripleListOwner*>(self)->vtable = &data_100762dc;
        if (list != 0 || (list = (Triple*)fn_0308e578(sizeof(Triple))) != 0) {
            list->first = 0;
            list->second = 0;
            list->third = 0;
        }
        static_cast<TripleListOwner*>(self)->flag = 0;
    }
    return self;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022c9110(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022c9164(void* p) { return true; }

extern "C" bool fn_022c98d8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_022c991c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022c9960(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_022c99a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c99b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c99bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022c99c8(void* p) { return false; }

extern "C" bool fn_022c99d0(void* p) { return false; }

extern "C" bool fn_022c99d8(void* p) { return true; }

extern "C" bool fn_022c99e0(void* p) { return false; }

extern "C" bool fn_022c99e8(void* p) { return false; }

extern "C" bool fn_022c99f0(void* p) { return true; }

extern "C" void* fn_022c99fc(void*, void*) { return 0; }

extern "C" int fn_022c9a04(const void*) { return 0; }

extern "C" bool fn_022c9a0c(void* p) { return true; }

extern "C" void* fn_022c9a14(const void*) { return 0; }

extern "C" bool fn_022c9a1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c9a30(void*) {}

extern "C" void* fn_022c9a34(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c9eec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489880, data_10489884, data_10076288, Token,
                            data_10485ed4, data_10486d3c, data_10076278, Token, data_10485ed0,
                            data_10486d38, data_10076268);

extern "C" bool fn_022c9ef4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
