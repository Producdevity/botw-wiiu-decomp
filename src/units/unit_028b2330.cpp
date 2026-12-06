#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0263e390(void* object, unsigned flags);

extern "C" void fn_028b16d4(void* object, unsigned flags) {
    teardown::destroy<fn_0263e390, 0, 0>(object, flags);
}

extern "C" unsigned fn_028b2324(void* p) { return *(unsigned*)(*(char**)((char*)p + 272) + 0); }

extern "C" unsigned data_104ed42c;

extern "C" float data_104ed430;

extern "C" float data_104ed434;

extern "C" unsigned data_104ed438;

extern "C" const float data_10155858;

extern "C" const float data_1015585c;

extern "C" void fn_028b2330() {
    data_104ed42c = 0;
    data_104ed430 = data_10155858;
    data_104ed434 = data_1015585c;
    data_104ed438 = 0x8004efu;
}

extern "C" bool fn_028b2370(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028b24e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028b24f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028b24fc(void* p) { return false; }

extern "C" bool fn_028b2504(void* p) { return false; }

extern "C" bool fn_028b250c(void* p) { return true; }

extern "C" bool fn_028b2514(void* p) { return false; }

extern "C" bool fn_028b251c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028b2680(const void* object) {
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

extern "C" void* fn_028b2688(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028b26a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028b26b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_028b26bc(void* p) { return (char*)p + 64; }

extern "C" bool fn_028b26e4(void* p) { return true; }

extern "C" void* fn_028b26f0(void* p) { return (char*)p + 104; }

namespace {

struct Object {
    char unknown_0[104];
    float vector[3];
    char unknown_74[72];
    float result;
};

} // namespace

extern "C" float fn_03c6fcf0(const float* vector);

extern "C" void fn_028b26f8(Object* p, const float* vector) {
    p->vector[0] = vector[0];
    p->vector[1] = vector[1];
    p->vector[2] = vector[2];
    p->result = fn_03c6fcf0(vector);
}

extern "C" void fn_028b2744(void* p, float v) { *(float*)((char*)p + 136) = v; }

extern "C" void fn_028b274c(void* p, const void* q) {
    *(float*)((char*)p + 116) = *(const float*)((const char*)q + 0);
    *(float*)((char*)p + 120) = *(const float*)((const char*)q + 4);
    *(float*)((char*)p + 124) = *(const float*)((const char*)q + 8);
}

extern "C" int fn_028b2768(void* p) { return 2048; }

extern "C" unsigned char fn_028b27c8(void* p) { return *((unsigned char*)p + 128); }

typedef bool (*Query)(void*);

extern "C" bool fn_028b27d0(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[111])(p);
}

extern "C" float fn_028b2804(void* p) { return *(float*)(*(char**)((char*)p + 36) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dac0, data_1048dac4, data_1015574c, Pointer,
                            data_10488fc8, data_1048c144, data_1015573c, Pointer, data_10485ed8,
                            data_10486e88, data_1015572c, Pointer, data_10485ed0, data_10486d38,
                            data_1015571c);

extern "C" bool fn_028b2810(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
