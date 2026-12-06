#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026ab744(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026ab798(void* p) { return true; }

typedef float f32;

extern "C" void fn_03191d34(void*, float);

namespace {
struct Source {
    char unknown_0[0x204];
    f32 x;
    char unknown_208[0xC];
    f32 y;
    char unknown_218[0xC];
    f32 z;
};

struct Owner {
    Source* source;
    char unknown_4[0x28];
    f32* scale;
};

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};
} // namespace

extern "C" void fn_026ab86c(void* owner) {
    Vec3 position;
    Source* source = ((Owner*)owner)->source;

    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    fn_03191d34(&position, *((Owner*)owner)->scale);
}

typedef int s32;

extern "C" void fn_026abcd0(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_1010e534;

extern "C" void fn_026abdb8(void* object) {
    fn_026abcd0(object, 0);
    fn_037b8284(object, &data_1010e534, 0);
}

extern "C" bool fn_026ac744(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026ac750(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026ac75c(void* p) { return false; }

extern "C" bool fn_026ac764(void* p) { return false; }

extern "C" bool fn_026ac76c(void* p) { return true; }

extern "C" bool fn_026ac774(void* p) { return false; }

extern "C" bool fn_026ac77c(void* p) { return false; }

extern "C" bool fn_026ac784(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026ac79c(const void* object) {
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

extern "C" void* fn_026ac7a4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026ac7c4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026ac7cc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c578, data_1048c574, data_1010e4a8, Token,
                            data_10485ed8, data_10486e88, data_1010e498, Token, data_10485ed0,
                            data_10486d38, data_1010e488);

extern "C" bool fn_026ac850(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
