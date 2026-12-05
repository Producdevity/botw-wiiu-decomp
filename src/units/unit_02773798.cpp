#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02772cac(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0251090c(void* object, unsigned flags);

extern "C" void fn_02772e7c(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x90);
        fn_0378da14(static_cast<unsigned char*>(object) + 0x74);
        fn_0251090c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_1012a080[];

extern "C" unsigned char data_1012a090[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025117bc(void*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_02773040(void* self) {
    SafeString key;
    if (true) {
        fn_025117bc(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012a080;
        fn_030ea03c(self, (char*)self + 108, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012a090;
    }
    fn_030ea03c(self, (char*)self + 112, &key);
}

extern "C" float fn_027733d8(void* p) { return *(float*)(*(char**)((char*)p + 108) + 0); }

extern "C" int fn_02511948(void* object);

extern "C" int fn_033aa78c(void* owner, int value);

namespace {
struct Object {
    void* owner;
    char padding_4[0x9C];
    int value_a0;
};
} // namespace

extern "C" int fn_0277373c(void* object) {
    Object* self = (Object*)object;
    if (fn_033aa78c(self->owner, 0) != 0) {
        return fn_02511948(object);
    }
    return self->value_a0;
}

extern "C" bool fn_027739c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027739cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027739d8(void* p) { return false; }

extern "C" bool fn_027739e0(void* p) { return false; }

extern "C" bool fn_027739e8(void* p) { return true; }

extern "C" bool fn_027739f0(void* p) { return false; }

extern "C" bool fn_027739f8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02773a10(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02773a18(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02773a38(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02773a40(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486e80, data_10486e84, data_1012a04c, Pointer,
                            data_10486e8c, data_10486e90, data_1012a014, Pointer, data_10485ed8,
                            data_10486e88, data_1012a004, Pointer, data_10485ed0, data_10486d38,
                            data_10129ff4);

extern "C" bool fn_02773a4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
