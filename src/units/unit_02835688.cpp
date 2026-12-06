#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0283416c(void* p) { return false; }

extern "C" bool fn_02834174(void* p) { return false; }

extern "C" void fn_0282fe60(void* object, unsigned flags);

extern "C" void fn_02834298(void* object, unsigned flags) {
    teardown::destroy<fn_0282fe60, 0, 0>(object, flags);
}

extern "C" int fn_028303c4();

extern "C" int fn_02834c04() { return fn_028303c4(); }

extern "C" unsigned char data_10141918[];

extern "C" unsigned char data_10141904[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02830000(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_028354c8(void* self) {
    SafeString key;
    if (true) {
        fn_02830000(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10141918;
        fn_030e9be0(self, (char*)self + 44, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10141904;
    }
    fn_030e9be0(self, (char*)self + 48, &key);
}

extern "C" void fn_028361a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_028361b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_028361cc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_028362a0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02836388(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02836394(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028363a0(void* p) { return false; }

extern "C" bool fn_028363a8(void* p) { return false; }

extern "C" bool fn_028363b0(void* p) { return true; }

extern "C" bool fn_028363b8(void* p) { return false; }

extern "C" bool fn_028363c0(void* p) { return false; }

extern "C" bool fn_028363c8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028363e0(const void* object) {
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

extern "C" void* fn_028363e8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02836408(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02836410(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d4c4, data_1048d4c8, data_10141604, Pointer,
                            data_10486fb0, data_1048d4a0, data_101415f4, Pointer, data_10485ed8,
                            data_10486e88, data_101415e4, Pointer, data_10485ed0, data_10486d38,
                            data_101415d4);

extern "C" bool fn_0283641c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
