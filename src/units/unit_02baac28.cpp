#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02ba8bf0(void*, const void*);

extern "C" unsigned char data_101b59f8[];

extern "C" unsigned char data_101b5b70[];

extern "C" void* fn_02baab3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02ba8bf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101b59f8;
    *(const void**)((char*)storage + 20) = data_101b5b70;
    return storage;
}

extern "C" unsigned data_1050e53c;

extern "C" float data_1050e540;

extern "C" float data_1050e544;

extern "C" unsigned data_1050e548;

extern "C" const float data_101b59f0;

extern "C" const float data_101b59f4;

extern "C" void fn_02baac28() {
    data_1050e53c = 0;
    data_1050e540 = data_101b59f0;
    data_1050e544 = data_101b59f4;
    data_1050e548 = 0x8004efu;
}

extern "C" bool fn_02baacf8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02baad04(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02baad10(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02baad1c(void*) { return false; }

extern "C" bool fn_02baad24(void*) { return false; }

extern "C" bool fn_02baad2c(void* p) { return true; }

extern "C" bool fn_02baad34(void* p) { return false; }

extern "C" bool fn_02baad3c(void* p) { return false; }

extern "C" bool fn_02baad44(void*) { return true; }

extern "C" void fn_02baad4c(void*) {}

extern "C" void* fn_02baad50(void*, void*) { return 0; }

extern "C" int fn_02baad58(const void*) { return 0; }

extern "C" bool fn_02baad60(void*, void*, void*) { return true; }

extern "C" void* fn_02baad68(const void*) { return 0; }

extern "C" bool fn_02baad70(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02baad84(void*) {}

extern "C" void* fn_02baad88(const void*, unsigned int) { return 0; }

extern "C" bool fn_02baad90(void*, const void*) { return true; }

extern "C" bool fn_02baad98(void* p) { return true; }

extern "C" bool fn_02baada0(void* p) { return true; }

extern "C" bool fn_02baadb0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fc20, data_10490584, data_101b59e0, Pointer,
                            data_1048fbf8, data_10490558, data_101b59d0, Pointer, data_1048fbdc,
                            data_10490534, data_101b59c0, Token, data_10485ed4, data_10486d3c,
                            data_101b59b0, Token, data_10485ed0, data_10486d38, data_101b59a0);

extern "C" bool fn_02baadb8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
