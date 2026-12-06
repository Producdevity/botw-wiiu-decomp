#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" void fn_0325ff5c() {}

extern "C" bool fn_0325ff60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0325ff6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0325ff78(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0325ff84(void*) { return false; }

extern "C" bool fn_0325ff8c(void*) { return false; }

extern "C" bool fn_0325ff94(void* p) { return true; }

extern "C" bool fn_0325ff9c(void* p) { return false; }

extern "C" bool fn_0325ffa4(void* p) { return false; }

extern "C" bool fn_0325ffac(void*) { return true; }

extern "C" void fn_0325ffb4(void*) {}

extern "C" void* fn_0325ffb8(void*, void*) { return 0; }

extern "C" int fn_0325ffc0(const void*) { return 0; }

extern "C" bool fn_0325ffc8(void*, void*, void*) { return true; }

extern "C" void* fn_0325ffd0(const void*) { return 0; }

extern "C" bool fn_0325ffd8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0325ffec(void*) {}

extern "C" void* fn_0325fff0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0325fff8(void*, const void*) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032600b8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

namespace {
struct Vtable {
    char unknown_0[0x104];
    void* (*method_104)(void*);
};

struct OwnerVtableLookupTarget {
    void* owner;
    char unknown_4[8];
    Vtable* vtable;
};
} // namespace

extern "C" void fn_0379884c(void*, void*);

extern "C" void fn_032602d4(void* self) {
    Vtable* vtable = static_cast<OwnerVtableLookupTarget*>(self)->vtable;
    void* target = vtable->method_104(self);
    if (target != 0) {
        fn_0379884c(static_cast<OwnerVtableLookupTarget*>(self)->owner, target);
    }
}

extern "C" unsigned data_1054c8c0;

extern "C" float data_1054c8c4;

extern "C" float data_1054c8c8;

extern "C" unsigned data_1054c8cc;

extern "C" const float data_1029987c;

extern "C" const float data_10299880;

extern "C" void fn_03260758() {
    data_1054c8c0 = 0;
    data_1054c8c4 = data_1029987c;
    data_1054c8c8 = data_10299880;
    data_1054c8cc = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487680, data_10487684, data_10299834, Token,
                            data_10485ed4, data_10486d3c, data_10299814, Token, data_10485ed0,
                            data_10486d38, data_10299804);

extern "C" bool fn_03260798(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_03260b94(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}
