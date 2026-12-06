#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023066e4(void*, const void*);

extern "C" unsigned char data_1007f0e4[];

extern "C" void* fn_02304bc0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(116);
        if (!storage)
            return storage;
    }
    fn_023066e4(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007f0e4;
    return storage;
}

extern "C" bool fn_02304c24(void*, void*) { return true; }

extern "C" bool fn_02304c5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02304c68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02304c74(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02304c80(void*) { return false; }

extern "C" bool fn_02304c88(void*) { return false; }

extern "C" bool fn_02304c90(void* p) { return true; }

extern "C" bool fn_02304c98(void* p) { return false; }

extern "C" bool fn_02304ca0(void* p) { return false; }

extern "C" bool fn_02304ca8(void*) { return true; }

extern "C" void fn_02304cb0(void*) {}

extern "C" void* fn_02304cb4(void*, void*) { return 0; }

extern "C" int fn_02304cbc(const void*) { return 0; }

extern "C" bool fn_02304cc4(void*, void*, void*) { return true; }

extern "C" void* fn_02304ccc(const void*) { return 0; }

extern "C" bool fn_02304cd4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02304ce8(void*) {}

extern "C" void* fn_02304cec(const void*, unsigned int) { return 0; }

extern "C" bool fn_02304cf4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489ba8, data_10489bac, data_1007f0c4, Pointer,
                            data_10489128, data_1048912c, data_1007f0b4, Pointer, data_10487130,
                            data_10487158, data_1007f0a4, Token, data_10485ed4, data_10486d3c,
                            data_1007f094, Token, data_10485ed0, data_10486d38, data_1007f084);

extern "C" bool fn_02304cfc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02304e3c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_1007f270[];

extern "C" void* fn_02304e98(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(116);
        if (!storage)
            return storage;
    }
    fn_023066e4(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007f270;
    return storage;
}

extern "C" bool fn_02304f1c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02304f28(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02304f34(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02304f40(void*) { return false; }

extern "C" bool fn_02304f48(void*) { return false; }

extern "C" bool fn_02304f50(void* p) { return true; }

extern "C" bool fn_02304f58(void*, void*) { return true; }

extern "C" bool fn_02304f60(void* p) { return false; }

extern "C" bool fn_02304f68(void* p) { return false; }

extern "C" bool fn_02304f70(void*) { return true; }

extern "C" void fn_02304f78(void*) {}

extern "C" void* fn_02304f7c(void*, void*) { return 0; }

extern "C" int fn_02304f84(const void*) { return 0; }

extern "C" bool fn_02304f8c(void*, void*, void*) { return true; }

extern "C" void* fn_02304f94(const void*) { return 0; }

extern "C" bool fn_02304f9c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02304fb0(void*) {}

extern "C" void* fn_02304fb4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02304fbc(void*, const void*) { return true; }

extern "C" void fn_02305104(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int data_1007f404;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023066e4(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_02b614e0(void*);

extern "C" void* fn_02305160(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(132);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023066e4(storage, a);
    *(const void**)((char*)storage + 12) = &data_1007f404;
    void* member = (char*)storage + 116;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    fn_02b614e0((char*)storage + 124);
    return storage;
}

extern "C" bool fn_02305264(void* p) { return true; }

extern "C" void fn_023067f8(void*);

extern "C" void fn_02b61634(void*, void*, void*);

extern "C" void* fn_037966a8(void*);

namespace {
struct SubobjectOwner {
    char unknown_0[0x7C];
    char member[1];
};
} // namespace

extern "C" void fn_0230526c(void** holder) {
    int value;

    fn_023067f8(holder);
    void* target = fn_037966a8(*holder);
    value = 3;
    fn_02b61634(reinterpret_cast<SubobjectOwner*>(holder)->member, target, &value);
}

extern "C" void* fn_037966a8(void* object);

extern "C" void fn_02b616bc(void* destination, void* source);

extern "C" void fn_02306cb8(void* object);

extern "C" void fn_023052bc(void* p) {
    void* value = fn_037966a8(*(void**)p);
    fn_02b616bc((char*)p + 124, value);
    fn_02306cb8(p);
}

extern "C" unsigned data_104b6444;

extern "C" float data_104b6448;

extern "C" float data_104b644c;

extern "C" unsigned data_104b6450;

extern "C" const float data_1007f3fc;

extern "C" const float data_1007f400;

extern "C" void fn_023053b0() {
    data_104b6444 = 0;
    data_104b6448 = data_1007f3fc;
    data_104b644c = data_1007f400;
    data_104b6450 = 0x8004efu;
}

extern "C" bool fn_023053f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023053fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02305408(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02305414(void* p) { return false; }

extern "C" bool fn_0230541c(void* p) { return false; }

extern "C" bool fn_02305424(void* p) { return true; }

extern "C" bool fn_0230542c(void* p) { return false; }

extern "C" bool fn_02305434(void* p) { return false; }

extern "C" bool fn_0230543c(void* p) { return true; }

extern "C" void* fn_02305448(void*, void*) { return 0; }

extern "C" int fn_02305450(const void*) { return 0; }

extern "C" bool fn_02305458(void* p) { return true; }

extern "C" void* fn_02305460(const void*) { return 0; }

extern "C" bool fn_02305468(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230547c(void*) {}

extern "C" void* fn_02305480(const void*, unsigned int) { return 0; }

extern "C" bool fn_02305488(void*, const void*) { return true; }
