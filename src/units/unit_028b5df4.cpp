#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0263e390(void* object, unsigned flags);

extern "C" void fn_028b3080(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0263e390, 0, 0>(object, release_flags);
}

extern "C" void* fn_028b479c(void* p) { return (char*)p + 288; }

extern "C" unsigned char fn_028b4e80(void* p) { return *((unsigned char*)p + 354); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_028b603c(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_028b6068(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028b60d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028b60dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028b60e8(void* p) { return false; }

extern "C" bool fn_028b60f0(void* p) { return false; }

extern "C" bool fn_028b60f8(void* p) { return true; }

extern "C" bool fn_028b6100(void* p) { return false; }

extern "C" bool fn_028b6108(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028b626c(const void* object) {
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

extern "C" void* fn_028b6274(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028b6294(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028b629c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028b62c8(void* p) { return false; }

extern "C" void* fn_028b62d0(void* p) { return (char*)p + 104; }

namespace {

struct Object {
    char unknown_0[104];
    float vector[3];
    char unknown_74[72];
    float result;
};

} // namespace

extern "C" float fn_03c6fcf0(const float* vector);

extern "C" void fn_028b62d8(Object* p, const float* vector) {
    p->vector[0] = vector[0];
    p->vector[1] = vector[1];
    p->vector[2] = vector[2];
    p->result = fn_03c6fcf0(vector);
}

extern "C" void fn_028b6324(void* p, float v) { *(float*)((char*)p + 136) = v; }

extern "C" void fn_028b632c(void* p, const void* q) {
    *(float*)((char*)p + 116) = *(const float*)((const char*)q + 0);
    *(float*)((char*)p + 120) = *(const float*)((const char*)q + 4);
    *(float*)((char*)p + 124) = *(const float*)((const char*)q + 8);
}

extern "C" unsigned char fn_028b6348(void* p) { return *((unsigned char*)p + 128); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048db04, data_1048db00, data_10155c9c, Pointer,
                            data_10488fc8, data_1048c144, data_10155c5c, Pointer, data_10485ed8,
                            data_10486e88, data_10155c4c, Pointer, data_10485ed0, data_10486d38,
                            data_10155c3c);

extern "C" bool fn_028b6350(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
