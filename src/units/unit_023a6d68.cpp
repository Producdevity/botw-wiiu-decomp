#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009b8b0[];

extern "C" void* fn_023a6c48(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009b8b0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a6cac(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a6d00(void*, void*) { return true; }

typedef unsigned int u32;

namespace {
struct Manager {
    char padding_0[0x45C];
    u32 count;
    char padding_460[4];
    void* entries;
};

struct Entry {
    char padding_0[0x10];
    void* object;
};
} // namespace

extern "C" void fn_030ea2cc(void*);

extern "C" void fn_0365df48(void*);

extern "C" void* data_1047be88;

extern "C" void fn_023a6d08(void* self) {
    void* object = 0;
    Manager* manager = (Manager*)data_1047be88;
    if (manager->count > 4U) {
        object = ((Entry*)manager->entries)->object;
    }
    fn_0365df48(object);
    fn_030ea2cc(self);
}

extern "C" void fn_023a6d60(void*) {}

extern "C" unsigned data_104bf8c8;

extern "C" float data_104bf8cc;

extern "C" float data_104bf8d0;

extern "C" unsigned data_104bf8d4;

extern "C" const float data_1009b8a8;

extern "C" const float data_1009b8ac;

extern "C" void fn_023a6d68() {
    data_104bf8c8 = 0;
    data_104bf8cc = data_1009b8a8;
    data_104bf8d0 = data_1009b8ac;
    data_104bf8d4 = 0x8004efu;
}

extern "C" bool fn_023a6da8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a6db4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a6dc0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a6dcc(void*) { return false; }

extern "C" bool fn_023a6dd4(void*) { return false; }

extern "C" bool fn_023a6ddc(void* p) { return true; }

extern "C" bool fn_023a6de4(void* p) { return false; }

extern "C" bool fn_023a6dec(void* p) { return false; }

extern "C" bool fn_023a6df4(void*) { return true; }

extern "C" void fn_023a6dfc(void*) {}

extern "C" void* fn_023a6e00(void*, void*) { return 0; }

extern "C" int fn_023a6e08(const void*) { return 0; }

extern "C" bool fn_023a6e10(void*, void*, void*) { return true; }

extern "C" void* fn_023a6e18(const void*) { return 0; }

extern "C" bool fn_023a6e20(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a6e34(void*) {}

extern "C" void* fn_023a6e38(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a6e40(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a50c, data_1048a510, data_1009b898, Token,
                            data_10485ed4, data_10486d3c, data_1009b888, Token, data_10485ed0,
                            data_10486d38, data_1009b878);

extern "C" bool fn_023a6e48(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
