#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023455c0(void*, const void*);

extern "C" unsigned char data_1001a168[];

extern "C" void* fn_020d40b8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_023455c0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1001a168;
    return storage;
}

extern "C" bool fn_020d413c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020d4148(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020d4154(void*) { return false; }

extern "C" bool fn_020d415c(void*) { return false; }

extern "C" bool fn_020d4164(void* p) { return true; }

extern "C" bool fn_020d416c(void*, void*) { return true; }

extern "C" bool fn_020d4174(void* p) { return false; }

extern "C" bool fn_020d417c(void* p) { return false; }

extern "C" bool fn_020d4184(void*) { return true; }

extern "C" void fn_020d418c(void*) {}

extern "C" void* fn_020d4190(void*, void*) { return 0; }

extern "C" int fn_020d4198(const void*) { return 0; }

extern "C" bool fn_020d41a0(void*, void*, void*) { return true; }

extern "C" void* fn_020d41a8(const void*) { return 0; }

extern "C" bool fn_020d41b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020d41c4(void*) {}

extern "C" void* fn_020d41c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020d41d0(void*, const void*) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020d43a8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1001a48c[];

extern "C" void* fn_020d43fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1001a48c;
    return storage;
}

extern "C" void fn_020d4460(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020d44b4(void*, void*) { return true; }

typedef unsigned char u8;

extern "C" void fn_030ea2cc(void*);

extern "C" void fn_030ea2e0(void*);

extern "C" int data_1046d3ac;

namespace {
struct ByteFlagsOwner {
    char unknown_0[0xB];
    u8 flags;
};
} // namespace

extern "C" void fn_020d44bc(void* object) {
    if (data_1046d3ac == 0) {
        fn_030ea2e0(object);
        static_cast<ByteFlagsOwner*>(object)->flags |= 4;
        return;
    }
    fn_030ea2cc(object);
    static_cast<ByteFlagsOwner*>(object)->flags |= 4;
}

extern "C" void fn_020d456c(void*) {}

extern "C" bool fn_020d4c8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020d4c98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020d4ca4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020d4cb0(void*) { return false; }

extern "C" bool fn_020d4cb8(void*) { return false; }

extern "C" bool fn_020d4cc0(void* p) { return true; }

extern "C" bool fn_020d4cc8(void* p) { return false; }

extern "C" bool fn_020d4cd0(void* p) { return false; }

extern "C" bool fn_020d4cd8(void*) { return true; }

extern "C" void fn_020d4ce0(void*) {}

extern "C" void* fn_020d4ce4(void*, void*) { return 0; }

extern "C" int fn_020d4cec(const void*) { return 0; }

extern "C" bool fn_020d4cf4(void*, void*, void*) { return true; }

extern "C" void* fn_020d4cfc(const void*) { return 0; }

extern "C" bool fn_020d4d04(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020d4d18(void*) {}

extern "C" void* fn_020d4d1c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020d4d24(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104875b0, data_104875b4, data_1001a288, Token,
                            data_10485ed4, data_10486d3c, data_1001a278, Token, data_10485ed0,
                            data_10486d38, data_1001a268);

extern "C" bool fn_020d4d2c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
