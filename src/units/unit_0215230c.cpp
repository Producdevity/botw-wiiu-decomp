#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1002f32c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02151ea8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1002f32c;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02151f3c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02151f90(void* p) { return true; }

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" unsigned char data_1002f31c[];

extern "C" void fn_021522cc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002f31c;
    }
    fn_030e9aa8(self, (char*)self + 16, &key);
}

extern "C" bool fn_02152360(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0215236c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02152378(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02152384(void* p) { return false; }

extern "C" bool fn_0215238c(void* p) { return false; }

extern "C" bool fn_02152394(void* p) { return true; }

extern "C" bool fn_0215239c(void* p) { return false; }

extern "C" bool fn_021523a4(void* p) { return false; }

extern "C" bool fn_021523ac(void* p) { return true; }

extern "C" void* fn_021523b8(void*, void*) { return 0; }

extern "C" int fn_021523c0(const void*) { return 0; }

extern "C" bool fn_021523c8(void* p) { return true; }

extern "C" void* fn_021523d0(const void*) { return 0; }

extern "C" bool fn_021523d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021523ec(void*) {}

extern "C" void* fn_021523f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021523f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487dd8, data_10487ddc, data_1002f300, Token,
                            data_10485ed4, data_10486d3c, data_1002f2f0, Token, data_10485ed0,
                            data_10486d38, data_1002f2e0);

extern "C" bool fn_02152400(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
