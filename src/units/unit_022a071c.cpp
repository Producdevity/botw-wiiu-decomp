#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0230b9f8(void* storage, const void* arg);

extern "C" void* fn_02b619b8(void* memory);

extern "C" unsigned char data_10070394[];

extern "C" void* fn_022a05c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    fn_0230b9f8(storage, arg);
    *(const void**)((char*)storage + 12) = data_10070394;
    fn_02b619b8((char*)storage + 80);
    return storage;
}

extern "C" void fn_02b61a14(void* object, unsigned flags);

extern "C" void fn_0230ba64(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_022a062c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02b61a14(static_cast<unsigned char*>(object) + 80, 2);
        fn_0230ba64(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_022a0770(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a077c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022a0788(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a0794(void* p) { return false; }

extern "C" bool fn_022a079c(void* p) { return false; }

extern "C" bool fn_022a07a4(void* p) { return true; }

extern "C" bool fn_022a07ac(void* p) { return false; }

extern "C" bool fn_022a07b4(void* p) { return false; }

extern "C" bool fn_022a07bc(void* p) { return true; }

extern "C" void* fn_022a07c8(void*, void*) { return 0; }

extern "C" int fn_022a07d0(const void*) { return 0; }

extern "C" bool fn_022a07d8(void* p) { return true; }

extern "C" void* fn_022a07e0(const void*) { return 0; }

extern "C" bool fn_022a07e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a07fc(void*) {}

extern "C" void* fn_022a0800(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a0808(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104895d8, data_104895dc, data_10070378, Pointer,
                            data_104872f4, data_104872f8, data_10070368, Pointer, data_10486f4c,
                            data_10486f50, data_10070358, Token, data_10485ed4, data_10486d3c,
                            data_10070348, Token, data_10485ed0, data_10486d38, data_10070338);

extern "C" bool fn_022a0810(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
