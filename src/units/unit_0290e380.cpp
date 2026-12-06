#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10161f2c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_025e6eb4(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0290e0d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(312);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025e6eb4(storage, a);
    *(const void**)((char*)storage + 12) = &data_10161f2c;
    void* member = (char*)storage + 304;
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

extern "C" void fn_025e7324(void* object, unsigned flags);

extern "C" void fn_0290e164(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_025e7324, 0, 0>(object, release_flags);
}

extern "C" void fn_025e754c(void*, void*);

extern "C" void fn_02b5f6a8(void*, void*, int, void*, void*, void*);

namespace {
struct OwnerFieldContext {
    void* owner;
    char unknown_4[0x12C];
    char field_130;
};
} // namespace

extern "C" void fn_0290e1bc(void** object, void* context) {
    fn_02b5f6a8(reinterpret_cast<OwnerFieldContext*>(object)->owner,
                &reinterpret_cast<OwnerFieldContext*>(object)->field_130, 1, 0, 0, 0);
    fn_025e754c(object, context);
}

extern "C" bool fn_0290e5a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0290e5b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0290e5c0(void* p) { return false; }

extern "C" bool fn_0290e5c8(void* p) { return false; }

extern "C" bool fn_0290e5d0(void* p) { return true; }

extern "C" bool fn_0290e5d8(void* p) { return false; }

extern "C" bool fn_0290e5e0(void* p) { return true; }

extern "C" int fn_0290e5f8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0290e600(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0290e620(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0290e628(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b608, data_1048b60c, data_10161eac, Pointer,
                            data_104892c8, data_1048b1fc, data_10161e8c, Pointer, data_10485ed8,
                            data_10486e88, data_10161e7c, Pointer, data_10485ed0, data_10486d38,
                            data_10161e6c);

extern "C" bool fn_0290e79c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
