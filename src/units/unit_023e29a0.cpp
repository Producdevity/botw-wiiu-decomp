#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02344874(void*, const void*);

extern "C" unsigned char data_100a5b80[];

extern "C" void* fn_023e265c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02344874(storage, a);
    *(const void**)((char*)storage + 12) = data_100a5b80;
    *(unsigned char*)((char*)storage + 36) = 0;
    *(unsigned*)((char*)storage + 40) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023e26cc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int fn_023e2728(void* object) {
    *(int*)((char*)object + 40) = 0;
    return 1;
}

extern "C" bool fn_023e2bc8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023e2bd4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023e2be0(void*) { return false; }

extern "C" bool fn_023e2be8(void*) { return false; }

extern "C" bool fn_023e2bf0(void* p) { return true; }

extern "C" bool fn_023e2bf8(void* p) { return false; }

extern "C" bool fn_023e2c00(void* p) { return false; }

extern "C" bool fn_023e2c08(void*) { return true; }

extern "C" void fn_023e2c10(void*) {}

extern "C" void* fn_023e2c14(void*, void*) { return 0; }

extern "C" int fn_023e2c1c(const void*) { return 0; }

extern "C" bool fn_023e2c24(void*, void*, void*) { return true; }

extern "C" void* fn_023e2c2c(const void*) { return 0; }

extern "C" bool fn_023e2c34(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023e2c48(void*) {}

extern "C" void* fn_023e2c4c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023e2c54(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_023e2cac, Token, data_1048a800, data_1048a804,
                            data_100a5af0, Token, data_104877bc, data_104877c0, data_100a5ae0,
                            Pointer, data_1048739c, data_104873a0, data_100a5ad0, Token,
                            data_10487388, data_10487384, data_100a5ac0, Token, data_10487130,
                            data_10487158, data_100a5ab0, Pointer, data_10485ed4, data_10486d3c,
                            data_100a5aa0, Token, data_10485ed0, data_10486d38, data_100a5a90);

extern "C" bool fn_023e2cac(const void*, const RuntimeTag* other) {
    return RuntimeType_023e2cac::isDerivedFrom(other);
}
