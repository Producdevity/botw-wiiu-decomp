#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021e75c8(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 124);
    out[0] = *(const float*)(q + 0);
    out[1] = *(const float*)(q + 4);
    out[2] = *(const float*)(q + 8);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021e6fd0(void*, const void*);

extern "C" unsigned char data_1004c184[];

extern "C" void* fn_021e75e8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(132);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021e6fd0(storage, a);
    *(const void**)((char*)storage + 12) = data_1004c184;
    *(unsigned*)((char*)storage + 128) = 0;
    return storage;
}

extern "C" void fn_021e703c(void* object, unsigned flags);

extern "C" void fn_021e7654(void* object, unsigned flags) {
    teardown::destroy<fn_021e703c, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_021e70a0(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1004c160;

namespace {
struct MemberPairBinder {
    char unknown_0[0x80];
    char member_80[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_021e76b8(void* object) {
    Pair pair;

    fn_021e70a0(object);
    pair.second = &data_10263910;
    pair.first = &data_1004c160;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_80, &pair.first);
}

extern "C" unsigned data_104aac00;

extern "C" float data_104aac04;

extern "C" float data_104aac08;

extern "C" unsigned data_104aac0c;

extern "C" const float data_1004c17c;

extern "C" const float data_1004c180;

extern "C" void fn_021e7898() {
    data_104aac00 = 0;
    data_104aac04 = data_1004c17c;
    data_104aac08 = data_1004c180;
    data_104aac0c = 0x8004efu;
}

extern "C" bool fn_021e78d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e78e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e78f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e78fc(void*) { return false; }

extern "C" bool fn_021e7904(void*) { return false; }

extern "C" bool fn_021e790c(void* p) { return true; }

extern "C" bool fn_021e7914(void* p) { return false; }

extern "C" bool fn_021e791c(void* p) { return false; }

extern "C" bool fn_021e7924(void*) { return true; }

extern "C" void fn_021e792c(void*) {}

extern "C" void* fn_021e7930(void*, void*) { return 0; }

extern "C" int fn_021e7938(const void*) { return 0; }

extern "C" bool fn_021e7940(void*, void*, void*) { return true; }

extern "C" void* fn_021e7948(const void*) { return 0; }

extern "C" bool fn_021e7950(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e7964(void*) {}

extern "C" void* fn_021e7968(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e7970(void*, const void*) { return true; }

extern "C" bool fn_021e7978(void* p) { return true; }

extern "C" void fn_021e7980(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 124);
    out[0] = *(const float*)(q + 0);
    out[1] = *(const float*)(q + 4);
    out[2] = *(const float*)(q + 8);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488840, data_1048883c, data_1004c150, Pointer,
                            data_10488804, data_10488808, data_1004c140, Pointer, data_10487e58,
                            data_10487e5c, data_1004c130, Token, data_10485ed4, data_10486d3c,
                            data_1004c120, Token, data_10485ed0, data_10486d38, data_1004c110);

extern "C" bool fn_021e79a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
