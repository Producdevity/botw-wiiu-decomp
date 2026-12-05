#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0x20, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_021d4278(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_021d42d8(void* p) { return true; }

extern "C" unsigned char data_10046d78[];

extern "C" unsigned char data_10046d84[];

extern "C" unsigned char data_10046d70[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_021d45b4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10046d84;
            key.string = (const char*)data_10046d78;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10046d70;
    }
    last_ref = key_ref;
    fn_030e9aa8(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_021d469c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d46a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d46b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d46c0(void* p) { return false; }

extern "C" bool fn_021d46c8(void* p) { return false; }

extern "C" bool fn_021d46d0(void* p) { return true; }

extern "C" bool fn_021d46d8(void* p) { return false; }

extern "C" bool fn_021d46e0(void* p) { return false; }

extern "C" bool fn_021d46e8(void* p) { return true; }

extern "C" void* fn_021d46f4(void*, void*) { return 0; }

extern "C" int fn_021d46fc(const void*) { return 0; }

extern "C" bool fn_021d4704(void* p) { return true; }

extern "C" void* fn_021d470c(const void*) { return 0; }

extern "C" bool fn_021d4714(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d4728(void*) {}

extern "C" void* fn_021d472c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d4734(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488654, data_10488658, data_10046d48, Token,
                            data_10485ed4, data_10486d3c, data_10046d38, Token, data_10485ed0,
                            data_10486d38, data_10046d28);

extern "C" bool fn_021d473c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
