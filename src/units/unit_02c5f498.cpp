#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c5e8bc(void* object, unsigned flags) {
    unsigned char* bytes = static_cast<unsigned char*>(object);
    if (object) {
        void* handle = bytes + 24;
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 52), 2);
        fn_0378da14(handle);
        fn_030eb73c(bytes + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02c5e930(void* p) { return true; }

extern "C" bool fn_02c5f6c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c5f6cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c5f6d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02c5f6e4(void* p) { return false; }

extern "C" bool fn_02c5f6ec(void* p) { return false; }

extern "C" bool fn_02c5f6f4(void* p) { return true; }

extern "C" bool fn_02c5f6fc(void* p) { return false; }

extern "C" bool fn_02c5f704(void* p) { return false; }

extern "C" bool fn_02c5f70c(void* p) { return true; }

extern "C" void* fn_02c5f718(void*, void*) { return 0; }

extern "C" int fn_02c5f720(const void*) { return 0; }

extern "C" bool fn_02c5f728(void* p) { return true; }

extern "C" void* fn_02c5f730(const void*) { return 0; }

extern "C" bool fn_02c5f738(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c5f74c(void*) {}

extern "C" void* fn_02c5f750(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c5f758(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fcf8, data_10490eb0, data_101c7f78, Pointer,
                            data_1048999c, data_104899a0, data_101c7f68, Pointer, data_10487130,
                            data_10487158, data_101c7f48, Token, data_10485ed4, data_10486d3c,
                            data_101c7f38, Token, data_10485ed0, data_10486d38, data_101c7f28);

extern "C" bool fn_02c5f770(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
