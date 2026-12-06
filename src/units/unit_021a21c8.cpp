#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003d6bc[];

extern "C" void* fn_021a20b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003d6bc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021a2118(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef int s32;

extern "C" void fn_03077310(void*);

namespace {
struct State {
    unsigned char unknown_0[0x14];
    s32 value;
};
} // namespace

extern "C" void* data_1046d6c8;

extern "C" s32 fn_021a216c(void* object) {
    if (data_1046d6c8 == 0) {
        return 0;
    }
    ((State*)data_1046d6c8)->value = 0;
    fn_03077310(object);
    return 1;
}

extern "C" bool fn_021a21bc(void*, void*) { return true; }

extern "C" bool fn_021a23dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a23e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a23f4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a2400(void*) { return false; }

extern "C" bool fn_021a2408(void*) { return false; }

extern "C" void fn_021a2414(void*) {}

extern "C" bool fn_021a2418(void* p) { return false; }

extern "C" bool fn_021a2420(void* p) { return false; }

extern "C" bool fn_021a2428(void*) { return true; }

extern "C" void fn_021a2430(void*) {}

extern "C" void* fn_021a2434(void*, void*) { return 0; }

extern "C" int fn_021a243c(const void*) { return 0; }

extern "C" bool fn_021a2444(void*, void*, void*) { return true; }

extern "C" void* fn_021a244c(const void*) { return 0; }

extern "C" bool fn_021a2454(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a2468(void*) {}

extern "C" void* fn_021a246c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a2478(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488340, data_10488344, data_1003d698, Token,
                            data_10485ed4, data_10486d3c, data_1003d688, Token, data_10485ed0,
                            data_10486d38, data_1003d678);

extern "C" bool fn_021a2480(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
