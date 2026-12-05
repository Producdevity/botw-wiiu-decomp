#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020f5094(void*, const void*);

extern "C" unsigned char data_1001f22c[];

extern "C" void* fn_020f4ae0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(112);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_020f5094(storage, a);
    *(const void**)((char*)storage + 12) = data_1001f22c;
    *(unsigned*)((char*)storage + 108) = 0;
    return storage;
}

extern "C" void fn_020f51a0(void* object, unsigned flags);

extern "C" void fn_020f4b4c(void* object, unsigned flags) {
    teardown::destroy<fn_020f51a0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_020f5b60(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1001f204;

extern "C" void fn_020f4bb0(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_020f5b60(object);
    pair.shared = &data_10263910;
    pair.data = &data_1001f204;
    fn_030e9be0(object, (char*)object + 0x6C, &pair.data);
}

extern "C" bool fn_020f4edc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020f4ee8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020f4ef4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020f4f00(void* p) { return false; }

extern "C" bool fn_020f4f08(void* p) { return false; }

extern "C" bool fn_020f4f10(void* p) { return true; }

extern "C" bool fn_020f4f18(void* p) { return false; }

extern "C" bool fn_020f4f20(void* p) { return false; }

extern "C" bool fn_020f4f28(void* p) { return true; }

extern "C" void* fn_020f4f34(void*, void*) { return 0; }

extern "C" int fn_020f4f3c(const void*) { return 0; }

extern "C" bool fn_020f4f44(void* p) { return true; }

extern "C" void* fn_020f4f4c(const void*) { return 0; }

extern "C" bool fn_020f4f54(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020f4f68(void*) {}

extern "C" void* fn_020f4f6c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f4f74(void*, const void*) { return true; }

extern "C" bool fn_020f4f7c(void* p) { return false; }

extern "C" bool fn_020f4f84(void* p) { return false; }

extern "C" float fn_020f4f8c(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104877b0, data_104877ac, data_1001f1f4, Pointer,
                            data_104877a0, data_1048779c, data_1001f1e4, Pointer, data_10485ed4,
                            data_10486d3c, data_1001f1d4, Pointer, data_10485ed0, data_10486d38,
                            data_1001f1c4);

extern "C" bool fn_020f4f98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
