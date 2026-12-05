#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" void fn_037d6a30(void*, int);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_037d6a30((char*)object + 0x18, 2);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02cdbe4c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02cdbeac(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d961c[];

extern "C" void* fn_02cdbeb4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d961c;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_101d9604[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02cdc580(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d9604;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02cdc7e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cdc7f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cdc800(void*) { return false; }

extern "C" bool fn_02cdc808(void*) { return false; }

extern "C" bool fn_02cdc810(void* p) { return true; }

extern "C" bool fn_02cdc818(void*, void*) { return true; }

extern "C" bool fn_02cdc820(void* p) { return false; }

extern "C" bool fn_02cdc828(void* p) { return false; }

extern "C" bool fn_02cdc830(void*) { return true; }

extern "C" void fn_02cdc838(void*) {}

extern "C" void* fn_02cdc83c(void*, void*) { return 0; }

extern "C" int fn_02cdc844(const void*) { return 0; }

extern "C" bool fn_02cdc84c(void*, void*, void*) { return true; }

extern "C" void* fn_02cdc854(const void*) { return 0; }

extern "C" bool fn_02cdc85c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cdc870(void*) {}

extern "C" void* fn_02cdc874(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cdc87c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490044, data_104910e0, data_101d95cc, Pointer,
                            data_1048999c, data_104899a0, data_101d95bc, Pointer, data_10487130,
                            data_10487158, data_101d957c, Token, data_10485ed4, data_10486d3c,
                            data_101d956c, Token, data_10485ed0, data_10486d38, data_101d955c);

extern "C" bool fn_02cdc884(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
