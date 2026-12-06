#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" int data_100ad12c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_024103a8(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0240f9b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(164);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_024103a8(storage, a);
    *(const void**)((char*)storage + 12) = &data_100ad12c;
    void* member = (char*)storage + 156;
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

typedef int s32;

extern "C" void fn_02410df0(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100ad124;

namespace {
struct SubobjectOwner {
    char unknown_0[0x9C];
    char member;
};
} // namespace

extern "C" void fn_0240fac8(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_02410df0(object);
    registration.second = &data_10263910;
    registration.first = &data_100ad124;
    fn_030e9aa8(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_0240fb1c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0240fb28(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0240fb34(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0240fb40(void* p) { return false; }

extern "C" bool fn_0240fb48(void* p) { return false; }

extern "C" bool fn_0240fb50(void* p) { return true; }

extern "C" bool fn_0240fb58(void* p) { return false; }

extern "C" bool fn_0240fb60(void* p) { return false; }

extern "C" bool fn_0240fb68(void* p) { return true; }

extern "C" void* fn_0240fb74(void*, void*) { return 0; }

extern "C" int fn_0240fb7c(const void*) { return 0; }

extern "C" bool fn_0240fb84(void* p) { return true; }

extern "C" void* fn_0240fb8c(const void*) { return 0; }

extern "C" bool fn_0240fb94(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0240fba8(void*) {}

extern "C" void* fn_0240fbac(const void*, unsigned int) { return 0; }

extern "C" bool fn_0240fbb4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048aaac, data_1048aab0, data_100ad110, Pointer,
                            data_10489f20, data_10489f1c, data_100ad100, Pointer, data_104875b8,
                            data_104875bc, data_100ad0f0, Token, data_10485ed4, data_10486d3c,
                            data_100ad0e0, Token, data_10485ed0, data_10486d38, data_100ad0d0);

extern "C" bool fn_0240fbbc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned char data_100ad294[];

extern "C" unsigned char data_100ad28c[];

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_0240fef4(void* self) {
    SafeString key;
    if (true) {
        fn_02410df0(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ad294;
        fn_030e9be0(self, (char*)self + 156, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ad28c;
    }
    fn_030e9aa8(self, (char*)self + 160, &key);
}

extern "C" bool fn_024101c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024101d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024101e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024101ec(void* p) { return false; }

extern "C" bool fn_024101f4(void* p) { return false; }

extern "C" bool fn_024101fc(void* p) { return true; }

extern "C" bool fn_02410204(void* p) { return false; }

extern "C" bool fn_0241020c(void* p) { return false; }

extern "C" bool fn_02410214(void* p) { return true; }

extern "C" void* fn_02410220(void*, void*) { return 0; }

extern "C" int fn_02410228(const void*) { return 0; }

extern "C" bool fn_02410230(void* p) { return true; }

extern "C" void* fn_02410238(const void*) { return 0; }

extern "C" bool fn_02410240(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02410254(void*) {}

extern "C" void* fn_02410258(const void*, unsigned int) { return 0; }

extern "C" bool fn_02410260(void*, const void*) { return true; }
