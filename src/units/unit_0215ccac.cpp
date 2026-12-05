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

extern "C" void* fn_0215c27c(void* storage) {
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

extern "C" void fn_0215c38c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0215c3e0(void* p) { return true; }

extern "C" void fn_0215c9f4() {}

typedef int s32;

extern "C" int fn_0215c9f8(void*);

extern "C" int fn_0215ca64(void*);

extern "C" s32 fn_0215ca90(void* object) {
    if ((fn_0215c9f8(object) == 0) || (fn_0215ca64(object) == 0)) {
        return 0;
    }
    return 1;
}

extern "C" bool fn_0215ced4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0215cee0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0215ceec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0215cef8(void* p) { return false; }

extern "C" bool fn_0215cf00(void* p) { return false; }

extern "C" bool fn_0215cf08(void* p) { return true; }

extern "C" bool fn_0215cf10(void* p) { return false; }

extern "C" bool fn_0215cf18(void* p) { return false; }

extern "C" bool fn_0215cf20(void* p) { return true; }

extern "C" void* fn_0215cf2c(void*, void*) { return 0; }

extern "C" int fn_0215cf34(const void*) { return 0; }

extern "C" bool fn_0215cf3c(void* p) { return true; }

extern "C" void* fn_0215cf44(const void*) { return 0; }

extern "C" bool fn_0215cf4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0215cf60(void*) {}

extern "C" void* fn_0215cf64(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215cf6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487e98, data_10487e9c, data_10031174, Token,
                            data_10485ed4, data_10486d3c, data_10031164, Token, data_10485ed0,
                            data_10486d38, data_10031154);

extern "C" bool fn_0215cf74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
