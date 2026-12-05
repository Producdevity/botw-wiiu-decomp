#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021fa590(void*, const void*);

extern "C" unsigned char data_10050444[];

extern "C" void* fn_021fbd10(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(112);
        if (!storage)
            return storage;
    }
    fn_021fa590(storage, arg);
    *(const void**)((char*)storage + 12) = data_10050444;
    return storage;
}

extern "C" void fn_021fa658(void* object, unsigned flags);

extern "C" void fn_021fbd74(void* object, unsigned flags) {
    teardown::destroy<fn_021fa658, 0, 0>(object, flags);
}

extern "C" bool fn_021fbe58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021fbe64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021fbe70(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021fbe7c(void*) { return false; }

extern "C" bool fn_021fbe84(void*) { return false; }

extern "C" bool fn_021fbe8c(void* p) { return true; }

extern "C" bool fn_021fbe94(void* p) { return false; }

extern "C" bool fn_021fbe9c(void* p) { return false; }

extern "C" bool fn_021fbea4(void*) { return true; }

extern "C" void fn_021fbeac(void*) {}

extern "C" void* fn_021fbeb0(void*, void*) { return 0; }

extern "C" int fn_021fbeb8(const void*) { return 0; }

extern "C" bool fn_021fbec0(void*, void*, void*) { return true; }

extern "C" void* fn_021fbec8(const void*) { return 0; }

extern "C" bool fn_021fbed0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021fbee4(void*) {}

extern "C" void* fn_021fbee8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021fbef0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488a00, data_10488a04, data_1005042c, Pointer,
                            data_104889f0, data_104889f4, data_1005041c, Pointer, data_10485ed4,
                            data_10486d3c, data_1005040c, Pointer, data_10485ed0, data_10486d38,
                            data_100503fc);

extern "C" bool fn_021fbef8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
