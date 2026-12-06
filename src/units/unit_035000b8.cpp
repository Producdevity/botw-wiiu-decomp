#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e5a0(unsigned int, void*, int);

namespace {
struct ListHead {
    int first;
    int last;
};

struct ListHeadAllocTarget {
    char unknown_0[0x1C];
    ListHead* list;
};
} // namespace

extern "C" int fn_034ff800(void* object, void* heap) {
    ListHead* list = (ListHead*)fn_0308e5a0(8, heap, 4);
    if (list != 0) {
        list->first = 0;
        list->last = 0;
    }
    static_cast<ListHeadAllocTarget*>(object)->list = list;
    return 1;
}

extern "C" bool fn_03500138(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03500144(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03500150(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0350015c(void* p) { return false; }

extern "C" bool fn_03500164(void* p) { return false; }

extern "C" bool fn_0350016c(void* p) { return true; }

extern "C" bool fn_03500174(void* p) { return false; }

extern "C" bool fn_0350017c(void* p) { return false; }

extern "C" bool fn_03500184(void* p) { return true; }

extern "C" void* fn_03500190(void*, void*) { return 0; }

extern "C" int fn_03500198(const void*) { return 0; }

extern "C" bool fn_035001a0(void* p) { return true; }

extern "C" void* fn_035001a8(const void*) { return 0; }

extern "C" bool fn_035001b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_035001c4(void*) {}

extern "C" void* fn_035001c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_035001d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd38, data_10493fec, data_102d14bc, Token,
                            data_10485ed4, data_10486d3c, data_102d14ac, Token, data_10485ed0,
                            data_10486d38, data_102d149c);

extern "C" bool fn_035001d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
