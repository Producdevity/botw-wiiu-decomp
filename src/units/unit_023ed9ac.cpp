#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022e6184(void* object, unsigned flags);

extern "C" void fn_023ed6c4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022e6184, 0, 0>(object, release_flags);
}

typedef float f32;

extern "C" void fn_022e5df4(void*);

extern "C" void fn_03793fcc(void*);

extern "C" void fn_037941f0(void*, void*, float);

extern "C" f32 data_100a7c94;

namespace {
struct SourceMemberOwner {
    char unknown_0[0x9C];
    void* source;
    char member[1];
};
} // namespace

extern "C" void fn_023ed758(void* object) {
    fn_037941f0(static_cast<SourceMemberOwner*>(object)->member,
                static_cast<SourceMemberOwner*>(object)->source, data_100a7c94);
    fn_03793fcc(static_cast<SourceMemberOwner*>(object)->member);
    fn_022e5df4(object);
}

extern "C" bool fn_023eda00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023eda0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023eda18(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023eda24(void* p) { return false; }

extern "C" bool fn_023eda2c(void* p) { return false; }

extern "C" bool fn_023eda34(void* p) { return true; }

extern "C" bool fn_023eda3c(void* p) { return false; }

extern "C" bool fn_023eda44(void* p) { return false; }

extern "C" bool fn_023eda4c(void* p) { return true; }

extern "C" void* fn_023eda58(void*, void*) { return 0; }

extern "C" int fn_023eda60(const void*) { return 0; }

extern "C" bool fn_023eda68(void* p) { return true; }

extern "C" void* fn_023eda70(const void*) { return 0; }

extern "C" bool fn_023eda78(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023eda8c(void*) {}

extern "C" void* fn_023eda90(const void*, unsigned int) { return 0; }

extern "C" bool fn_023eda98(void*, const void*) { return true; }

extern "C" int fn_023edaa0(void* p) { return 8192; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a8f4, data_1048a8f0, data_100a7c80, Pointer,
                            data_1048998c, data_10489990, data_100a7c70, Pointer, data_10489984,
                            data_10489988, data_100a7c60, Token, data_10485ed4, data_10486d3c,
                            data_100a7c50, Token, data_10485ed0, data_10486d38, data_100a7c40);

extern "C" bool fn_023edaa8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
