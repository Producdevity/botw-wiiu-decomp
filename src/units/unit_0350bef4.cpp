#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102d37ac[];

extern "C" void* fn_0350b3cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_102d37ac;
    *(unsigned char*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = 0;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_03595f28(void*, unsigned);

extern "C" void fn_03596280(void*);

extern "C" void fn_03be1738(void*);

namespace {
struct Target {
    char unknown_0[0x53C];
    void* resource;
};

struct TargetResourceReleaseTarget {
    char unknown_0[0x14];
    Target* target;
};
} // namespace

extern "C" void fn_0350b448(void* object) {
    void* resource;
    Target* target;

    target = static_cast<TargetResourceReleaseTarget*>(object)->target;
    if (target != 0) {
        resource = target->resource;
        if (resource != 0) {
            fn_03596280(target);
            fn_03595f28(static_cast<TargetResourceReleaseTarget*>(object)->target, 0U);
            fn_03be1738(resource);
        }
    }
}

extern "C" unsigned data_10555ac8;

extern "C" float data_10555acc;

extern "C" float data_10555ad0;

extern "C" unsigned data_10555ad4;

extern "C" const float data_102d37a4;

extern "C" const float data_102d37a8;

extern "C" void fn_0350bef4() {
    data_10555ac8 = 0;
    data_10555acc = data_102d37a4;
    data_10555ad0 = data_102d37a8;
    data_10555ad4 = 0x8004efu;
}

extern "C" bool fn_0350bf34(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0350bf40(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0350bf4c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0350bf58(void*) { return false; }

extern "C" bool fn_0350bf60(void*) { return false; }

extern "C" bool fn_0350bf68(void* p) { return true; }

extern "C" bool fn_0350bf70(void* p) { return false; }

extern "C" bool fn_0350bf78(void* p) { return false; }

extern "C" bool fn_0350bf80(void*) { return true; }

extern "C" void fn_0350bf88(void*) {}

extern "C" void* fn_0350bf8c(void*, void*) { return 0; }

extern "C" int fn_0350bf94(const void*) { return 0; }

extern "C" bool fn_0350bf9c(void*, void*, void*) { return true; }

extern "C" void* fn_0350bfa4(const void*) { return 0; }

extern "C" bool fn_0350bfac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0350bfc0(void*) {}

extern "C" void* fn_0350bfc4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0350bfcc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049011c, data_104940a0, data_102d36d0, Token,
                            data_10485ed4, data_10486d3c, data_102d36c0, Token, data_10485ed0,
                            data_10486d38, data_102d36b0);

extern "C" bool fn_0350bfd4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
