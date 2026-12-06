#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10071c30[];

extern "C" void* fn_022a7ea0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10071c30;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022a7f10(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022a7f64(void* p) { return true; }

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" unsigned char data_10071c08[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022a82e0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10071c08;
    }
    fn_030ea23c(self, (char*)self + 16, &key);
}

namespace {
struct Child {
    unsigned char unknown_0[24];
    int flags;
};

struct Owner {
    void* first;
    unsigned char unknown_4[16];
    Child* child;
};

inline unsigned char is_clear(const Child* child) { return (child->flags & 1) ^ 1; }
} // namespace

extern "C" void fn_02a0cc4c(void*, void*);

extern "C" int fn_022a8320(void* object) {
    Owner* owner = (Owner*)object;
    if (owner->child != 0 && is_clear(owner->child)) {
        fn_02a0cc4c(owner->child, ((Owner*)object)->first);
    }
    return 1;
}

extern "C" bool fn_022a8584(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a8590(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022a859c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a85a8(void*) { return false; }

extern "C" bool fn_022a85b0(void* p) { return true; }

extern "C" bool fn_022a85b8(void* p) { return false; }

extern "C" bool fn_022a85c0(void* p) { return false; }

extern "C" void fn_022a85c8(void*) {}

extern "C" void* fn_022a85cc(void*, void*) { return 0; }

extern "C" int fn_022a85d4(const void*) { return 0; }

extern "C" bool fn_022a85dc(void*, void*, void*) { return true; }

extern "C" void* fn_022a85e4(const void*) { return 0; }

extern "C" bool fn_022a85ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a8600(void*) {}

extern "C" void* fn_022a8604(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a860c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487fac, data_10487fb0, data_10071bcc, Token,
                            data_10485ed4, data_10486d3c, data_10071bbc, Token, data_10485ed0,
                            data_10486d38, data_10071bac);

extern "C" bool fn_022a8614(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
