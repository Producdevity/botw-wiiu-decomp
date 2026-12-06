#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023066e4(void*, const void*);

extern "C" unsigned char data_100803ec[];

extern "C" void* fn_02308238(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(116);
        if (!storage)
            return storage;
    }
    fn_023066e4(storage, arg);
    *(const void**)((char*)storage + 12) = data_100803ec;
    return storage;
}

extern "C" bool fn_023082bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023082c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023082d4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023082e0(void*) { return false; }

extern "C" bool fn_023082e8(void*) { return false; }

extern "C" bool fn_023082f0(void* p) { return true; }

extern "C" bool fn_023082f8(void*, void*) { return true; }

extern "C" bool fn_02308300(void* p) { return false; }

extern "C" bool fn_02308308(void* p) { return false; }

extern "C" bool fn_02308310(void*) { return true; }

extern "C" void fn_02308318(void*) {}

extern "C" void* fn_0230831c(void*, void*) { return 0; }

extern "C" int fn_02308324(const void*) { return 0; }

extern "C" bool fn_0230832c(void*, void*, void*) { return true; }

extern "C" void* fn_02308334(const void*) { return 0; }

extern "C" bool fn_0230833c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02308350(void*) {}

extern "C" void* fn_02308354(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230835c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489c18, data_10489c1c, data_100803d4, Pointer,
                            data_10489128, data_1048912c, data_100803c4, Pointer, data_10487130,
                            data_10487158, data_100803b4, Token, data_10485ed4, data_10486d3c,
                            data_100803a4, Token, data_10485ed0, data_10486d38, data_10080394);

extern "C" bool fn_02308364(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023084a4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int data_100805ac;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02308500(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023066e4(storage, a);
    *(const void**)((char*)storage + 12) = &data_100805ac;
    *(int*)((char*)storage + 116) = 0;
    void* field = (char*)storage + 116;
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

extern "C" void fn_023085a0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_023085fc(void* p) { return true; }

extern "C" unsigned char data_10080584[];

extern "C" unsigned char data_1008057c[];

extern "C" void fn_02306df8(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02308610(void* self) {
    SafeString key;
    if (true) {
        fn_02306df8(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10080584;
        fn_030e9be0(self, (char*)self + 116, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1008057c;
    }
    fn_030e9aa8(self, (char*)self + 120, &key);
}

namespace {
struct Vtable {
    char unknown_0[0x1C];
    void (*method_1c)(void*);
};

struct VirtualValueSource {
    char unknown_0[0x78];
    int value_78;
    Vtable* vtable;
};
} // namespace

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" float data_10080590;

extern "C" void fn_0230868c(void* self) {
    VirtualValueSource* object = static_cast<VirtualValueSource*>(self);
    Vtable* vtable = object->vtable;
    if (object != 0) {
        vtable->method_1c(&object->value_78);
        fn_037946f0(self, object->value_78, 1, 0, 0, data_10080590);
    }
}

extern "C" bool fn_023089cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023089d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023089e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023089f0(void* p) { return false; }

extern "C" bool fn_023089f8(void* p) { return false; }

extern "C" bool fn_02308a00(void* p) { return true; }

extern "C" bool fn_02308a08(void* p) { return false; }

extern "C" bool fn_02308a10(void* p) { return false; }

extern "C" bool fn_02308a18(void* p) { return true; }

extern "C" void* fn_02308a24(void*, void*) { return 0; }

extern "C" int fn_02308a2c(const void*) { return 0; }

extern "C" bool fn_02308a34(void* p) { return true; }

extern "C" void* fn_02308a3c(const void*) { return 0; }

extern "C" bool fn_02308a44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02308a58(void*) {}

extern "C" void* fn_02308a5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02308a64(void*, const void*) { return true; }
