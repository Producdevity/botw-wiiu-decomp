#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cb8ff4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cb9048(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" void* fn_0312534c(void*);

extern "C" unsigned char data_101d5358[];

extern "C" void* fn_02cb9050(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(132);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d5358;
    fn_0312534c((char*)storage + 20);
    return storage;
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_02cb90bc(void* object, unsigned flags) {
    unsigned char* bytes = static_cast<unsigned char*>(object);
    if (object) {
        void* handle = bytes + 20;
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 48), 2);
        fn_0378da14(handle);
        fn_030eb73c(bytes + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02cb9f94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cb9fa0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cb9fac(void* p) { return false; }

extern "C" bool fn_02cb9fb4(void* p) { return false; }

extern "C" bool fn_02cb9fbc(void* p) { return true; }

extern "C" bool fn_02cb9fc8(void* p) { return false; }

extern "C" bool fn_02cb9fd0(void* p) { return false; }

extern "C" bool fn_02cb9fd8(void* p) { return true; }

extern "C" void* fn_02cb9fe4(void*, void*) { return 0; }

extern "C" int fn_02cb9fec(const void*) { return 0; }

extern "C" bool fn_02cb9ff4(void* p) { return true; }

extern "C" void* fn_02cb9ffc(const void*) { return 0; }

extern "C" bool fn_02cba004(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cba018(void*) {}

extern "C" void* fn_02cba01c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cba024(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffc8, data_10491068, data_101d52c8, Pointer,
                            data_1048999c, data_104899a0, data_101d52b8, Pointer, data_10487130,
                            data_10487158, data_101d5278, Token, data_10485ed4, data_10486d3c,
                            data_101d5268, Token, data_10485ed0, data_10486d38, data_101d5258);

extern "C" bool fn_02cba02c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
