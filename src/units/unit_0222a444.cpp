#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1005bf68;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_022296ac(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0222a190(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022296ac(storage, a);
    *(const void**)((char*)storage + 12) = &data_1005bf68;
    void* member = (char*)storage + 40;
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

extern "C" void fn_02229744(void* object, unsigned flags);

extern "C" void fn_0222a224(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02229744, 0, 0>(object, release_flags);
}

extern "C" bool fn_0222a278(void* p) { return true; }

typedef int s32;

extern "C" void fn_02229c50(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1005bf50;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x28];
    unsigned char member_28[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0222a28c(void* object) {
    TypeRecord record;

    fn_02229c50(object);
    record.base = &data_10263910;
    record.type = &data_1005bf50;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_28, &record.type);
}

extern "C" bool fn_0222a498(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0222a4a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0222a4b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0222a4bc(void* p) { return false; }

extern "C" bool fn_0222a4c4(void* p) { return false; }

extern "C" bool fn_0222a4cc(void* p) { return true; }

extern "C" bool fn_0222a4d4(void* p) { return false; }

extern "C" bool fn_0222a4dc(void* p) { return false; }

extern "C" bool fn_0222a4e4(void* p) { return true; }

extern "C" void* fn_0222a4f0(void*, void*) { return 0; }

extern "C" int fn_0222a4f8(const void*) { return 0; }

extern "C" bool fn_0222a500(void* p) { return true; }

extern "C" void* fn_0222a508(const void*) { return 0; }

extern "C" bool fn_0222a510(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0222a524(void*) {}

extern "C" void* fn_0222a528(const void*, unsigned int) { return 0; }

extern "C" bool fn_0222a530(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488e9c, data_10488ea0, data_1005bf40, Pointer,
                            data_10488e94, data_10488e98, data_1005bf30, Pointer, data_10485ed4,
                            data_10486d3c, data_1005bf20, Pointer, data_10485ed0, data_10486d38,
                            data_1005bf10);

extern "C" bool fn_0222a538(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
