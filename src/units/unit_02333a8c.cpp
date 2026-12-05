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

extern "C" void* fn_02332350(void* storage) {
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

extern "C" void fn_023324d8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02333ae0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02333aec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02333af8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02333b04(void* p) { return false; }

extern "C" bool fn_02333b0c(void* p) { return false; }

extern "C" bool fn_02333b14(void* p) { return true; }

extern "C" bool fn_02333b1c(void* p) { return false; }

extern "C" bool fn_02333b24(void* p) { return false; }

extern "C" bool fn_02333b2c(void* p) { return true; }

extern "C" void* fn_02333b38(void*, void*) { return 0; }

extern "C" int fn_02333b40(const void*) { return 0; }

extern "C" bool fn_02333b48(void* p) { return true; }

extern "C" void* fn_02333b50(const void*) { return 0; }

extern "C" bool fn_02333b58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02333b6c(void*) {}

extern "C" void* fn_02333b70(const void*, unsigned int) { return 0; }

extern "C" bool fn_02333b78(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489ea8, data_10489ea4, data_10087488, Token,
                            data_10485ed4, data_10486d3c, data_10087438, Token, data_10485ed0,
                            data_10486d38, data_10087428);

extern "C" bool fn_02333b80(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
