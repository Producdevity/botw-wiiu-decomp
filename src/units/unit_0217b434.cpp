#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_02175efc(void* object, unsigned flags);

extern "C" void fn_0217a334(void* object, unsigned flags) {
    teardown::destroy<fn_02175efc, 0, 0>(object, flags);
}

extern "C" bool fn_0217a58c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0217a598(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0217a5a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0217a5b0(void* p) { return false; }

extern "C" bool fn_0217a5b8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104880b0, data_104880b4, data_100369a8, Pointer,
                            data_10487eb8, data_10487ebc, data_10036998, Pointer, data_10485ed4,
                            data_10486d3c, data_10036988, Pointer, data_10485ed0, data_10486d38,
                            data_10036978);

extern "C" bool fn_0217a62c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void* fn_0308e5a0(unsigned int, void*, int);

namespace {
struct ListHead {
    int first;
    int last;
};

struct ListSlotOwner {
    char unknown_0[0x54];
    ListHead* list;
};
} // namespace

extern "C" int fn_0217a890(void* object, void* heap) {
    ListHead* list = (ListHead*)fn_0308e5a0(8, heap, 4);
    if (list != 0) {
        list->first = 0;
        list->last = 0;
    }
    static_cast<ListSlotOwner*>(object)->list = list;
    return 1;
}

extern "C" bool fn_0217b4c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0217b4d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0217b4e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0217b4ec(void* p) { return false; }

extern "C" bool fn_0217b4f4(void* p) { return false; }

extern "C" bool fn_0217b4fc(void* p) { return true; }

extern "C" bool fn_0217b504(void* p) { return false; }

extern "C" bool fn_0217b50c(void* p) { return false; }

extern "C" bool fn_0217b514(void* p) { return true; }

extern "C" void* fn_0217b520(void*, void*) { return 0; }

extern "C" int fn_0217b528(const void*) { return 0; }

extern "C" bool fn_0217b530(void* p) { return true; }

extern "C" void* fn_0217b538(const void*) { return 0; }

extern "C" bool fn_0217b540(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0217b554(void*) {}

extern "C" void* fn_0217b558(const void*, unsigned int) { return 0; }

extern "C" bool fn_0217b560(void*, const void*) { return true; }
