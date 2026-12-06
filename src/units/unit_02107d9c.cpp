#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02108060(void*, const void*);

extern "C" unsigned char data_10022428[];

extern "C" void* fn_02107590(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(152);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02108060(storage, a);
    *(const void**)((char*)storage + 12) = data_10022428;
    *(unsigned*)((char*)storage + 148) = 0;
    return storage;
}

extern "C" void fn_02108130(void* object, unsigned flags);

extern "C" void fn_021075fc(void* object, unsigned flags) {
    teardown::destroy<fn_02108130, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_021082a0(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100223f4;

namespace {
struct MemberPairBinder {
    char unknown_0[0x94];
    char member_94[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02107650(void* object) {
    Pair pair;

    fn_021082a0(object);
    pair.second = &data_10263910;
    pair.first = &data_100223f4;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_94, &pair.first);
}

extern "C" bool fn_02107df0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02107dfc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02107e08(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02107e14(void*) { return false; }

extern "C" bool fn_02107e1c(void*) { return false; }

extern "C" bool fn_02107e24(void* p) { return true; }

extern "C" bool fn_02107e2c(void* p) { return false; }

extern "C" bool fn_02107e34(void* p) { return false; }

extern "C" bool fn_02107e3c(void*) { return true; }

extern "C" void fn_02107e44(void*) {}

extern "C" void* fn_02107e48(void*, void*) { return 0; }

extern "C" int fn_02107e50(const void*) { return 0; }

extern "C" bool fn_02107e58(void*, void*, void*) { return true; }

extern "C" void* fn_02107e60(const void*) { return 0; }

extern "C" bool fn_02107e68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02107e7c(void*) {}

extern "C" void* fn_02107e80(const void*, unsigned int) { return 0; }

extern "C" bool fn_02107e88(void*, const void*) { return true; }

extern "C" float fn_02107e90(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN7(BattleCloseDangerAvoidRunRuntimeType, Token, data_104878b8,
                            data_104878b4, data_100223d4, Token, data_104878b0, data_104878ac,
                            data_100223c4, Pointer, data_104878a8, data_104878a4, data_100223b4,
                            Token, data_104877a8, data_104877a4, data_100223a4, Token,
                            data_104877a0, data_1048779c, data_10022394, Pointer, data_10485ed4,
                            data_10486d3c, data_10022384, Token, data_10485ed0, data_10486d38,
                            data_10022374);

extern "C" bool fn_02107e9c(const void*, const RuntimeTag* other) {
    return BattleCloseDangerAvoidRunRuntimeType::isDerivedFrom(other);
}
