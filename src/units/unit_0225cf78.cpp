#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020f3fe4(void*, const void*);

extern "C" unsigned char data_100644d0[];

extern "C" void* fn_0225cd90(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(216);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_020f3fe4(storage, a);
    *(const void**)((char*)storage + 12) = data_100644d0;
    *(unsigned*)((char*)storage + 212) = 0;
    return storage;
}

extern "C" void fn_020f4078(void* object, unsigned flags);

extern "C" void fn_0225cdfc(void* object, unsigned flags) {
    teardown::destroy<fn_020f4078, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_020f422c(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100644b8;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0xD4];
    unsigned char member_d4[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0225ce60(void* object) {
    TypeRecord record;

    fn_020f422c(object);
    record.base = &data_10263910;
    record.type = &data_100644b8;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_d4, &record.type);
}

extern "C" bool fn_0225cfcc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0225cfd8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0225cfe4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225cff0(void*) { return false; }

extern "C" bool fn_0225cff8(void*) { return false; }

extern "C" bool fn_0225d000(void* p) { return true; }

extern "C" bool fn_0225d008(void* p) { return false; }

extern "C" bool fn_0225d010(void* p) { return false; }

extern "C" bool fn_0225d018(void*) { return true; }

extern "C" void fn_0225d020(void*) {}

extern "C" void* fn_0225d024(void*, void*) { return 0; }

extern "C" int fn_0225d02c(const void*) { return 0; }

extern "C" bool fn_0225d034(void*, void*, void*) { return true; }

extern "C" void* fn_0225d03c(const void*) { return 0; }

extern "C" bool fn_0225d044(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225d058(void*) {}

extern "C" void* fn_0225d05c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225d064(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489100, data_10489104, data_100644a8, Pointer,
                            data_1048778c, data_10487790, data_10064498, Pointer, data_10487784,
                            data_10487788, data_10064488, Token, data_10485ed4, data_10486d3c,
                            data_10064478, Token, data_10485ed0, data_10486d38, data_10064468);

extern "C" bool fn_0225d06c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
