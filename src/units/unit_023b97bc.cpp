#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1009f74c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023b918c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023b9624(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023b918c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1009f74c;
    void* member = (char*)storage + 40;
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

extern "C" void fn_023b91f0(void* object, unsigned flags);

extern "C" void fn_023b96b8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_023b91f0, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_023b9244(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1009f738;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x28];
    unsigned char member_28[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_023b970c(void* object) {
    TypeRecord record;

    fn_023b9244(object);
    record.base = &data_10263910;
    record.type = &data_1009f738;
    fn_030e9aa8(object, static_cast<SubobjectOwner*>(object)->member_28, &record.type);
}

extern "C" unsigned data_104c0b58;

extern "C" float data_104c0b5c;

extern "C" float data_104c0b60;

extern "C" unsigned data_104c0b64;

extern "C" const float data_1009f744;

extern "C" const float data_1009f748;

extern "C" void fn_023b97bc() {
    data_104c0b58 = 0;
    data_104c0b5c = data_1009f744;
    data_104c0b60 = data_1009f748;
    data_104c0b64 = 0x8004efu;
}

extern "C" bool fn_023b97fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b9808(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b9814(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023b9820(void* p) { return false; }

extern "C" bool fn_023b9828(void* p) { return false; }

extern "C" bool fn_023b9830(void* p) { return true; }

extern "C" bool fn_023b9838(void* p) { return false; }

extern "C" bool fn_023b9840(void* p) { return false; }

extern "C" bool fn_023b9848(void* p) { return true; }

extern "C" void* fn_023b9854(void*, void*) { return 0; }

extern "C" int fn_023b985c(const void*) { return 0; }

extern "C" bool fn_023b9864(void* p) { return true; }

extern "C" void* fn_023b986c(const void*) { return 0; }

extern "C" bool fn_023b9874(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b9888(void*) {}

extern "C" void* fn_023b988c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b9894(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_023b989c, Token, data_1048a69c, data_1048a6a0,
                            data_1009f728, Token, data_1048a68c, data_1048a690, data_1009f718,
                            Pointer, data_104891ec, data_104891f0, data_1009f708, Token,
                            data_10487388, data_10487384, data_1009f6f8, Token, data_10487130,
                            data_10487158, data_1009f6e8, Pointer, data_10485ed4, data_10486d3c,
                            data_1009f6d8, Token, data_10485ed0, data_10486d38, data_1009f6c8);

extern "C" bool fn_023b989c(const void*, const RuntimeTag* other) {
    return RuntimeType_023b989c::isDerivedFrom(other);
}
