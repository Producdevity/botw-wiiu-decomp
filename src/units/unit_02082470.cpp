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

extern "C" void* fn_0208212c(void* storage) {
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

extern "C" void fn_022cc174(void* object, unsigned flags);

extern "C" void fn_020821f4(void* object, unsigned flags) {
    teardown::destroy<fn_022cc174, 0, 0>(object, flags);
}

extern "C" void* fn_02082404(void* p) { return (char*)p + 128; }

typedef int s32;

extern "C" void fn_022cc3e4(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1000f37c;

extern "C" void fn_0208241c(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_022cc3e4(object);
    pair.shared = &data_10263910;
    pair.data = &data_1000f37c;
    fn_030e9be0(object, (char*)object + 0x7C, &pair.data);
}

extern "C" bool fn_020824c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020824d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020824dc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020824e8(void* p) { return false; }

extern "C" bool fn_020824f0(void* p) { return false; }

extern "C" bool fn_020824f8(void* p) { return true; }

extern "C" bool fn_02082500(void* p) { return false; }

extern "C" bool fn_02082508(void* p) { return false; }

extern "C" bool fn_02082510(void* p) { return true; }

extern "C" void* fn_0208251c(void*, void*) { return 0; }

extern "C" int fn_02082524(const void*) { return 0; }

extern "C" bool fn_0208252c(void* p) { return true; }

extern "C" void* fn_02082534(const void*) { return 0; }

extern "C" bool fn_0208253c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02082550(void*) {}

extern "C" void* fn_02082554(const void*, unsigned int) { return 0; }

extern "C" bool fn_0208255c(void*, const void*) { return true; }

extern "C" unsigned fn_0208256c(void* p) { return *(unsigned*)(*(char**)((char*)p + 16) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487048, data_10487044, data_1000f360, Pointer,
                            data_10487040, data_1048703c, data_1000f350, Pointer, data_10487038,
                            data_10487034, data_1000f340, Token, data_10485ed4, data_10486d3c,
                            data_1000f330, Token, data_10485ed0, data_10486d38, data_1000f320);

extern "C" bool fn_02082578(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
