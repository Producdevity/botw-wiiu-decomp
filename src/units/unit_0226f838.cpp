#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021108f0(void* object, unsigned flags);

extern "C" void fn_0226eb70(void* object, unsigned flags) {
    teardown::destroy<fn_021108f0, 0, 0>(object, flags);
}

extern "C" void fn_0226ee8c(void* context);

extern "C" void fn_0226ee18(void* context);

extern "C" void fn_0226efbc(void* context) {
    __schedule_barrier();
    fn_0226ee8c(context);
    fn_0226ee18(context);
}

struct BeamMove;

extern "C" void fn_021115a8(BeamMove*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_10068538;

namespace {
struct MemberPairBinder {
    char unknown_0[0x44];
    char member_44[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0226f7e4(void* object) {
    Pair pair;
    fn_021115a8(static_cast<BeamMove*>(object));
    pair.second = &data_10263910;
    pair.first = &data_10068538;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_44, &pair);
}

extern "C" bool fn_0226f8ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226f8b8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0226f8c4(void* p) { return false; }

extern "C" bool fn_0226f8cc(void* p) { return false; }

extern "C" bool fn_0226f8d4(void* p) { return true; }

extern "C" bool fn_0226f8dc(void* p) { return false; }

extern "C" bool fn_0226f8e4(void* p) { return false; }

extern "C" bool fn_0226f8ec(void* p) { return true; }

extern "C" void* fn_0226f8f8(void*, void*) { return 0; }

extern "C" int fn_0226f900(const void*) { return 0; }

extern "C" bool fn_0226f908(void* p) { return true; }

extern "C" void* fn_0226f910(const void*) { return 0; }

extern "C" bool fn_0226f918(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0226f92c(void*) {}

extern "C" void* fn_0226f930(const void*, unsigned int) { return 0; }

extern "C" bool fn_0226f938(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104892a8, data_104892a4, data_1006848c, Pointer,
                            data_10487958, data_10487954, data_1006847c, Pointer, data_10485ed4,
                            data_10486d3c, data_1006846c, Pointer, data_10485ed0, data_10486d38,
                            data_1006845c);

extern "C" bool fn_0226f940(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
