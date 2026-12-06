#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

typedef unsigned char u8;

namespace {
struct Node {
    unsigned char unknown_0[0xB];
    unsigned char flags;
};
} // namespace

extern "C" int fn_03794838(void*, void*, void*);

extern "C" u8 fn_0224dbd4(void* object) {
    s32 result = 1;
    if (fn_03794838(object, 0, 0) == 0 && !(((Node*)object)->flags & 1)) {
        result = 0;
    }
    return result;
}

extern "C" void* fn_0308e5a0(unsigned int, void*, int);

namespace {
struct ListHead {
    int first;
    int last;
};

struct ListSlotOwner {
    char unknown_0[0x48];
    ListHead* list;
};
} // namespace

extern "C" int fn_0224dd90(void* object, void* heap) {
    ListHead* list = (ListHead*)fn_0308e5a0(8, heap, 4);
    if (list != 0) {
        list->first = 0;
        list->last = 0;
    }
    static_cast<ListSlotOwner*>(object)->list = list;
    return 1;
}

typedef unsigned int u32;

extern "C" void fn_0339a0c4(void*);

extern "C" s32 fn_0224e5fc(void** handle, void** message) {
    void* const* vtable;
    if ((u32) * ((u32 * (*)(void**))(vtable = *(void* const**)message)[9])(message) ==
        0x03000003U) {
        fn_0339a0c4(*handle);
    }
    return 0;
}

extern "C" unsigned data_104af91c;

extern "C" float data_104af920;

extern "C" float data_104af924;

extern "C" unsigned data_104af928;

extern "C" const float data_10061370;

extern "C" const float data_10061374;

extern "C" void fn_0224e658() {
    data_104af91c = 0;
    data_104af920 = data_10061370;
    data_104af924 = data_10061374;
    data_104af928 = 0x8004efu;
}

extern "C" bool fn_0224e698(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0224e6a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0224e6b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0224e6bc(void* p) { return false; }

extern "C" bool fn_0224e6c4(void* p) { return false; }

extern "C" bool fn_0224e6cc(void* p) { return true; }

extern "C" bool fn_0224e6d4(void* p) { return false; }

extern "C" bool fn_0224e6dc(void* p) { return true; }

extern "C" void* fn_0224e6e8(void*, void*) { return 0; }

extern "C" int fn_0224e6f0(const void*) { return 0; }

extern "C" bool fn_0224e6f8(void* p) { return true; }

extern "C" void* fn_0224e700(const void*) { return 0; }

extern "C" bool fn_0224e708(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0224e71c(void*) {}

extern "C" void* fn_0224e720(const void*, unsigned int) { return 0; }

extern "C" bool fn_0224e728(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486e9c, data_10486ea0, data_100612cc, Token,
                            data_10485ed4, data_10486d3c, data_100612bc, Token, data_10485ed0,
                            data_10486d38, data_100612ac);

extern "C" bool fn_0224e730(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
