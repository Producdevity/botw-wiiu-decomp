#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10091458;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void fn_0215d03c(void*, void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_033a5e34(void*);

extern "C" void* fn_0236d7c8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(132);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0215d03c(storage, (void*)a);
    *(const void**)((char*)storage + 12) = &data_10091458;
    void* member = (char*)storage + 52;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    fn_033a5e34((char*)storage + 60);
    return storage;
}

extern "C" void fn_0215d118(void* object, unsigned flags);

extern "C" void fn_0236d864(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0215d118, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104bc718;

extern "C" float data_104bc71c;

extern "C" float data_104bc720;

extern "C" unsigned data_104bc724;

extern "C" const float data_10091450;

extern "C" const float data_10091454;

extern "C" void fn_0236dce4() {
    data_104bc718 = 0;
    data_104bc71c = data_10091450;
    data_104bc720 = data_10091454;
    data_104bc724 = 0x8004efu;
}

extern "C" bool fn_0236dd24(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0236dd30(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0236dd3c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0236dd48(void* p) { return false; }

extern "C" bool fn_0236dd50(void* p) { return false; }

extern "C" bool fn_0236dd58(void* p) { return true; }

extern "C" bool fn_0236dd60(void* p) { return false; }

extern "C" bool fn_0236dd68(void* p) { return false; }

extern "C" bool fn_0236dd70(void* p) { return true; }

extern "C" void* fn_0236dd7c(void*, void*) { return 0; }

extern "C" int fn_0236dd84(const void*) { return 0; }

extern "C" bool fn_0236dd8c(void* p) { return true; }

extern "C" void* fn_0236dd94(const void*) { return 0; }

extern "C" bool fn_0236dd9c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0236ddb0(void*) {}

extern "C" void* fn_0236ddb4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0236df6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a1bc, data_1048a1b8, data_10091424, Pointer,
                            data_10487ea4, data_10487ea0, data_10091414, Pointer, data_10485ed4,
                            data_10486d3c, data_10091404, Pointer, data_10485ed0, data_10486d38,
                            data_100913f4);

extern "C" bool fn_0236df74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
