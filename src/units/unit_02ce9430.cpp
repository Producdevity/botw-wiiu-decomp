#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ce7c28(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02ce7c7c(void* p) { return *((unsigned char*)p + 16); }

extern "C" void fn_02ce7c84(void*) {}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_02ce7d24(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 20;
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 48), 2);
        fn_0378da14(handle);
        fn_030eb73c(bytes + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02ce9658(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ce9664(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ce9670(void* p) { return false; }

extern "C" bool fn_02ce9678(void* p) { return false; }

extern "C" bool fn_02ce9680(void* p) { return true; }

extern "C" bool fn_02ce9688(void* p) { return false; }

extern "C" bool fn_02ce9690(void* p) { return false; }

extern "C" bool fn_02ce9698(void* p) { return true; }

extern "C" void* fn_02ce96a4(void*, void*) { return 0; }

extern "C" int fn_02ce96ac(const void*) { return 0; }

extern "C" bool fn_02ce96b4(void* p) { return true; }

extern "C" void* fn_02ce96bc(const void*) { return 0; }

extern "C" bool fn_02ce96c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ce96d8(void*) {}

extern "C" void* fn_02ce96dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ce9894(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490084, data_10491128, data_101db0f0, Pointer,
                            data_1048999c, data_104899a0, data_101db0e0, Pointer, data_10487130,
                            data_10487158, data_101db0d0, Token, data_10485ed4, data_10486d3c,
                            data_101db0c0, Token, data_10485ed0, data_10486d38, data_101db0b0);

extern "C" bool fn_02ce989c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
