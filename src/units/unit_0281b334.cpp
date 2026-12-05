#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_028da320(void* object, unsigned flags);

extern "C" void fn_0281abac(void* object, unsigned flags) {
    teardown::destroy<fn_028da320, 0, 0>(object, flags);
}

namespace {
typedef int (*Method)(void*);

struct Object {
    int id;
    char padding_4[8];
    void* const* vtable;
};
} // namespace

extern "C" void fn_028dab84(void*);

extern "C" void fn_02b50a38(unsigned char, int);

extern "C" void fn_0281b2dc(void* object) {
    Object* view = (Object*)object;
    fn_028dab84(object);
    if (((Method)view->vtable[11])(object) == 0) {
        fn_02b50a38(0U, view->id);
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0281b388(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_0281b4c0(void* p) { return false; }

extern "C" bool fn_0281b4c8(void* p) { return false; }

extern "C" bool fn_0281b4d0(void* p) { return true; }

extern "C" bool fn_0281b4d8(void* p) { return false; }

extern "C" bool fn_0281b4e0(void* p) { return false; }

extern "C" bool fn_0281b4e8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0281b500(const void* object) {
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

extern "C" void* fn_0281b508(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0281b528(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0281b530(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0281b53c(void* p) { return true; }

extern "C" void fn_0281b544(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 56);
    out[0] = *(const float*)(q + 0);
    out[1] = *(const float*)(q + 4);
    out[2] = *(const float*)(q + 8);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d358, data_1048d35c, data_1013de24, Pointer,
                            data_1048d350, data_1048d354, data_1013de14, Pointer, data_10485ed8,
                            data_10486e88, data_1013de04, Pointer, data_10485ed0, data_10486d38,
                            data_1013ddf4);

extern "C" bool fn_0281b564(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
