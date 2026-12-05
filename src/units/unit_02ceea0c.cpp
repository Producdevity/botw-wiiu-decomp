#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" void* fn_0312534c(void*);

extern "C" unsigned char data_101dc0b4[];

extern "C" void* fn_02cee244(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(132);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101dc0b4;
    fn_0312534c((char*)storage + 20);
    return storage;
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cee2b0(void* object, unsigned flags) {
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

extern "C" bool fn_02cef3b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cef3c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cef3d0(void* p) { return false; }

extern "C" bool fn_02cef3d8(void* p) { return false; }

extern "C" bool fn_02cef3e0(void* p) { return true; }

extern "C" bool fn_02cef3ec(void* p) { return false; }

extern "C" bool fn_02cef3f4(void* p) { return false; }

extern "C" bool fn_02cef3fc(void* p) { return true; }

extern "C" void* fn_02cef408(void*, void*) { return 0; }

extern "C" int fn_02cef410(const void*) { return 0; }

extern "C" bool fn_02cef418(void* p) { return true; }

extern "C" void* fn_02cef420(const void*) { return 0; }

extern "C" bool fn_02cef428(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cef43c(void*) {}

extern "C" void* fn_02cef440(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cef448(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049009c, data_10491140, data_101dbe44, Pointer,
                            data_1048999c, data_104899a0, data_101dbe34, Pointer, data_10487130,
                            data_10487158, data_101dbe24, Token, data_10485ed4, data_10486d3c,
                            data_101dbe14, Token, data_10485ed0, data_10486d38, data_101dbe04);

extern "C" bool fn_02cef450(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
