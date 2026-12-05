#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023fe8ec(void*, const void*);

extern "C" unsigned char data_1008adf0[];

extern "C" void* fn_023455c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_023fe8ec(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008adf0;
    return storage;
}

extern "C" void fn_023fe96c(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_0234565c(void* object) {
    fn_023fe96c(object);
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" bool fn_023456a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023456b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023456c0(void* p) { return false; }

extern "C" bool fn_023456c8(void* p) { return false; }

extern "C" bool fn_023456d0(void* p) { return true; }

extern "C" bool fn_023456d8(void* p) { return true; }

extern "C" bool fn_023456e0(void* p) { return false; }

extern "C" bool fn_023456e8(void* p) { return false; }

extern "C" bool fn_023456f0(void* p) { return true; }

extern "C" void* fn_023456fc(void*, void*) { return 0; }

extern "C" int fn_02345704(const void*) { return 0; }

extern "C" bool fn_0234570c(void* p) { return true; }

extern "C" void* fn_02345714(const void*) { return 0; }

extern "C" bool fn_0234571c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02345730(void*) {}

extern "C" void* fn_02345734(const void*, unsigned int) { return 0; }

extern "C" bool fn_0234573c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048739c, data_104873a0, data_1008ade0, Pointer,
                            data_10487388, data_10487384, data_1008add0, Pointer, data_10487130,
                            data_10487158, data_1008adc0, Token, data_10485ed4, data_10486d3c,
                            data_1008adb0, Token, data_10485ed0, data_10486d38, data_1008ada0);

extern "C" bool fn_02345744(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023458d4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int data_1008af5c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0245ef94(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02345928(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0245ef94(storage, a);
    *(const void**)((char*)storage + 12) = &data_1008af5c;
    *(int*)((char*)storage + 60) = 0;
    void* field = (char*)storage + 60;
    void* member = (char*)field + 4;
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

extern "C" void fn_0245f00c(void*);

extern "C" void fn_02345a3c(void* object) {
    fn_0245f00c(object);
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" unsigned char data_1008af4c[];

extern "C" unsigned char data_1008af44[];

extern "C" void fn_0245f138(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02345a8c(void* self) {
    SafeString key;
    if (true) {
        fn_0245f138(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1008af4c;
        fn_030e9d18(self, (char*)self + 60, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1008af44;
    }
    fn_030e9aa8(self, (char*)self + 64, &key);
}

extern "C" bool fn_02345b08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02345b14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02345b20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02345b2c(void* p) { return false; }

extern "C" bool fn_02345b34(void* p) { return false; }

extern "C" bool fn_02345b3c(void* p) { return true; }

extern "C" bool fn_02345b44(void* p) { return false; }

extern "C" bool fn_02345b4c(void* p) { return false; }

extern "C" bool fn_02345b54(void* p) { return true; }

extern "C" void* fn_02345b60(void*, void*) { return 0; }

extern "C" int fn_02345b68(const void*) { return 0; }

extern "C" bool fn_02345b70(void* p) { return true; }

extern "C" void* fn_02345b78(const void*) { return 0; }

extern "C" bool fn_02345b80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02345b94(void*) {}

extern "C" void* fn_02345b98(const void*, unsigned int) { return 0; }

extern "C" bool fn_02345ba0(void*, const void*) { return true; }

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008b0b4[];

extern "C" void* fn_02345d50(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008b0b4;
    return storage;
}

extern "C" void fn_02345db4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02345e08(void*, void*) { return true; }

extern "C" void fn_02345e10(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" bool fn_023460c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023460d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023460e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023460ec(void*) { return false; }

extern "C" bool fn_023460f4(void*) { return false; }

extern "C" bool fn_023460fc(void* p) { return true; }

extern "C" bool fn_02346104(void* p) { return false; }

extern "C" bool fn_0234610c(void* p) { return false; }

extern "C" bool fn_02346114(void*) { return true; }

extern "C" void fn_0234611c(void*) {}

extern "C" void* fn_02346120(void*, void*) { return 0; }

extern "C" int fn_02346128(const void*) { return 0; }

extern "C" bool fn_02346130(void*, void*, void*) { return true; }

extern "C" void* fn_02346138(const void*) { return 0; }

extern "C" bool fn_02346140(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02346154(void*) {}

extern "C" void* fn_02346158(const void*, unsigned int) { return 0; }

extern "C" bool fn_02346160(void*, const void*) { return true; }
