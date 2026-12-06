#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e5a0(unsigned int, void*, int);

namespace {
struct ListHead {
    int first;
    int last;
};

struct ListSlotOwner {
    char unknown_0[0x38];
    ListHead* list;
};
} // namespace

extern "C" int fn_0206c8dc(void* object, void* heap) {
    ListHead* list = (ListHead*)fn_0308e5a0(8, heap, 4);
    if (list != 0) {
        list->first = 0;
        list->last = 0;
    }
    static_cast<ListSlotOwner*>(object)->list = list;
    return 1;
}

extern "C" bool fn_0206d2d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0206d2dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0206d2e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0206d2f4(void*) { return false; }

extern "C" bool fn_0206d2fc(void*) { return false; }

extern "C" bool fn_0206d304(void*) { return true; }

extern "C" bool fn_0206d30c(void*) { return false; }

extern "C" bool fn_0206d314(void*) { return true; }

extern "C" void* fn_0206d320(void*, void*) { return 0; }

extern "C" int fn_0206d328(const void*) { return 0; }

extern "C" bool fn_0206d330(void*) { return true; }

extern "C" void* fn_0206d338(const void*) { return 0; }

extern "C" bool fn_0206d340(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0206d354(void*) {}

extern "C" void* fn_0206d358(const void*, unsigned int) { return 0; }

extern "C" bool fn_0206d360(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486dec, data_10486df0, data_1000b47c, Token,
                            data_10485ed4, data_10486d3c, data_1000b46c, Token, data_10485ed0,
                            data_10486d38, data_1000b45c);

extern "C" bool fn_0206d368(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
