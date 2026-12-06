#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0281b7a8(void* object, unsigned flags);

extern "C" void fn_0282be3c(void* object, unsigned flags) {
    teardown::destroy<fn_0281b7a8, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0281bfc0(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101402b8;

namespace {
struct Object {
    unsigned char unknown_0[0x50];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0282c464(void* object) {
    Registration registration;

    fn_0281bfc0(object);
    registration.second = &data_10263910;
    registration.first = &data_101402b8;
    fn_030e9be0(object, ((Object*)object)->member, &registration.first);
}

extern "C" void fn_0281c000(void*, void*);

extern "C" void fn_02b482e0(void*, void*);

extern "C" void fn_0282c708(void** self, void* arg) {
    if (arg != 0) {
        void* head = *self;
        fn_02b482e0(arg, head);
        fn_0281c000(self, arg);
    }
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0282ca68(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0282cb3c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0282cb50(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0282ccc4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0282ccd0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0282ccdc(void* p) { return false; }

extern "C" bool fn_0282cce4(void* p) { return false; }

extern "C" bool fn_0282ccec(void* p) { return true; }

extern "C" bool fn_0282ccf4(void* p) { return false; }

extern "C" bool fn_0282ccfc(void* p) { return false; }

extern "C" bool fn_0282cd04(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0282ce68(const void* object) {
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

extern "C" void* fn_0282ce70(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0282ce90(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0282ce98(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0282cea4(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d420, data_1048d424, data_10140268, Pointer,
                            data_1048d2f8, data_1048d2fc, data_101401e0, Pointer, data_10485ed8,
                            data_10486e88, data_101401d0, Pointer, data_10485ed0, data_10486d38,
                            data_101401c0);

extern "C" bool fn_0282ceac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
