#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10065144[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023679e8(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0225eecc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023679e8(storage, a);
    *(const void**)((char*)storage + 12) = data_10065144;
    void* member = (char*)storage + 108;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned char*)((char*)storage + 116) = 0;
    return storage;
}

extern "C" void fn_02367b30(void* object, unsigned flags);

extern "C" void fn_0225ef68(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02367b30, 0, 0>(object, release_flags);
}

extern "C" void fn_02367fdc(int);

extern "C" void fn_0225f034(int value) { fn_02367fdc(value); }

typedef int s32;

extern "C" void fn_0236801c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10065124;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x6C];
    unsigned char member_6c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0225f038(void* object) {
    TypeRecord record;

    fn_0236801c(object);
    record.base = &data_10263910;
    record.type = &data_10065124;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_6c, &record.type);
}

extern "C" bool fn_0225f164(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0225f170(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225f17c(void* p) { return false; }

extern "C" bool fn_0225f184(void* p) { return false; }

extern "C" bool fn_0225f18c(void* p) { return true; }

extern "C" bool fn_0225f194(void* p) { return false; }

extern "C" bool fn_0225f19c(void* p) { return false; }

extern "C" bool fn_0225f1a4(void* p) { return true; }

extern "C" void* fn_0225f1b0(void*, void*) { return 0; }

extern "C" int fn_0225f1b8(const void*) { return 0; }

extern "C" bool fn_0225f1c0(void* p) { return true; }

extern "C" void* fn_0225f1c8(const void*) { return 0; }

extern "C" bool fn_0225f1d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225f1e4(void*) {}

extern "C" void* fn_0225f1e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225f1f0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0225f248, Token, data_10489158, data_1048915c,
                            data_10065114, Token, data_10489118, data_1048911c, data_10065104,
                            Pointer, data_1048739c, data_104873a0, data_100650f4, Token,
                            data_10487388, data_10487384, data_100650e4, Token, data_10487130,
                            data_10487158, data_100650d4, Pointer, data_10485ed4, data_10486d3c,
                            data_100650c4, Token, data_10485ed0, data_10486d38, data_100650b4);

extern "C" bool fn_0225f248(const void*, const RuntimeTag* other) {
    return RuntimeType_0225f248::isDerivedFrom(other);
}
