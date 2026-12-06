#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_021402f8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_0378da14(receiver + 4);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_0213ee34(void* object, unsigned flags);

extern "C" void fn_0214042c(void* object, unsigned flags) {
    teardown::destroy<fn_0213ee34, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0213efc0(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1002b820;

namespace {
struct MemberPairBinder {
    char unknown_0[0x58];
    char member_58[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_021405e4(void* object) {
    Pair pair;

    fn_0213efc0(object);
    pair.second = &data_10263910;
    pair.first = &data_1002b820;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_58, &pair.first);
}

extern "C" unsigned data_104a1740;

extern "C" float data_104a1744;

extern "C" float data_104a1748;

extern "C" unsigned data_104a174c;

extern "C" const float data_1002b830;

extern "C" const float data_1002b834;

extern "C" void fn_021406e0() {
    data_104a1740 = 0;
    data_104a1744 = data_1002b830;
    data_104a1748 = data_1002b834;
    data_104a174c = 0x8004efu;
}

extern "C" bool fn_02140720(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0214072c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02140738(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02140744(void* p) { return false; }

extern "C" bool fn_0214074c(void* p) { return false; }

extern "C" bool fn_02140754(void* p) { return true; }

extern "C" bool fn_0214075c(void* p) { return false; }

extern "C" bool fn_02140764(void* p) { return false; }

extern "C" bool fn_0214076c(void* p) { return true; }

extern "C" void* fn_02140778(void*, void*) { return 0; }

extern "C" int fn_02140780(const void*) { return 0; }

extern "C" bool fn_02140788(void* p) { return true; }

extern "C" void* fn_02140790(const void*) { return 0; }

extern "C" bool fn_02140798(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021407ac(void*) {}

extern "C" void* fn_021407b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021407b8(void*, const void*) { return true; }

extern "C" unsigned fn_021407c0(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

extern "C" unsigned fn_021407cc(void* p) { return *(unsigned*)(*(char**)((char*)p + 28) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487c60, data_10487c64, data_1002b808, Pointer,
                            data_10487c40, data_10487c44, data_1002b7f8, Pointer, data_10487c38,
                            data_10487c3c, data_1002b7e8, Token, data_10485ed4, data_10486d3c,
                            data_1002b7d8, Token, data_10485ed0, data_10486d38, data_1002b7c8);

extern "C" bool fn_021407d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
