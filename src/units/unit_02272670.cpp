#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1006921c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_022746ec(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02272058(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(84);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022746ec(storage, a);
    *(const void**)((char*)storage + 12) = &data_1006921c;
    void* member = (char*)storage + 76;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_022747b4(void* object, unsigned flags);

extern "C" void fn_022720ec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022747b4, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_022749f0(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100691f8;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x4C];
    unsigned char member_4c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_02272140(void* object) {
    TypeRecord record;

    fn_022749f0(object);
    record.base = &data_10263910;
    record.type = &data_100691f8;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_4c, &record.type);
}

extern "C" bool fn_02272898(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022728a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022728b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022728bc(void* p) { return false; }

extern "C" bool fn_022728c4(void* p) { return false; }

extern "C" bool fn_022728cc(void* p) { return true; }

extern "C" bool fn_022728d4(void* p) { return true; }

extern "C" bool fn_022728dc(void* p) { return false; }

extern "C" bool fn_022728e4(void* p) { return false; }

extern "C" bool fn_022728ec(void* p) { return true; }

extern "C" void* fn_022728f8(void*, void*) { return 0; }

extern "C" int fn_02272900(const void*) { return 0; }

extern "C" bool fn_02272908(void* p) { return true; }

extern "C" void* fn_02272910(const void*) { return 0; }

extern "C" bool fn_02272918(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0227292c(void*) {}

extern "C" void* fn_02272930(const void*, unsigned int) { return 0; }

extern "C" bool fn_02272938(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_10489318, data_1048931c, data_100691a8, Token,
                            data_10489310, data_10489314, data_10069198, Token, data_10489308,
                            data_1048930c, data_10069188, Token, data_104876f0, data_104876f4,
                            data_10069178, Token, data_10487388, data_10487384, data_10069168,
                            Token, data_10487130, data_10487158, data_10069158, Pointer,
                            data_10485ed4, data_10486d3c, data_10069148, Token, data_10485ed0,
                            data_10486d38, data_10069138);

extern "C" bool fn_02272940(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
