#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

namespace {
struct InferredObject {
    unsigned char unknown_0[2296];
    unsigned int value;
};
} // namespace

extern "C" bool fn_0216a65c(const InferredObject* object) { return object->value != 0; }

extern "C" void fn_0216a66c(void* self) {
    char* base = (char*)self;
    int v = *(int*)(base + 2296);
    if (v != 0) {
        *(int*)(base + 2296) = v - 1;
    }
}

typedef int s32;

extern "C" void fn_020680ac(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100340c0;

namespace {
struct MemberPairBinder {
    char unknown_0[0x7D4];
    char member_7d4[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0216a95c(void* object) {
    Pair pair;

    fn_020680ac(object);
    pair.second = &data_10263910;
    pair.first = &data_100340c0;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_7d4, &pair.first);
}

extern "C" void fn_0216a9b0(void* p) { *(int*)((char*)p + 2296) = 3; }

extern "C" bool fn_0216adec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0216adf8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0216ae04(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0216ae10(void* p) { return false; }

extern "C" bool fn_0216ae18(void* p) { return false; }

extern "C" bool fn_0216ae20(void* p) { return true; }

extern "C" bool fn_0216ae28(void* p) { return false; }

extern "C" bool fn_0216ae30(void* p) { return true; }

extern "C" void* fn_0216ae3c(void*, void*) { return 0; }

extern "C" int fn_0216ae44(const void*) { return 0; }

extern "C" bool fn_0216ae4c(void* p) { return true; }

extern "C" void* fn_0216ae54(const void*) { return 0; }

extern "C" bool fn_0216ae5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0216ae70(void*) {}

extern "C" void* fn_0216ae74(const void*, unsigned int) { return 0; }

extern "C" bool fn_0216ae7c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487fa0, data_10487f9c, data_10034088, Pointer,
                            data_10486d58, data_10486d54, data_10034078, Pointer, data_10485ed4,
                            data_10486d3c, data_10034048, Pointer, data_10485ed0, data_10486d38,
                            data_10034038);

extern "C" bool fn_0216ae88(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
