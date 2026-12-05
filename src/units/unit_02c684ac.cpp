#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x14);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02c68040(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02c6809c(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101c977c[];

extern "C" void* fn_02c680a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101c977c;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c68110(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02c68164(void*, void*) { return true; }

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_101c9760[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02c6846c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101c9760;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02c686d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c686e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c686ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02c686f8(void*) { return false; }

extern "C" bool fn_02c68700(void*) { return false; }

extern "C" bool fn_02c68708(void* p) { return true; }

extern "C" bool fn_02c68710(void* p) { return false; }

extern "C" bool fn_02c68718(void* p) { return false; }

extern "C" bool fn_02c68720(void*) { return true; }

extern "C" void fn_02c68728(void*) {}

extern "C" void* fn_02c6872c(void*, void*) { return 0; }

extern "C" int fn_02c68734(const void*) { return 0; }

extern "C" bool fn_02c6873c(void*, void*, void*) { return true; }

extern "C" void* fn_02c68744(const void*) { return 0; }

extern "C" bool fn_02c6874c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c68760(void*) {}

extern "C" void* fn_02c68764(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c6876c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe78, data_10490eec, data_101c9718, Pointer,
                            data_1048999c, data_104899a0, data_101c9708, Pointer, data_10487130,
                            data_10487158, data_101c96f8, Token, data_10485ed4, data_10486d3c,
                            data_101c96e8, Token, data_10485ed0, data_10486d38, data_101c96d8);

extern "C" bool fn_02c68774(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
