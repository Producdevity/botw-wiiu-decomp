#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10063100[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02254404(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02256f18(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(268);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02254404(storage, a);
    *(const void**)((char*)storage + 12) = data_10063100;
    void* member = (char*)storage + 256;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned char*)((char*)storage + 264) = 0;
    return storage;
}

extern "C" void fn_02254478(void* object, unsigned flags);

extern "C" void fn_02256fb4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02254478, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_02254514(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100630e8;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x100];
    unsigned char member_100[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_022572a4(void* object) {
    TypeRecord record;

    fn_02254514(object);
    record.base = &data_10263910;
    record.type = &data_100630e8;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_100, &record.type);
}

extern "C" unsigned data_104b0444;

extern "C" float data_104b0448;

extern "C" float data_104b044c;

extern "C" unsigned data_104b0450;

extern "C" const float data_100630f8;

extern "C" const float data_100630fc;

extern "C" void fn_022572f8() {
    data_104b0444 = 0;
    data_104b0448 = data_100630f8;
    data_104b044c = data_100630fc;
    data_104b0450 = 0x8004efu;
}

extern "C" bool fn_02257338(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02257344(void* p) { return false; }

extern "C" bool fn_0225734c(void* p) { return false; }

extern "C" bool fn_02257354(void* p) { return true; }

extern "C" bool fn_0225735c(void* p) { return false; }

extern "C" bool fn_02257364(void* p) { return false; }

extern "C" bool fn_0225736c(void* p) { return true; }

extern "C" void* fn_02257378(void*, void*) { return 0; }

extern "C" int fn_02257380(const void*) { return 0; }

extern "C" bool fn_02257388(void* p) { return true; }

extern "C" void* fn_02257390(const void*) { return 0; }

extern "C" bool fn_02257398(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022573ac(void*) {}

extern "C" void* fn_022573b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022573b8(void*, const void*) { return true; }

extern "C" bool fn_022573d0(void* p) { return false; }

extern "C" float fn_022573e4(void* p) { return *(float*)(*(char**)((char*)p + 240) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104890a0, data_104890a4, data_100630d0, Pointer,
                            data_10489094, data_10489090, data_100630c0, Pointer, data_1048908c,
                            data_10489088, data_100630b0, Token, data_10485ed4, data_10486d3c,
                            data_100630a0, Token, data_10485ed0, data_10486d38, data_10063090);

extern "C" bool fn_022573f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
