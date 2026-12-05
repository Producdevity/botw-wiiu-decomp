#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b27110(void* object, unsigned flags);

extern "C" void fn_027b8364(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_02795bac(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02b27110(static_cast<unsigned char*>(object) + 420, 2);
        fn_027b8364(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_027ba8d0(void* context);

extern "C" void fn_02795c88(void* context);

extern "C" void fn_02795dec(void* context) {
    __schedule_barrier();
    fn_027ba8d0(context);
    fn_02795c88(context);
}

extern "C" bool fn_02796e54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02796e60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02796e6c(void* p) { return false; }

extern "C" bool fn_02796e74(void* p) { return true; }

extern "C" bool fn_02796e7c(void* p) { return false; }

extern "C" bool fn_02796e84(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02796e98(const void* object) {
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

extern "C" void* fn_02796ea0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02796ec0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02796ec8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02796ed4(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ce24, data_1048ce28, data_1012dd9c, Pointer,
                            data_1048b4f8, data_1048b4fc, data_1012dd8c, Pointer, data_10485ed8,
                            data_10486e88, data_1012dd7c, Pointer, data_10485ed0, data_10486d38,
                            data_1012dd6c);

extern "C" bool fn_02796f14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
