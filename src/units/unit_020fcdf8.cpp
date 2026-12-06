#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_020fc9a4(const unsigned char*) { return false; }

extern "C" float fn_020fc9ac(void* p) { return *(float*)(*(char**)((char*)p + 28) + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020fb6f8(void*, const void*);

extern "C" unsigned char data_10020620[];

extern "C" void* fn_020fc9b8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(136);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_020fb6f8(storage, a);
    *(const void**)((char*)storage + 12) = data_10020620;
    *(unsigned*)((char*)storage + 132) = 0;
    return storage;
}

extern "C" bool fn_020fcab4(void* p) { return true; }

typedef int s32;

extern "C" void fn_020fb878(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100205fc;

namespace {
struct MemberPairBinder {
    char unknown_0[0x84];
    char member_84[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_020fcac8(void* object) {
    Pair pair;

    fn_020fb878(object);
    pair.second = &data_10263910;
    pair.first = &data_100205fc;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_84, &pair.first);
}

extern "C" bool fn_020fce4c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020fce58(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020fce64(void* p) { return false; }

extern "C" bool fn_020fce6c(void* p) { return false; }

extern "C" bool fn_020fce74(void* p) { return true; }

extern "C" bool fn_020fce7c(void* p) { return false; }

extern "C" bool fn_020fce84(void* p) { return false; }

extern "C" bool fn_020fce8c(void* p) { return true; }

extern "C" void* fn_020fce98(void*, void*) { return 0; }

extern "C" int fn_020fcea0(const void*) { return 0; }

extern "C" bool fn_020fcea8(void* p) { return true; }

extern "C" void* fn_020fceb0(const void*) { return 0; }

extern "C" bool fn_020fceb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020fcecc(void*) {}

extern "C" void* fn_020fced0(const void*, unsigned int) { return 0; }

extern "C" bool fn_020fced8(void*, const void*) { return true; }

extern "C" bool fn_020fcee0(const unsigned char*) { return false; }

extern "C" float fn_020fcee8(void* p) { return *(float*)(*(char**)((char*)p + 28) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487814, data_10487818, data_100205ec, Pointer,
                            data_1048780c, data_10487810, data_100205dc, Pointer, data_10487130,
                            data_10487158, data_100205a4, Token, data_10485ed4, data_10486d3c,
                            data_10020594, Token, data_10485ed0, data_10486d38, data_10020584);

extern "C" bool fn_020fcef4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
