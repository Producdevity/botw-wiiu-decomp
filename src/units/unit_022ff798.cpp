#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022ff980(void*, const void*);

extern "C" unsigned char data_1007dce0[];

extern "C" void* fn_022ff674(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022ff980(storage, a);
    *(const void**)((char*)storage + 12) = data_1007dce0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_022ffa0c(void* object, unsigned flags);

extern "C" void fn_022ff6e0(void* object, unsigned flags) {
    teardown::destroy<fn_022ffa0c, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_022ffbac(void*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1007dcc8;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x24];
    unsigned char member_24[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_022ff744(void* object) {
    TypeRecord record;

    fn_022ffbac(object);
    record.base = &data_10263910;
    record.type = &data_1007dcc8;
    fn_030ea03c(object, static_cast<SubobjectOwner*>(object)->member_24, &record.type);
}

extern "C" unsigned data_104b61f4;

extern "C" float data_104b61f8;

extern "C" float data_104b61fc;

extern "C" unsigned data_104b6200;

extern "C" const float data_1007dcd8;

extern "C" const float data_1007dcdc;

extern "C" void fn_022ff798() {
    data_104b61f4 = 0;
    data_104b61f8 = data_1007dcd8;
    data_104b61fc = data_1007dcdc;
    data_104b6200 = 0x8004efu;
}

extern "C" bool fn_022ff7d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ff7e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ff7f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ff7fc(void*) { return false; }

extern "C" bool fn_022ff804(void*) { return false; }

extern "C" bool fn_022ff80c(void* p) { return true; }

extern "C" bool fn_022ff814(void* p) { return false; }

extern "C" bool fn_022ff81c(void* p) { return false; }

extern "C" bool fn_022ff824(void*) { return true; }

extern "C" void fn_022ff82c(void*) {}

extern "C" void* fn_022ff830(void*, void*) { return 0; }

extern "C" int fn_022ff838(const void*) { return 0; }

extern "C" bool fn_022ff840(void*, void*, void*) { return true; }

extern "C" void* fn_022ff848(const void*) { return 0; }

extern "C" bool fn_022ff850(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ff864(void*) {}

extern "C" void* fn_022ff868(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ff870(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104870ac, data_10489b2c, data_1007dcb8, Pointer,
                            data_104870a8, data_104870a4, data_1007dca8, Pointer, data_10485ed4,
                            data_10486d3c, data_1007dc98, Pointer, data_10485ed0, data_10486d38,
                            data_1007dc88);

extern "C" bool fn_022ff878(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
