#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0214e2f4(void*, const void*);

extern "C" unsigned char data_1007e008[];

extern "C" void* fn_0230028c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0214e2f4(storage, a);
    *(const void**)((char*)storage + 12) = data_1007e008;
    *(unsigned*)((char*)storage + 76) = 0;
    return storage;
}

extern "C" void fn_0214e3f8(void* object, unsigned flags);

extern "C" void fn_023002f8(void* object, unsigned flags) {
    teardown::destroy<fn_0214e3f8, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0214e984(void*);

extern "C" void fn_030ea084(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1007dfe8;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x4C];
    unsigned char member_4c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0230035c(void* object) {
    TypeRecord record;

    fn_0214e984(object);
    record.base = &data_10263910;
    record.type = &data_1007dfe8;
    fn_030ea084(object, static_cast<SubobjectOwner*>(object)->member_4c, &record.type);
}

extern "C" void fn_02300490(void* p, unsigned* q) {
    const unsigned* s = *(const unsigned**)((char*)p + 76);
    q[0] = s[0];
    q[1] = s[1];
    q[2] = s[2];
}

extern "C" unsigned data_104b6228;

extern "C" float data_104b622c;

extern "C" float data_104b6230;

extern "C" unsigned data_104b6234;

extern "C" const float data_1007e000;

extern "C" const float data_1007e004;

extern "C" void fn_023004dc() {
    data_104b6228 = 0;
    data_104b622c = data_1007e000;
    data_104b6230 = data_1007e004;
    data_104b6234 = 0x8004efu;
}

extern "C" bool fn_0230051c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02300528(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02300534(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02300540(void*) { return false; }

extern "C" bool fn_02300548(void*) { return false; }

extern "C" bool fn_02300550(void* p) { return true; }

extern "C" bool fn_02300558(void* p) { return false; }

extern "C" bool fn_02300560(void* p) { return false; }

extern "C" bool fn_02300568(void*) { return true; }

extern "C" void fn_02300570(void*) {}

extern "C" void* fn_02300574(void*, void*) { return 0; }

extern "C" int fn_0230057c(const void*) { return 0; }

extern "C" bool fn_02300584(void*, void*, void*) { return true; }

extern "C" void* fn_0230058c(const void*) { return 0; }

extern "C" bool fn_02300594(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023005a8(void*) {}

extern "C" void* fn_023005ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_023005b4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489b38, data_10489b3c, data_1007dfd8, Pointer,
                            data_10487d74, data_10487d70, data_1007dfc8, Pointer, data_10485ed4,
                            data_10486d3c, data_1007dfb8, Pointer, data_10485ed0, data_10486d38,
                            data_1007dfa8);

extern "C" bool fn_023005bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
