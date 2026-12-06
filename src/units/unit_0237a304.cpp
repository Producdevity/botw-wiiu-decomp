#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100932a4;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0237a040(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_100932a4;
    *(int*)((char*)storage + 16) = 0;
    void* field = (char*)storage + 16;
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

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0237a0e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0237a134(void* p) { return true; }

namespace {
struct Owner {
    char unknown_0[0x1C];
    void (*notify)(void*);
};

struct Fields {
    char unknown_0[0x10];
    unsigned char* kind;
    int id;
    Owner* owner;
};
} // namespace

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" float data_10093278;

extern "C" void fn_0237a13c(void* object) {
    Fields* fields = (Fields*)object;
    fields->owner->notify(&fields->id);
    fn_037946f0(object, fields->id, *fields->kind, 0, 0, data_10093278);
}

extern "C" unsigned char data_1009328c[];

extern "C" unsigned char data_10093280[];

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_0237a290(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009328c;
        fn_030e9d18(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10093280;
    }
    fn_030e9aa8(self, (char*)self + 20, &key);
}

extern "C" bool fn_0237a358(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0237a364(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0237a370(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0237a37c(void* p) { return false; }

extern "C" bool fn_0237a384(void* p) { return false; }

extern "C" bool fn_0237a38c(void* p) { return true; }

extern "C" bool fn_0237a394(void* p) { return false; }

extern "C" bool fn_0237a39c(void* p) { return false; }

extern "C" bool fn_0237a3a4(void* p) { return true; }

extern "C" void* fn_0237a3b0(void*, void*) { return 0; }

extern "C" int fn_0237a3b8(const void*) { return 0; }

extern "C" bool fn_0237a3c0(void* p) { return true; }

extern "C" void* fn_0237a3c8(const void*) { return 0; }

extern "C" bool fn_0237a3d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0237a3e4(void*) {}

extern "C" void* fn_0237a3e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0237a3f0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a258, data_1048a25c, data_10093268, Token,
                            data_10485ed4, data_10486d3c, data_10093258, Token, data_10485ed0,
                            data_10486d38, data_10093248);

extern "C" bool fn_0237a3f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
