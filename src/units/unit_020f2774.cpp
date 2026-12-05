#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020f2564(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_020f2630(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef int s32;

extern "C" void fn_020f2374(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1001e6e8;

extern "C" void fn_020f2720(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_020f2374(object);
    pair.shared = &data_10263910;
    pair.data = &data_1001e6e8;
    fn_030e9b44(object, (char*)object + 0x14, &pair.data);
}

extern "C" bool fn_020f27c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020f27d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020f27e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020f27ec(void*) { return false; }

extern "C" bool fn_020f27f4(void*) { return false; }

extern "C" bool fn_020f27fc(void* p) { return true; }

extern "C" bool fn_020f2804(void* p) { return false; }

extern "C" bool fn_020f280c(void* p) { return false; }

extern "C" bool fn_020f2814(void*) { return true; }

extern "C" void fn_020f281c(void*) {}

extern "C" void* fn_020f2820(void*, void*) { return 0; }

extern "C" int fn_020f2828(const void*) { return 0; }

extern "C" bool fn_020f2830(void*, void*, void*) { return true; }

extern "C" void* fn_020f2838(const void*) { return 0; }

extern "C" bool fn_020f2840(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020f2854(void*) {}

extern "C" void* fn_020f2858(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f2860(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048773c, data_10487740, data_1001e6d4, Pointer,
                            data_10486d80, data_10486d84, data_1001e6c4, Pointer, data_10485ed4,
                            data_10486d3c, data_1001e6b4, Pointer, data_10485ed0, data_10486d38,
                            data_1001e6a4);

extern "C" bool fn_020f2868(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
