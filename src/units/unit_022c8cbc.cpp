#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1007612c[];

extern "C" void* fn_022c8ba4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007612c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022c8c08(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022c8c5c(void*, void*) { return true; }

extern "C" void fn_030ea2cc(void* object);

extern "C" int fn_0339a0d0(void* owner);

namespace {
struct OwnerFlagsRecord {
    void* owner;
    char unknown_4[7];
    unsigned char flags;
};
} // namespace

extern "C" void fn_022c8c68(void* object) {
    OwnerFlagsRecord* self = static_cast<OwnerFlagsRecord*>(object);
    if (fn_0339a0d0(self->owner) != 0) {
        self->flags |= 4;
        fn_030ea2cc(object);
    }
}

extern "C" void fn_022c8cb4(void*) {}

extern "C" bool fn_022c8ee4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c8ef0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c8efc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022c8f08(void*) { return false; }

extern "C" bool fn_022c8f10(void*) { return false; }

extern "C" bool fn_022c8f18(void* p) { return true; }

extern "C" bool fn_022c8f20(void* p) { return false; }

extern "C" bool fn_022c8f28(void* p) { return false; }

extern "C" bool fn_022c8f30(void*) { return true; }

extern "C" void fn_022c8f38(void*) {}

extern "C" void* fn_022c8f3c(void*, void*) { return 0; }

extern "C" int fn_022c8f44(const void*) { return 0; }

extern "C" bool fn_022c8f4c(void*, void*, void*) { return true; }

extern "C" void* fn_022c8f54(const void*) { return 0; }

extern "C" bool fn_022c8f5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c8f70(void*) {}

extern "C" void* fn_022c8f74(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c8f7c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489870, data_10489874, data_10076108, Token,
                            data_10485ed4, data_10486d3c, data_100760f8, Token, data_10485ed0,
                            data_10486d38, data_100760e8);

extern "C" bool fn_022c8f84(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
