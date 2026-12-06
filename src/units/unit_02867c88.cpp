#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

struct Counts {
    unsigned char unknown_0[112];
    int first[4];
    int second[4];
    unsigned char unknown_90[384];
    int index;
};
static inline const int& countAt(const int* values, unsigned index) {
    if (index < 4)
        return values[index];
    return values[0];
}

extern "C" int fn_028662c0(const Counts* object, unsigned kind) {
    int result = 0;
    int index = object->index;
    if (index < 0)
        index = 0;
    else if (index > 3)
        index = 3;
    unsigned clampedIndex = index;
    switch (kind) {
    case 0:
        result = countAt(object->first, clampedIndex);
        break;
    case 1:
        result = countAt(object->second, clampedIndex);
        break;
    }
    return result;
}

typedef int s32;

extern "C" void fn_028650bc(void*, int);

extern "C" void fn_02865c54(void*, int);

namespace {
struct Object {
    char unknown_0[0x1A8];
    s32 value_1a8;
    char unknown_1ac[0x30];
    s32 value_1dc;
};
} // namespace

extern "C" void fn_02867a8c(void* object) {
    fn_028650bc(object, -1);
    fn_02865c54(object, -1);
    ((Object*)object)->value_1a8 = 0;
    ((Object*)object)->value_1dc = 0;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02867fb8(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0286808c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_028681ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028681b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028681c4(void* p) { return false; }

extern "C" bool fn_028681cc(void* p) { return false; }

extern "C" bool fn_028681d4(void* p) { return true; }

extern "C" bool fn_028681dc(void* p) { return false; }

extern "C" bool fn_028681e4(void* p) { return false; }

extern "C" bool fn_028681ec(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02868204(const void* object) {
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

extern "C" void* fn_0286820c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0286822c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02868234(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain, Pointer, data_10487c48, data_10487c4c, data_1014929c,
                                    Pointer, data_10487c50, data_10487c54, data_101492bc, Pointer,
                                    data_10485ecc, data_10487120, data_101491b4);

extern "C" bool fn_02868398(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_02868454(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_0378da14(receiver + 4);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}
