#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02722ee0(void* object, unsigned flags);

extern "C" void fn_02635828(void* object, unsigned flags) {
    teardown::destroy<fn_02722ee0, 0, 0>(object, flags);
}

namespace {
struct Object {
    char unknown_0[0xB];
    unsigned char flags;
    char unknown_c[0x1DC];
    unsigned char flag_1e8;
    unsigned char flag_1e9;
};
} // namespace

extern "C" void fn_027233b4(void*);

extern "C" void fn_02635880(void* self) {
    Object* object = (Object*)self;
    fn_027233b4(self);
    object->flag_1e9 = 0;
    object->flag_1e8 = 0;
    object->flags |= 4;
}

extern "C" bool fn_0263633c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02636348(void* p) { return false; }

extern "C" bool fn_02636350(void* p) { return false; }

extern "C" bool fn_02636358(void* p) { return true; }

extern "C" bool fn_02636360(void* p) { return false; }

extern "C" bool fn_02636368(void* p) { return false; }

extern "C" bool fn_02636370(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02636388(const void* object) {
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

extern "C" void* fn_02636390(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026363b0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026363b8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c0d8, data_1048c0d4, data_100fc1bc, Pointer,
                            data_1048c0d0, data_1048c0cc, data_100fc19c, Pointer, data_10485ed8,
                            data_10486e88, data_100fc18c, Pointer, data_10485ed0, data_10486d38,
                            data_100fc17c);

extern "C" bool fn_026363c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
