#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02303c58(void*, const void*);

extern "C" unsigned char data_1007ef3c[];

extern "C" void* fn_0230478c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(340);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02303c58(storage, a);
    *(const void**)((char*)storage + 12) = data_1007ef3c;
    *(unsigned*)((char*)storage + 336) = 0;
    return storage;
}

extern "C" void fn_02303d00(void* object, unsigned flags);

extern "C" void fn_023047f8(void* object, unsigned flags) {
    teardown::destroy<fn_02303d00, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_023041d0(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1007ef28;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x150];
    unsigned char member_150[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_02304900(void* object) {
    TypeRecord record;

    fn_023041d0(object);
    record.base = &data_10263910;
    record.type = &data_1007ef28;
    fn_030e9be0(object, static_cast<SubobjectOwner*>(object)->member_150, &record.type);
}

extern "C" unsigned data_104b6420;

extern "C" float data_104b6424;

extern "C" float data_104b6428;

extern "C" unsigned data_104b642c;

extern "C" const float data_1007ef34;

extern "C" const float data_1007ef38;

extern "C" void fn_02304954() {
    data_104b6420 = 0;
    data_104b6424 = data_1007ef34;
    data_104b6428 = data_1007ef38;
    data_104b642c = 0x8004efu;
}

extern "C" bool fn_02304994(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023049a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023049ac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023049b8(void*) { return false; }

extern "C" bool fn_023049c0(void*) { return false; }

extern "C" bool fn_023049c8(void* p) { return true; }

extern "C" bool fn_023049d0(void* p) { return false; }

extern "C" bool fn_023049d8(void*) { return true; }

extern "C" void fn_023049e0(void*) {}

extern "C" void* fn_023049e4(void*, void*) { return 0; }

extern "C" int fn_023049ec(const void*) { return 0; }

extern "C" bool fn_023049f4(void*, void*, void*) { return true; }

extern "C" void* fn_023049fc(const void*) { return 0; }

extern "C" bool fn_02304a04(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02304a18(void*) {}

extern "C" void* fn_02304a1c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02304a24(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489b98, data_10489b9c, data_1007ef10, Pointer,
                            data_10489b8c, data_10489b88, data_1007ef00, Pointer, data_10489b84,
                            data_10489b80, data_1007eef0, Token, data_10485ed4, data_10486d3c,
                            data_1007eee0, Token, data_10485ed0, data_10486d38, data_1007eed0);

extern "C" bool fn_02304a2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
