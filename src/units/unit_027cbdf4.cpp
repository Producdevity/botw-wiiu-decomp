#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_027b80bc(void*, const void*);

extern "C" void* fn_02b563e0(void*);

extern "C" unsigned char data_101328ec[];

extern "C" void* fn_027cbb90(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(604);
        if (!storage)
            return storage;
    }
    fn_027b80bc(storage, arg);
    *(const void**)((char*)storage + 12) = data_101328ec;
    fn_02b563e0((char*)storage + 416);
    return storage;
}

extern "C" void fn_02b565bc(void* object, unsigned flags);

extern "C" void fn_027b8364(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_027cbbfc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02b565bc(static_cast<unsigned char*>(object) + 416, 2);
        fn_027b8364(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

extern "C" void fn_027b8bcc(void*);

extern "C" void fn_02b565d0(void*, void*, int);

extern "C" void fn_037b8798(void*, void*, int, int, void*);

extern "C" s32 data_10132884;

namespace {
struct Object {
    void* owner;
    unsigned char unknown_4[0x19C];
    unsigned char member_1a0;
    unsigned char unknown_1a1[0xAB];
    signed char value_24c;
};
} // namespace

extern "C" void fn_027cbc60(void* self) {
    Object* object = (Object*)self;
    fn_027b8bcc(object);
    fn_02b565d0(&object->member_1a0, object->owner, 1);
    object->value_24c = 0;
    fn_037b8798(object, &data_10132884, 1, 3, 0);
}

extern "C" unsigned data_104e5290;

extern "C" float data_104e5294;

extern "C" float data_104e5298;

extern "C" unsigned data_104e529c;

extern "C" const float data_101328e4;

extern "C" const float data_101328e8;

extern "C" void fn_027cbdf4() {
    data_104e5290 = 0;
    data_104e5294 = data_101328e4;
    data_104e5298 = data_101328e8;
    data_104e529c = 0x8004efu;
}

extern "C" void fn_027cbe48(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_027cbf30(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_027cc004(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027cc010(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027cc01c(void* p) { return false; }

extern "C" bool fn_027cc024(void* p) { return true; }

extern "C" bool fn_027cc02c(void* p) { return false; }

extern "C" bool fn_027cc034(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027cc048(const void* object) {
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

extern "C" void* fn_027cc050(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027cc070(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027cc078(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_027cc084(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cee0, data_1048cee4, data_10132874, Pointer,
                            data_1048b4f8, data_1048b4fc, data_10132864, Pointer, data_10485ed8,
                            data_10486e88, data_10132854, Pointer, data_10485ed0, data_10486d38,
                            data_101327dc);

extern "C" bool fn_027cc08c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
