#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_032d3604(void* object, unsigned flags);

extern "C" void fn_0229f01c(void* object, unsigned flags) {
    teardown::destroy<fn_032d3604, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_032d44e0(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1006fec8;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x34];
    unsigned char member_34[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0229f948(void* object) {
    TypeRecord record;

    fn_032d44e0(object);
    record.base = &data_10263910;
    record.type = &data_1006fec8;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_34, &record.type);
}

extern "C" unsigned data_104b2bec;

extern "C" float data_104b2bf0;

extern "C" float data_104b2bf4;

extern "C" unsigned data_104b2bf8;

extern "C" const float data_1006fed4;

extern "C" const float data_1006fed8;

extern "C" void fn_0229f99c() {
    data_104b2bec = 0;
    data_104b2bf0 = data_1006fed4;
    data_104b2bf4 = data_1006fed8;
    data_104b2bf8 = 0x8004efu;
}

extern "C" bool fn_0229f9dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229f9e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229f9f4(void* p) { return false; }

extern "C" bool fn_0229f9fc(void* p) { return false; }

extern "C" bool fn_0229fa04(void* p) { return true; }

extern "C" bool fn_0229fa0c(void* p) { return false; }

extern "C" bool fn_0229fa14(void* p) { return false; }

extern "C" bool fn_0229fa1c(void* p) { return true; }

extern "C" void* fn_0229fa28(void*, void*) { return 0; }

extern "C" int fn_0229fa30(const void*) { return 0; }

extern "C" bool fn_0229fa38(void* p) { return true; }

extern "C" void* fn_0229fa40(const void*) { return 0; }

extern "C" bool fn_0229fa48(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229fa5c(void*) {}

extern "C" void* fn_0229fa60(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229fa68(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104895c0, data_104895c4, data_1006fea0, Pointer,
                            data_104874d8, data_104874dc, data_1006fe90, Pointer, data_10485ed4,
                            data_10486d3c, data_1006fe80, Pointer, data_10485ed0, data_10486d38,
                            data_1006fe70);

extern "C" bool fn_0229fafc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
