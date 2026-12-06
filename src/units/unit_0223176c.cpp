#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_02b619b8(void* memory);

extern "C" unsigned char data_1005cfec[];

extern "C" void* fn_02231678(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1005cfec;
    fn_02b619b8((char*)storage + 16);
    return storage;
}

extern "C" void fn_02b61a14(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
struct TwoBlockOwner {
    char unknown_0[0x4];
    char block_4[0xC];
    char block_10[1];
};
} // namespace

extern "C" void fn_022316e4(void* object, unsigned int flags) {
    if (object != 0) {
        fn_02b61a14(static_cast<TwoBlockOwner*>(object)->block_10, 2U);
        fn_030eb73c(static_cast<TwoBlockOwner*>(object)->block_4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_02231744(void* p) { return true; }

extern "C" void fn_02b61a68(void*, int);

extern "C" void fn_0223174c(void* object) { fn_02b61a68((char*)object + 16, *(int*)object); }

extern "C" void fn_02231758() {}

extern "C" void fn_02b61b3c(void*, int);

extern "C" void fn_0223175c(void* object) { fn_02b61b3c((char*)object + 16, *(int*)object); }

extern "C" void fn_02231768() {}

extern "C" unsigned data_104ae4d8;

extern "C" float data_104ae4dc;

extern "C" float data_104ae4e0;

extern "C" unsigned data_104ae4e4;

extern "C" const float data_1005cfe4;

extern "C" const float data_1005cfe8;

extern "C" void fn_0223176c() {
    data_104ae4d8 = 0;
    data_104ae4dc = data_1005cfe4;
    data_104ae4e0 = data_1005cfe8;
    data_104ae4e4 = 0x8004efu;
}

extern "C" bool fn_022317ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022317b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022317c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022317d0(void* p) { return false; }

extern "C" bool fn_022317d8(void* p) { return false; }

extern "C" bool fn_022317e0(void* p) { return true; }

extern "C" bool fn_022317e8(void* p) { return false; }

extern "C" bool fn_022317f0(void* p) { return false; }

extern "C" bool fn_022317f8(void* p) { return true; }

extern "C" void* fn_02231804(void*, void*) { return 0; }

extern "C" int fn_0223180c(const void*) { return 0; }

extern "C" bool fn_02231814(void* p) { return true; }

extern "C" void* fn_0223181c(const void*) { return 0; }

extern "C" bool fn_02231824(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02231838(void*) {}

extern "C" void* fn_0223183c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02231844(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487920, data_1048791c, data_1005cfd4, Token,
                            data_10485ed4, data_10486d3c, data_1005cfc4, Token, data_10485ed0,
                            data_10486d38, data_1005cfb4);

extern "C" bool fn_0223184c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
