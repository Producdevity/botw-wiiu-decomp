#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void* fn_0308e5a0(unsigned, void*, int);

extern "C" void* fn_0312534c(void*);

namespace {
struct ComponentOwner {
    unsigned char unknown_0[0x18];
    void* component;
};
} // namespace

extern "C" s32 fn_023834fc(void* object_ptr, void* heap) {
    ComponentOwner* object = static_cast<ComponentOwner*>(object_ptr);
    void* component = fn_0308e5a0(0x70U, heap, 4);
    if (component != 0) {
        component = fn_0312534c(component);
    }
    object->component = component;
    return 1;
}

extern "C" void fn_02383674(void*) {}

extern "C" unsigned data_104bd4a4;

extern "C" float data_104bd4a8;

extern "C" float data_104bd4ac;

extern "C" unsigned data_104bd4b0;

extern "C" const float data_1009459c;

extern "C" const float data_100945a0;

extern "C" void fn_0238367c() {
    data_104bd4a4 = 0;
    data_104bd4a8 = data_1009459c;
    data_104bd4ac = data_100945a0;
    data_104bd4b0 = 0x8004efu;
}

extern "C" bool fn_023836bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023836c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023836d4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023836e0(void*) { return false; }

extern "C" bool fn_023836e8(void*) { return false; }

extern "C" bool fn_023836f0(void* p) { return true; }

extern "C" bool fn_023836f8(void* p) { return false; }

extern "C" bool fn_02383700(void* p) { return false; }

extern "C" bool fn_02383708(void*) { return true; }

extern "C" void fn_02383710(void*) {}

extern "C" void* fn_02383714(void*, void*) { return 0; }

extern "C" int fn_0238371c(const void*) { return 0; }

extern "C" bool fn_02383724(void*, void*, void*) { return true; }

extern "C" void* fn_0238372c(const void*) { return 0; }

extern "C" bool fn_02383734(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02383748(void*) {}

extern "C" void* fn_0238374c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02383754(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a2b0, data_1048a2b4, data_10094588, Token,
                            data_10485ed4, data_10486d3c, data_10094578, Token, data_10485ed0,
                            data_10486d38, data_10094568);

extern "C" bool fn_0238375c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
