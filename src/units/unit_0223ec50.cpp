#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1005f670[];

extern "C" void* fn_0223e9ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1005f670;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0223ea18(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_0294c4d4(void* owner, int value, int a, int b);

extern "C" void fn_029505e4(void* owner, int value);

extern "C" int fn_02b62a40();

extern "C" void fn_02b7580c(void* owner);

namespace {
struct OwnerEnabledGate {
    void* owner;
    char unknown_4[0xC];
    unsigned char* enabled;
};
} // namespace

extern "C" int fn_0223ea6c(void* object) {
    fn_02b7580c(static_cast<OwnerEnabledGate*>(object)->owner);
    int value = fn_02b62a40();
    fn_029505e4(static_cast<OwnerEnabledGate*>(object)->owner, value);
    if (*static_cast<OwnerEnabledGate*>(object)->enabled != 0) {
        fn_0294c4d4(static_cast<OwnerEnabledGate*>(object)->owner, value, 1, 1);
    }
    return 1;
}

extern "C" bool fn_0223eae0(void*, void*) { return true; }

extern "C" bool fn_0223eca4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0223ece8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0223ecf4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0223ed00(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0223ed0c(void*) { return false; }

extern "C" bool fn_0223ed14(void*) { return false; }

extern "C" void fn_0223ed20(void*) {}

extern "C" bool fn_0223ed24(void* p) { return false; }

extern "C" bool fn_0223ed2c(void* p) { return false; }

extern "C" bool fn_0223ed34(void*) { return true; }

extern "C" void fn_0223ed3c(void*) {}

extern "C" void* fn_0223ed40(void*, void*) { return 0; }

extern "C" int fn_0223ed48(const void*) { return 0; }

extern "C" bool fn_0223ed50(void*, void*, void*) { return true; }

extern "C" void* fn_0223ed58(const void*) { return 0; }

extern "C" bool fn_0223ed60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0223ed74(void*) {}

extern "C" void* fn_0223ed78(const void*, unsigned int) { return 0; }

extern "C" bool fn_0223ef14(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488f88, data_10488f8c, data_1005f648, Token,
                            data_10485ed4, data_10486d3c, data_1005f638, Token, data_10485ed0,
                            data_10486d38, data_1005f628);

extern "C" bool fn_0223ef1c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
