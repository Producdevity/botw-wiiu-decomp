#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_025e7324(void* object, unsigned flags);

extern "C" void fn_027ff6bc(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x154);
        fn_025e7324(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_025e85f0(void* context, void* member);

extern "C" int fn_027ff718(void* context, void* member) {
    fn_025e85f0(context, member);
    return 0;
}

namespace {
struct Object {
    void* owner;
    char unknown_4[0x164];
    unsigned char value_168;
};
} // namespace

extern "C" void fn_025e83d8(void*);

extern "C" void fn_027ffe14(void*, void*);

extern "C" void fn_02b51bb8(void*, int);

extern "C" void fn_02800648(void* object) {
    Object* view = (Object*)object;
    fn_025e83d8(object);
    fn_027ffe14(object, 0);
    fn_02b51bb8(view->owner, view->value_168);
}

extern "C" unsigned char data_1013a3a8[];

extern "C" unsigned char data_1013a3bc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025e83dc(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_0280068c(void* self) {
    SafeString key;
    if (true) {
        fn_025e83dc(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1013a3a8;
        fn_030e9d18(self, (char*)self + 304, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1013a3bc;
    }
    fn_030ea284(self, (char*)self + 308, &key);
}

extern "C" bool fn_02800930(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0280093c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02800948(void* p) { return false; }

extern "C" bool fn_02800950(void* p) { return false; }

extern "C" bool fn_02800958(void* p) { return true; }

extern "C" bool fn_02800960(void* p) { return false; }

extern "C" bool fn_02800968(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02800980(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02800988(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028009a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028009b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_028009c4(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d0f8, data_1048d0fc, data_1013a2e8, Pointer,
                            data_104892c8, data_1048b1fc, data_1013a298, Pointer, data_10485ed8,
                            data_10486e88, data_1013a288, Pointer, data_10485ed0, data_10486d38,
                            data_1013a278);

extern "C" bool fn_02800b34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
