#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1001b7cc[];

extern "C" void fn_0327fc84(void* object, unsigned flags);

extern "C" void fn_020dc814(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_1001b7cc;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 24) =
            dispatch_table;
        fn_0327fc84(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_1001b69c[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void fn_0327ff84(void*, void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_020dc894(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0327ff84(storage, (void*)a);
    *(const void**)((char*)storage + 12) = data_1001b69c;
    *(const void**)((char*)storage + 24) = data_1001b7cc;
    *(unsigned*)((char*)storage + 52) = 0;
    void* member = (char*)storage + 56;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_020dc93c(void* object);

extern "C" void fn_03280028(void* object, void* other);

extern "C" void fn_020dc9b8(void* object, void* other) {
    fn_020dc93c(object);
    fn_03280028(object, other);
}

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" unsigned char data_1001b688[];

extern "C" void fn_020dc9fc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001b688;
    }
    fn_030e9fac(self, (char*)self + 56, &key);
}

extern "C" unsigned data_1049e54c;

extern "C" float data_1049e550;

extern "C" float data_1049e554;

extern "C" unsigned data_1049e558;

extern "C" const float data_1001b694;

extern "C" const float data_1001b698;

extern "C" void fn_020dca4c() {
    data_1049e54c = 0;
    data_1049e550 = data_1001b694;
    data_1049e554 = data_1001b698;
    data_1049e558 = 0x8004efu;
}

extern "C" void* fn_020dca8c(void* p) { return (char*)p + 44; }

extern "C" bool fn_020dca94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020dcaa0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020dcaac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020dcab8(void* p) { return false; }

extern "C" bool fn_020dcac0(void* p) { return false; }

extern "C" bool fn_020dcac8(void* p) { return true; }

extern "C" bool fn_020dcad4(void* p) { return false; }

extern "C" bool fn_020dcadc(void* p) { return true; }

extern "C" void* fn_020dcae8(void*, void*) { return 0; }

extern "C" int fn_020dcaf0(const void*) { return 0; }

extern "C" bool fn_020dcaf8(void* p) { return true; }

extern "C" void* fn_020dcb00(const void*) { return 0; }

extern "C" bool fn_020dcb08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020dcb1c(void*) {}

extern "C" void* fn_020dcb20(const void*, unsigned int) { return 0; }

extern "C" bool fn_020dcb28(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048761c, data_10487620, data_1001b674, Pointer,
                            data_10487614, data_10487618, data_1001b664, Pointer, data_10486d78,
                            data_10486e2c, data_1001b654, Token, data_10485ed4, data_10486d3c,
                            data_1001b644, Token, data_10485ed0, data_10486d38, data_1001b634);

extern "C" bool fn_020dcb30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
