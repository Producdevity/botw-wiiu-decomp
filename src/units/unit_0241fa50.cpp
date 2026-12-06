#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_0241f7b4(void* p) { return *(float*)(*(char**)((char*)p + 24) + 0); }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0241f7c0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int data_100b015c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" float data_100b013c;

extern "C" void* fn_0241e4fc(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0241f814(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(104);
        if (!storage)
            return storage;
    }
    fn_0241e4fc(storage, arg);
    *(const void**)((char*)storage + 12) = &data_100b015c;
    void* member = (char*)storage + 92;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    *(float*)((char*)storage + 100) = data_100b013c;
    return storage;
}

extern "C" void fn_0241f8b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

extern "C" void fn_0241ef88(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100b014c;

namespace {
struct SubobjectOwner {
    char unknown_0[0x5C];
    char member;
};
} // namespace

extern "C" void fn_0241f9f4(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_0241ef88(object);
    registration.second = &data_10263910;
    registration.first = &data_100b014c;
    fn_030e9aa8(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" float fn_0241fa48(void* p) { return *(float*)((char*)p + 100); }

extern "C" bool fn_0241faa4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241fab0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0241fabc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0241fac8(void* p) { return false; }

extern "C" bool fn_0241fad0(void* p) { return false; }

extern "C" bool fn_0241fad8(void* p) { return true; }

extern "C" bool fn_0241fae0(void* p) { return false; }

extern "C" bool fn_0241fae8(void* p) { return false; }

extern "C" bool fn_0241faf0(void* p) { return true; }

extern "C" void* fn_0241fafc(void*, void*) { return 0; }

extern "C" int fn_0241fb04(const void*) { return 0; }

extern "C" bool fn_0241fb0c(void* p) { return true; }

extern "C" void* fn_0241fb14(const void*) { return 0; }

extern "C" bool fn_0241fb1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241fb30(void*) {}

extern "C" void* fn_0241fb34(const void*, unsigned int) { return 0; }

extern "C" bool fn_0241fb3c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048abb0, data_1048abac, data_100b012c, Pointer,
                            data_104892e0, data_104892e4, data_100b011c, Pointer, data_10485ed4,
                            data_10486d3c, data_100b010c, Pointer, data_10485ed0, data_10486d38,
                            data_100b00fc);

extern "C" bool fn_0241fb44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
