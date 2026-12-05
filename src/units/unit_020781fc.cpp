#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_032676b0(void*, const void*);

extern "C" unsigned char data_1000d564[];

extern "C" void* fn_02077f04(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_032676b0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1000d564;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02077f68(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02077fc4(void*, void*) { return true; }

extern "C" bool fn_02078424(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02078430(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207843c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02078448(void*) { return false; }

extern "C" bool fn_02078450(void*) { return false; }

extern "C" bool fn_02078458(void*) { return true; }

extern "C" bool fn_02078460(void*) { return false; }

extern "C" bool fn_02078468(void*) { return true; }

extern "C" void fn_02078470(void*) {}

extern "C" void* fn_02078474(void*, void*) { return 0; }

extern "C" int fn_0207847c(const void*) { return 0; }

extern "C" bool fn_02078484(void*, void*, void*) { return true; }

extern "C" void* fn_0207848c(const void*) { return 0; }

extern "C" bool fn_02078494(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020784a8(void*) {}

extern "C" void* fn_020784ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_020784b4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486f04, data_10486f08, data_1000d520, Pointer,
                            data_10486efc, data_10486f00, data_1000d510, Pointer, data_10485ed4,
                            data_10486d3c, data_1000d4f0, Pointer, data_10485ed0, data_10486d38,
                            data_1000d4e0);

extern "C" bool fn_020784bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
