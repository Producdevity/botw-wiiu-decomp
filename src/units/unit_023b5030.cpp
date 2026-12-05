#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023b4e2c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int data_1009e5ec;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02aa9b78(void*, void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023b4e80(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02aa9b78(storage, (void*)a);
    *(const void**)((char*)storage + 12) = &data_1009e5ec;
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

extern "C" bool fn_023b4f14(void* p) { return true; }

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" unsigned char data_1009e5dc[];

extern "C" void fn_023b4ff0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009e5dc;
    }
    fn_030e9aa8(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104c090c;

extern "C" float data_104c0910;

extern "C" float data_104c0914;

extern "C" unsigned data_104c0918;

extern "C" const float data_1009e5e4;

extern "C" const float data_1009e5e8;

extern "C" void fn_023b5030() {
    data_104c090c = 0;
    data_104c0910 = data_1009e5e4;
    data_104c0914 = data_1009e5e8;
    data_104c0918 = 0x8004efu;
}

extern "C" bool fn_023b5070(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b507c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b5088(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023b5094(void* p) { return false; }

extern "C" bool fn_023b509c(void* p) { return false; }

extern "C" bool fn_023b50a4(void* p) { return true; }

extern "C" bool fn_023b50ac(void* p) { return false; }

extern "C" bool fn_023b50b4(void* p) { return false; }

extern "C" bool fn_023b50bc(void* p) { return true; }

extern "C" void* fn_023b50c8(void*, void*) { return 0; }

extern "C" int fn_023b50d0(const void*) { return 0; }

extern "C" bool fn_023b50d8(void* p) { return true; }

extern "C" void* fn_023b50e0(const void*) { return 0; }

extern "C" bool fn_023b50e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b50fc(void*) {}

extern "C" void* fn_023b5100(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b5108(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a614, data_1048a618, data_1009e5c4, Pointer,
                            data_10487130, data_10487158, data_1009e5b4, Pointer, data_10485ed4,
                            data_10486d3c, data_1009e5a4, Pointer, data_10485ed0, data_10486d38,
                            data_1009e594);

extern "C" bool fn_023b5110(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
