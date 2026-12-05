#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02b9f9b4(void* p) { return true; }

extern "C" int data_101b39b4;

extern "C" void* fn_02aa9b78(void*, void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02b9f9bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_02aa9b78(storage, (void*)arg);
    *(const void**)((char*)storage + 12) = &data_101b39b4;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(28);
        if (!member)
            return storage;
    }
    {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
        *(unsigned*)((char*)member + 20) = 0;
        *(unsigned*)((char*)member + 24) = 0;
    }
    return storage;
}

extern "C" unsigned data_1050e210;

extern "C" float data_1050e214;

extern "C" float data_1050e218;

extern "C" unsigned data_1050e21c;

extern "C" const float data_101b39ac;

extern "C" const float data_101b39b0;

extern "C" void fn_02b9fe3c() {
    data_1050e210 = 0;
    data_1050e214 = data_101b39ac;
    data_1050e218 = data_101b39b0;
    data_1050e21c = 0x8004efu;
}

extern "C" bool fn_02b9fe7c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02b9fe88(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02b9fe94(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02b9fea0(void* p) { return false; }

extern "C" bool fn_02b9fea8(void* p) { return false; }

extern "C" bool fn_02b9feb0(void* p) { return true; }

extern "C" bool fn_02b9feb8(void* p) { return true; }

extern "C" bool fn_02b9fec4(void* p) { return false; }

extern "C" bool fn_02b9fecc(void* p) { return false; }

extern "C" bool fn_02b9fed4(void* p) { return true; }

extern "C" void* fn_02b9fee0(void*, void*) { return 0; }

extern "C" int fn_02b9fee8(const void*) { return 0; }

extern "C" bool fn_02b9fef0(void* p) { return true; }

extern "C" void* fn_02b9fef8(const void*) { return 0; }

extern "C" bool fn_02b9ff00(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02b9ff14(void*) {}

extern "C" void* fn_02b9ff18(const void*, unsigned int) { return 0; }

extern "C" bool fn_02b9ff24(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fbf4, data_10490554, data_101b3890, Pointer,
                            data_10487130, data_10487158, data_101b3880, Pointer, data_10485ed4,
                            data_10486d3c, data_101b3870, Pointer, data_10485ed0, data_10486d38,
                            data_101b3860);

extern "C" bool fn_02b9ff2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
