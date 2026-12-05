#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_039883bc((DualInterfaceObject*)((char*)object + 0x3C), 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0245c39c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100bad0c[];

extern "C" void* fn_0245c3fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100bad0c;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0245c46c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0245c4c0(void*, void*) { return true; }

extern "C" void fn_0245c6f4(void*) {}

extern "C" unsigned char data_100bacfc[];

extern "C" unsigned char data_100bacf4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_0245c6f8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bacfc;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bacf4;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104c88a4;

extern "C" float data_104c88a8;

extern "C" float data_104c88ac;

extern "C" unsigned data_104c88b0;

extern "C" const float data_100bad04;

extern "C" const float data_100bad08;

extern "C" void fn_0245c76c() {
    data_104c88a4 = 0;
    data_104c88a8 = data_100bad04;
    data_104c88ac = data_100bad08;
    data_104c88b0 = 0x8004efu;
}

extern "C" bool fn_0245c7ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0245c7b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0245c7c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0245c7d0(void*) { return false; }

extern "C" bool fn_0245c7d8(void*) { return false; }

extern "C" bool fn_0245c7e0(void* p) { return true; }

extern "C" bool fn_0245c7e8(void* p) { return false; }

extern "C" bool fn_0245c7f0(void* p) { return false; }

extern "C" bool fn_0245c7f8(void*) { return true; }

extern "C" void fn_0245c800(void*) {}

extern "C" void* fn_0245c804(void*, void*) { return 0; }

extern "C" int fn_0245c80c(const void*) { return 0; }

extern "C" bool fn_0245c814(void*, void*, void*) { return true; }

extern "C" void* fn_0245c81c(const void*) { return 0; }

extern "C" bool fn_0245c824(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0245c838(void*) {}

extern "C" void* fn_0245c83c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0245c844(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048af44, data_1048af40, data_100bacbc, Token,
                            data_10485ed4, data_10486d3c, data_100bacac, Token, data_10485ed0,
                            data_10486d38, data_100bac9c);

extern "C" bool fn_0245c84c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
