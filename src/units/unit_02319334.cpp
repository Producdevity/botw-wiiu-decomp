#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10084248;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_03324e1c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023190bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_03324e1c(storage, a);
    *(const void**)((char*)storage + 12) = &data_10084248;
    void* member = (char*)storage + 120;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02319150(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_023191ac(void* p) { return true; }

extern "C" unsigned data_104b7ffc;

extern "C" float data_104b8000;

extern "C" float data_104b8004;

extern "C" unsigned data_104b8008;

extern "C" const float data_10084240;

extern "C" const float data_10084244;

extern "C" void fn_02319334() {
    data_104b7ffc = 0;
    data_104b8000 = data_10084240;
    data_104b8004 = data_10084244;
    data_104b8008 = 0x8004efu;
}

extern "C" bool fn_02319374(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02319380(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231938c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02319398(void* p) { return false; }

extern "C" bool fn_023193a0(void* p) { return false; }

extern "C" bool fn_023193a8(void* p) { return true; }

extern "C" bool fn_023193b0(void* p) { return false; }

extern "C" bool fn_023193b8(void* p) { return false; }

extern "C" bool fn_023193c0(void* p) { return true; }

extern "C" void* fn_023193cc(void*, void*) { return 0; }

extern "C" int fn_023193d4(const void*) { return 0; }

extern "C" bool fn_023193dc(void* p) { return true; }

extern "C" void* fn_023193e4(const void*) { return 0; }

extern "C" bool fn_023193ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02319400(void*) {}

extern "C" void* fn_02319404(const void*, unsigned int) { return 0; }

extern "C" bool fn_023195bc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489d58, data_10489d5c, data_10084224, Pointer,
                            data_10489d50, data_10489d54, data_10084214, Pointer, data_10485ed4,
                            data_10486d3c, data_10084204, Pointer, data_10485ed0, data_10486d38,
                            data_100841f4);

extern "C" bool fn_023195c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
