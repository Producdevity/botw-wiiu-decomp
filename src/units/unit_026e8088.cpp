#include "botw/safe_string.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027fb758(char* self, unsigned mask);

extern "C" bool fn_026e722c(char* value) { return fn_027fb758(value, 64); }

// TYPE-UNRESOLVED mask

extern "C" unsigned char data_10117940[];

extern "C" unsigned char data_10117958[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_027fc594(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_026e797c(void* self) {
    SafeString key;
    if (true) {
        fn_027fc594(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10117940;
        fn_030e9b44(self, (char*)self + 332, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10117958;
    }
    fn_030e9aa8(self, (char*)self + 336, &key);
}

extern "C" void fn_026e8ba4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_026e8bb8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_026e8bcc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_026e8be0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_026e8cb4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_026e8e94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026e8ea0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026e8eac(void* p) { return false; }

extern "C" bool fn_026e8eb4(void* p) { return false; }

extern "C" bool fn_026e8ebc(void* p) { return true; }

extern "C" bool fn_026e8ec4(void* p) { return false; }

extern "C" bool fn_026e8ecc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026e8ee4(const void* object) {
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

extern "C" void* fn_026e8eec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026e8f0c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026e8f14(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_026e8f20(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c7d4, data_1048c7d8, data_10117620, Pointer,
                            data_1048bb18, data_1048bb1c, data_101175d8, Pointer, data_10485ed8,
                            data_10486e88, data_101175c8, Pointer, data_10485ed0, data_10486d38,
                            data_10117550);

extern "C" bool fn_026e8f64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
