#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_031b0068(void* storage) {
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

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_031b013c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" int fn_031b0190(void* object) {
    *(unsigned char*)((char*)object + 16) = 0;
    return 1;
}

extern "C" bool fn_031b02bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_031b02c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_031b02d4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_031b02e0(void* p) { return false; }

extern "C" bool fn_031b02e8(void* p) { return false; }

extern "C" bool fn_031b02f0(void* p) { return true; }

extern "C" bool fn_031b02f8(void* p) { return false; }

extern "C" bool fn_031b0300(void* p) { return false; }

extern "C" bool fn_031b0308(void* p) { return true; }

extern "C" void* fn_031b0314(void*, void*) { return 0; }

extern "C" int fn_031b031c(const void*) { return 0; }

extern "C" bool fn_031b0324(void* p) { return true; }

extern "C" void* fn_031b032c(const void*) { return 0; }

extern "C" bool fn_031b0334(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_031b0348(void*) {}

extern "C" void* fn_031b034c(const void*, unsigned int) { return 0; }

extern "C" bool fn_031b0354(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe38, data_10492818, data_1028e584, Token,
                            data_10485ed4, data_10486d3c, data_1028e574, Token, data_10485ed0,
                            data_10486d38, data_1028e564);

extern "C" bool fn_031b035c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
