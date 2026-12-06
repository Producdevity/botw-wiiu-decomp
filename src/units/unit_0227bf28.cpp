#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023fe8ec(void*, const void*);

extern "C" unsigned char data_1006b084[];

extern "C" void* fn_0227bc08(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023fe8ec(storage, a);
    *(const void**)((char*)storage + 12) = data_1006b084;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

typedef int s32;

extern "C" void fn_023fea2c(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1006b058;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x18];
    unsigned char member_18[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0227bc74(void* object) {
    TypeRecord record;

    fn_023fea2c(object);
    record.base = &data_10263910;
    record.type = &data_1006b058;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_18, &record.type);
}

extern "C" bool fn_0227bf7c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0227bf88(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0227bf94(void*) { return false; }

extern "C" bool fn_0227bf9c(void*) { return false; }

extern "C" bool fn_0227bfa4(void* p) { return true; }

extern "C" bool fn_0227bfac(void*, void*) { return true; }

extern "C" bool fn_0227bfb4(void* p) { return false; }

extern "C" bool fn_0227bfbc(void* p) { return false; }

extern "C" bool fn_0227bfc4(void*) { return true; }

extern "C" void fn_0227bfcc(void*) {}

extern "C" void* fn_0227bfd0(void*, void*) { return 0; }

extern "C" int fn_0227bfd8(const void*) { return 0; }

extern "C" bool fn_0227bfe0(void*, void*, void*) { return true; }

extern "C" void* fn_0227bfe8(const void*) { return 0; }

extern "C" bool fn_0227bff0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0227c004(void*) {}

extern "C" void* fn_0227c008(const void*, unsigned int) { return 0; }

extern "C" bool fn_0227c010(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104893e8, data_104893ec, data_1006b048, Pointer,
                            data_10487388, data_10487384, data_1006b038, Pointer, data_10487130,
                            data_10487158, data_1006b028, Token, data_10485ed4, data_10486d3c,
                            data_1006b018, Token, data_10485ed0, data_10486d38, data_1006b008);

extern "C" bool fn_0227c018(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
