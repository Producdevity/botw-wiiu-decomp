#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023431ec(void*, const void*);

extern "C" unsigned char data_1008a39c[];

extern "C" void* fn_0234362c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(100);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023431ec(storage, a);
    *(const void**)((char*)storage + 12) = data_1008a39c;
    *(unsigned*)((char*)storage + 96) = 0;
    return storage;
}

extern "C" void fn_02343280(void* object, unsigned flags);

extern "C" void fn_02343698(void* object, unsigned flags) {
    teardown::destroy<fn_02343280, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_023432e4(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1008a38c;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x60];
    unsigned char member_60[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_02343778(void* object) {
    TypeRecord record;

    fn_023432e4(object);
    record.base = &data_10263910;
    record.type = &data_1008a38c;
    fn_030e9b44(object, static_cast<SubobjectOwner*>(object)->member_60, &record.type);
}

extern "C" bool fn_02343820(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0234382c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02343838(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02343844(void*) { return false; }

extern "C" bool fn_0234384c(void*) { return false; }

extern "C" bool fn_02343854(void* p) { return true; }

extern "C" bool fn_0234385c(void* p) { return false; }

extern "C" bool fn_02343864(void* p) { return false; }

extern "C" bool fn_0234386c(void*) { return true; }

extern "C" void fn_02343874(void*) {}

extern "C" void* fn_02343878(void*, void*) { return 0; }

extern "C" int fn_02343880(const void*) { return 0; }

extern "C" bool fn_02343888(void*, void*, void*) { return true; }

extern "C" void* fn_02343890(const void*) { return 0; }

extern "C" bool fn_02343898(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023438ac(void*) {}

extern "C" void* fn_023438b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023438b8(void*, const void*) { return true; }
