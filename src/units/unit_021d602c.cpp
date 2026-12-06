#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021d81a8(void* object, unsigned flags);

extern "C" void fn_021d54c0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_021d81a8, 0, 0>(object, release_flags);
}

typedef unsigned char u8;

extern "C" void fn_021d8598(void*, void*);

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

namespace {
struct FlagPointerOwner {
    char unknown_0[0x78];
    u8* flag;
};
} // namespace

extern "C" void fn_021d5d38(void* object, void* other) {
    if (*static_cast<FlagPointerOwner*>(object)->flag != 0 && fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
        return;
    }
    fn_021d8598(object, other);
}

extern "C" bool fn_021d6080(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d608c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d6098(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d60a4(void* p) { return false; }

extern "C" bool fn_021d60ac(void* p) { return false; }

extern "C" bool fn_021d60b4(void* p) { return true; }

extern "C" bool fn_021d60bc(void* p) { return false; }

extern "C" bool fn_021d60c4(void* p) { return false; }

extern "C" bool fn_021d60cc(void* p) { return true; }

extern "C" void* fn_021d60d8(void*, void*) { return 0; }

extern "C" int fn_021d60e0(const void*) { return 0; }

extern "C" bool fn_021d60e8(void* p) { return true; }

extern "C" void* fn_021d60f0(const void*) { return 0; }

extern "C" bool fn_021d60f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d610c(void*) {}

extern "C" void* fn_021d6110(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d6118(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488688, data_10488684, data_100471e8, Pointer,
                            data_10488680, data_1048867c, data_100471d8, Pointer, data_10485ed4,
                            data_10486d3c, data_100471c8, Pointer, data_10485ed0, data_10486d38,
                            data_100471b8);

extern "C" bool fn_021d6128(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
