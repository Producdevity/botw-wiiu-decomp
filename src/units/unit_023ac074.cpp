#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009cee8[];

extern "C" void* fn_023abec0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009cee8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023abf24(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023abf78(void*, void*) { return true; }

extern "C" void fn_023abf80(void* p) { *((unsigned char*)p + 11) |= 4; }

typedef int s32;

typedef float f32;

extern "C" void fn_0318f2f4(void*, float*, int);

extern "C" int fn_037a4ed8(void*);

extern "C" f32 data_1009cea0;

extern "C" void fn_023ac02c(void** object) {
    struct {
        f32 value;
    } args;
    s32 target;

    target = fn_037a4ed8(*object);
    if (target != 0) {
        args.value = data_1009cea0;
        fn_0318f2f4((void*)target, &args.value, 0);
    }
}

extern "C" bool fn_023ac138(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ac144(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023ac150(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023ac15c(void*) { return false; }

extern "C" bool fn_023ac164(void*) { return false; }

extern "C" bool fn_023ac16c(void* p) { return true; }

extern "C" bool fn_023ac174(void* p) { return false; }

extern "C" bool fn_023ac17c(void* p) { return false; }

extern "C" bool fn_023ac184(void*) { return true; }

extern "C" void fn_023ac18c(void*) {}

extern "C" void* fn_023ac190(void*, void*) { return 0; }

extern "C" int fn_023ac198(const void*) { return 0; }

extern "C" bool fn_023ac1a0(void*, void*, void*) { return true; }

extern "C" void* fn_023ac1a8(const void*) { return 0; }

extern "C" bool fn_023ac1b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ac1c4(void*) {}

extern "C" void* fn_023ac1c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ac1d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a594, data_1048a598, data_1009cec4, Token,
                            data_10485ed4, data_10486d3c, data_1009ceb4, Token, data_10485ed0,
                            data_10486d38, data_1009cea4);

extern "C" bool fn_023ac1d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
