#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10010bcc[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02088c20(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02089b20(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(260);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02088c20(storage, a);
    *(const void**)((char*)storage + 12) = data_10010bcc;
    void* member = (char*)storage + 248;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned char*)((char*)storage + 256) = 0;
    return storage;
}

extern "C" void fn_02088d2c(void* object, unsigned flags);

extern "C" void fn_02089bbc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02088d2c, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_02088e78(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10010bbc;

extern "C" void fn_02089ca8(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_02088e78(object);
    pair.shared = &data_10263910;
    pair.data = &data_10010bbc;
    fn_030e9aa8(object, (char*)object + 0xF8, &pair.data);
}

extern "C" bool fn_02089db8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02089dc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02089dd0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02089ddc(void* p) { return false; }

extern "C" bool fn_02089de4(void* p) { return false; }

extern "C" bool fn_02089dec(void* p) { return true; }

extern "C" bool fn_02089df4(void* p) { return false; }

extern "C" bool fn_02089dfc(void* p) { return false; }

extern "C" bool fn_02089e04(void* p) { return true; }

extern "C" void* fn_02089e10(void*, void*) { return 0; }

extern "C" int fn_02089e18(const void*) { return 0; }

extern "C" bool fn_02089e20(void* p) { return true; }

extern "C" void* fn_02089e28(const void*) { return 0; }

extern "C" bool fn_02089e30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02089e44(void*) {}

extern "C" void* fn_02089e48(const void*, unsigned int) { return 0; }

extern "C" bool fn_02089e50(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104870e8, data_104870ec, data_10010ba4, Pointer,
                            data_104870e4, data_104870e0, data_10010b94, Pointer, data_10485ed4,
                            data_10486d3c, data_10010b84, Pointer, data_10485ed0, data_10486d38,
                            data_10010b74);

extern "C" bool fn_02089e58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
