#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023f9d34(void*, const void*);

extern "C" unsigned char data_10032f50[];

extern "C" void* fn_021646c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(140);
        if (!storage)
            return storage;
    }
    fn_023f9d34(storage, arg);
    *(const void**)((char*)storage + 12) = data_10032f50;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_023f9ebc(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_10032f38;

extern "C" s32 data_10032f3c;

extern "C" void fn_021647b4(void* object) {
    fn_023f9ebc(object);
    fn_037946f0(object, (s32)&data_10032f3c, 0, 0, 0, data_10032f38);
}

extern "C" bool fn_02164804(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02164810(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0216481c(void*) { return false; }

extern "C" bool fn_02164824(void*) { return false; }

extern "C" bool fn_0216482c(void* p) { return true; }

extern "C" bool fn_02164834(void*, void*) { return true; }

extern "C" bool fn_0216483c(void* p) { return false; }

extern "C" bool fn_02164844(void* p) { return false; }

extern "C" bool fn_0216484c(void*) { return true; }

extern "C" void fn_02164854(void*) {}

extern "C" void* fn_02164858(void*, void*) { return 0; }

extern "C" int fn_02164860(const void*) { return 0; }

extern "C" bool fn_02164868(void*, void*, void*) { return true; }

extern "C" void* fn_02164870(const void*) { return 0; }

extern "C" bool fn_02164878(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0216488c(void*) {}

extern "C" void* fn_02164890(const void*, unsigned int) { return 0; }

extern "C" bool fn_02164898(void*, const void*) { return true; }

extern "C" bool fn_021648a0(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487f40, data_10487f44, data_10032f28, Pointer,
                            data_10487f38, data_10487f3c, data_10032f18, Pointer, data_10485ed4,
                            data_10486d3c, data_10032ee0, Pointer, data_10485ed0, data_10486d38,
                            data_10032ed0);

extern "C" bool fn_021648a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
