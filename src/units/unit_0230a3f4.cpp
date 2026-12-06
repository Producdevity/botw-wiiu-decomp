#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" float fn_02309ee4(void* p) { return *(float*)((char*)p + 52); }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02309eec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int data_10080dd8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0241bc08(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02309f48(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(100);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0241bc08(storage, a);
    *(const void**)((char*)storage + 12) = &data_10080dd8;
    void* member = (char*)storage + 92;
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

extern "C" void fn_0241bce0(void* object, unsigned flags);

extern "C" void fn_02309fdc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0241bce0, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_0241c474(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10080dd0;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x5C];
    unsigned char member_5c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0230a0a8(void* object) {
    TypeRecord record;

    fn_0241c474(object);
    record.base = &data_10263910;
    record.type = &data_10080dd0;
    fn_030e9aa8(object, static_cast<SubobjectOwner*>(object)->member_5c, &record.type);
}

extern "C" bool fn_0230a0fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230a108(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230a114(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0230a120(void* p) { return false; }

extern "C" bool fn_0230a128(void* p) { return false; }

extern "C" bool fn_0230a130(void* p) { return true; }

extern "C" bool fn_0230a138(void* p) { return false; }

extern "C" bool fn_0230a140(void* p) { return false; }

extern "C" bool fn_0230a148(void* p) { return true; }

extern "C" void* fn_0230a154(void*, void*) { return 0; }

extern "C" int fn_0230a15c(const void*) { return 0; }

extern "C" bool fn_0230a164(void* p) { return true; }

extern "C" void* fn_0230a16c(const void*) { return 0; }

extern "C" bool fn_0230a174(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230a188(void*) {}

extern "C" void* fn_0230a18c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230a194(void*, const void*) { return true; }

extern "C" float fn_0230a19c(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" const float data_10080dd4;

extern "C" float fn_0230a1a8(void* p) { return data_10080dd4; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489c38, data_10489c3c, data_10080dbc, Pointer,
                            data_10489c30, data_10489c34, data_10080dac, Pointer, data_10485ed4,
                            data_10486d3c, data_10080d9c, Pointer, data_10485ed0, data_10486d38,
                            data_10080d8c);

extern "C" bool fn_0230a1b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10080f3c[];

extern "C" void* fn_0230a2b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10080f3c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_0230a320(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0230a374(void*, void*) { return true; }

extern "C" void fn_0230a3b0(void*) {}

extern "C" unsigned char data_10080f28[];

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_0230a3b4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10080f28;
    }
    fn_030e9d18(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104b64f0;

extern "C" float data_104b64f4;

extern "C" float data_104b64f8;

extern "C" unsigned data_104b64fc;

extern "C" const float data_10080f34;

extern "C" const float data_10080f38;

extern "C" void fn_0230a3f4() {
    data_104b64f0 = 0;
    data_104b64f4 = data_10080f34;
    data_104b64f8 = data_10080f38;
    data_104b64fc = 0x8004efu;
}

extern "C" bool fn_0230a434(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230a440(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230a44c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0230a458(void*) { return false; }

extern "C" bool fn_0230a460(void*) { return false; }

extern "C" bool fn_0230a468(void* p) { return true; }

extern "C" bool fn_0230a470(void* p) { return false; }

extern "C" bool fn_0230a478(void* p) { return false; }

extern "C" bool fn_0230a480(void*) { return true; }

extern "C" void fn_0230a488(void*) {}

extern "C" void* fn_0230a48c(void*, void*) { return 0; }

extern "C" int fn_0230a494(const void*) { return 0; }

extern "C" bool fn_0230a49c(void*, void*, void*) { return true; }

extern "C" void* fn_0230a4a4(const void*) { return 0; }

extern "C" bool fn_0230a4ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230a4c0(void*) {}

extern "C" void* fn_0230a4c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230a4cc(void*, const void*) { return true; }
