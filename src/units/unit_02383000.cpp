#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void fn_0237adb0(void*, const void*);

extern "C" unsigned char data_10094450[];

extern "C" const float data_10094358;

extern "C" void* fn_02380ccc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(136);
        if (!storage)
            return storage;
    }
    fn_0237adb0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10094450;
    {
        char* m1 = (char*)storage + 76;
        if (!m1)
            m1 = (char*)fn_0308e578(24);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
            *(unsigned*)(m1 + 16) = 0;
            *(unsigned*)(m1 + 20) = 0;
        }
    }
    *(unsigned*)((char*)storage + 100) = 0;
    *(unsigned*)((char*)storage + 104) = 0;
    *(unsigned char*)((char*)storage + 108) = 0;
    {
        char* m2 = (char*)storage + 112;
        if (!m2)
            m2 = (char*)fn_0308e578(16);
        if (m2) {
            *(unsigned*)(m2) = 0;
            *(unsigned*)(m2 + 4) = 0;
            *(unsigned*)(m2 + 8) = 0;
            *(unsigned*)(m2 + 12) = 0;
        }
    }
    *(float*)((char*)storage + 128) = data_10094358;
    *(float*)((char*)storage + 132) = data_10094358;
    return storage;
}

extern "C" void fn_0237aebc(void* object, unsigned flags);

extern "C" void fn_02380da8(void* object, unsigned flags) {
    teardown::destroy<fn_0237aebc, 0, 0>(object, flags);
}

extern "C" void fn_02380e1c(void* context);

extern "C" void fn_0237b084(void* context);

extern "C" void fn_02381fb0(void* context) {
    __schedule_barrier();
    fn_02380e1c(context);
    fn_0237b084(context);
}

extern "C" bool fn_02383264(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02383270(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0238327c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02383288(void* p) { return false; }

extern "C" bool fn_02383290(void* p) { return false; }

extern "C" bool fn_02383298(void* p) { return true; }

extern "C" bool fn_023832a0(void* p) { return false; }

extern "C" bool fn_023832a8(void* p) { return false; }

extern "C" bool fn_023832b0(void* p) { return true; }

extern "C" void* fn_023832bc(void*, void*) { return 0; }

extern "C" int fn_023832c4(const void*) { return 0; }

extern "C" bool fn_023832cc(void* p) { return true; }

extern "C" void* fn_023832d4(const void*) { return 0; }

extern "C" bool fn_023832dc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023832f0(void*) {}

extern "C" void* fn_023832f4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023832fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a2ac, data_1048a2a8, data_10094348, Pointer,
                            data_1048a274, data_1048a270, data_10094338, Pointer, data_10485ed4,
                            data_10486d3c, data_10094328, Pointer, data_10485ed0, data_10486d38,
                            data_10094318);

extern "C" bool fn_02383304(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
