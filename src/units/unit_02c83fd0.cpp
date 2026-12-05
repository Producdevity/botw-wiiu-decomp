#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c83880(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 0x2c;
        fn_0378da14(handle);
        fn_0378da14(bytes + 0x20);
        fn_030eb73c(bytes + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02c838e4(const unsigned char*) { return false; }

extern "C" bool fn_02c838ec(void* p) { return true; }

extern "C" void fn_02c83984(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x18);
        fn_030eb73c(static_cast<unsigned char*>(object) + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02c839e0(void* p) { return true; }

extern "C" bool fn_02c841f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c84204(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c84210(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02c8421c(void* p) { return false; }

extern "C" bool fn_02c84224(void* p) { return false; }

extern "C" bool fn_02c8422c(void* p) { return true; }

extern "C" bool fn_02c84234(void* p) { return false; }

extern "C" bool fn_02c8423c(void* p) { return false; }

extern "C" bool fn_02c84244(void* p) { return true; }

extern "C" void* fn_02c84250(void*, void*) { return 0; }

extern "C" int fn_02c84258(const void*) { return 0; }

extern "C" bool fn_02c84260(void* p) { return true; }

extern "C" void* fn_02c84268(const void*) { return 0; }

extern "C" bool fn_02c84270(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c84284(void*) {}

extern "C" void* fn_02c84288(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c84290(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fed4, data_10490f78, data_101cd34c, Pointer,
                            data_1048999c, data_104899a0, data_101cd33c, Pointer, data_10487130,
                            data_10487158, data_101cd31c, Token, data_10485ed4, data_10486d3c,
                            data_101cd30c, Token, data_10485ed0, data_10486d38, data_101cd2fc);

extern "C" bool fn_02c84298(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
