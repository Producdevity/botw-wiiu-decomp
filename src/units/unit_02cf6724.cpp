#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378c734((ProcLink*)((char*)object + 0x20));
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02cf6240(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02cf629c(const unsigned char*) { return false; }

extern "C" void fn_02cf667c(void* object) {
    char* value = *(char**)object;
    *(int*)(value + 2112) = (*(int*)(value + 2112)) & 0xfff7ffff;
}

extern "C" unsigned char data_101dceb4[];

extern "C" unsigned char data_101dce9c[];

extern "C" unsigned char data_101dcea8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_02cf6690(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_101dce9c;
            key.string = (const char*)data_101dceb4;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101dcea8;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 28, last_ref);
}

extern "C" bool fn_02cf694c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cf6958(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cf6964(void* p) { return false; }

extern "C" bool fn_02cf696c(void* p) { return false; }

extern "C" bool fn_02cf6974(void* p) { return true; }

extern "C" bool fn_02cf697c(void* p) { return true; }

extern "C" bool fn_02cf6984(void* p) { return false; }

extern "C" bool fn_02cf698c(void* p) { return false; }

extern "C" bool fn_02cf6994(void* p) { return true; }

extern "C" void* fn_02cf69a0(void*, void*) { return 0; }

extern "C" int fn_02cf69a8(const void*) { return 0; }

extern "C" bool fn_02cf69b0(void* p) { return true; }

extern "C" void* fn_02cf69b8(const void*) { return 0; }

extern "C" bool fn_02cf69c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cf69d4(void*) {}

extern "C" void* fn_02cf69d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cf69e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900b8, data_1049115c, data_101dce6c, Pointer,
                            data_1048999c, data_104899a0, data_101dce5c, Pointer, data_10487130,
                            data_10487158, data_101dce4c, Token, data_10485ed4, data_10486d3c,
                            data_101dce3c, Token, data_10485ed0, data_10486d38, data_101dce2c);

extern "C" bool fn_02cf69e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
