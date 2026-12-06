#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_025e83d8(void*);

extern "C" void fn_02888fb4(void*, void*, void*);

extern "C" void fn_0294f828(void*, void*);

namespace {
struct Object {
    void* owner;
    char unknown_4[0x178];
    char field_17c;
};
} // namespace

extern "C" void fn_028898e4(void** object) {
    Object* self = (Object*)object;
    fn_0294f828(self->owner, &self->field_17c);
    fn_02888fb4(object, 0, 0);
    fn_025e83d8(object);
}

extern "C" unsigned char data_1014e254[];

extern "C" unsigned char data_1014e240[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025e83dc(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02889930(void* self) {
    SafeString key;
    if (true) {
        fn_025e83dc(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014e254;
        fn_030e9be0(self, (char*)self + 304, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014e240;
    }
    fn_030e9be0(self, (char*)self + 308, &key);
}

extern "C" bool fn_0288a388(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0288a394(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0288a3a0(void* p) { return false; }

extern "C" bool fn_0288a3a8(void* p) { return false; }

extern "C" bool fn_0288a3b0(void* p) { return true; }

extern "C" bool fn_0288a3b8(void* p) { return false; }

extern "C" bool fn_0288a3c0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0288a3d8(const void* object) {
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

extern "C" void* fn_0288a3e0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0288a400(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0288a408(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d880, data_1048d884, data_1014e138, Pointer,
                            data_104892c8, data_1048b1fc, data_1014e0d0, Pointer, data_10485ed8,
                            data_10486e88, data_1014e0c0, Pointer, data_10485ed0, data_10486d38,
                            data_1014e0b0);

extern "C" bool fn_0288a580(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
