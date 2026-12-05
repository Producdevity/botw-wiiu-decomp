#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0326e65c(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" int fn_0326ea10(void* object) {
    *(unsigned char*)((char*)object + 16) = 0;
    return 1;
}

extern "C" unsigned data_1054c9d0;

extern "C" float data_1054c9d4;

extern "C" float data_1054c9d8;

extern "C" unsigned data_1054c9dc;

extern "C" const float data_1029be54;

extern "C" const float data_1029be58;

extern "C" void fn_0326ef20() {
    data_1054c9d0 = 0;
    data_1054c9d4 = data_1029be54;
    data_1054c9d8 = data_1029be58;
    data_1054c9dc = 0x8004efu;
}

extern "C" bool fn_0326ef60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0326ef6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0326ef78(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0326ef84(void* p) { return false; }

extern "C" bool fn_0326ef8c(void* p) { return false; }

extern "C" bool fn_0326ef94(void* p) { return true; }

extern "C" bool fn_0326ef9c(void* p) { return false; }

extern "C" bool fn_0326efa4(void* p) { return false; }

extern "C" bool fn_0326efac(void* p) { return true; }

extern "C" void* fn_0326efb8(void*, void*) { return 0; }

extern "C" int fn_0326efc0(const void*) { return 0; }

extern "C" bool fn_0326efc8(void* p) { return true; }

extern "C" void* fn_0326efd0(const void*) { return 0; }

extern "C" bool fn_0326efd8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0326efec(void*) {}

extern "C" void* fn_0326eff0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0326eff8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049013c, data_1049293c, data_1029bdc0, Token,
                            data_10485ed4, data_10486d3c, data_1029bdb0, Token, data_10485ed0,
                            data_10486d38, data_1029bda0);

extern "C" bool fn_0326f000(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
