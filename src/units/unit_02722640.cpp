#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02722d70(void*, const void*);

extern "C" unsigned char data_1011db20[];

extern "C" void* fn_02721ee8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(400);
        if (!storage)
            return storage;
    }
    fn_02722d70(storage, arg);
    *(const void**)((char*)storage + 12) = data_1011db20;
    return storage;
}

extern "C" void fn_02722ee0(void* object, unsigned flags);

extern "C" void fn_02721f4c(void* object, unsigned flags) {
    teardown::destroy<fn_02722ee0, 0, 0>(object, flags);
}

extern "C" void fn_02722a08(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02722a1c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02722a30(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02722b04(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02722bec(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02722bf8(void*) { return false; }

extern "C" bool fn_02722c00(void*) { return false; }

extern "C" bool fn_02722c08(void* p) { return true; }

extern "C" bool fn_02722c10(void* p) { return false; }

extern "C" bool fn_02722c18(void* p) { return false; }

extern "C" bool fn_02722c20(void*) { return true; }

extern "C" void fn_02722c28(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02722c38(const void* object) {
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

extern "C" void* fn_02722c40(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02722c60(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02722c68(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c8ec, data_1048c8f0, data_1011da70, Pointer,
                            data_1048c0d0, data_1048c0cc, data_1011da50, Pointer, data_10485ed8,
                            data_10486e88, data_1011d9d8, Pointer, data_10485ed0, data_10486d38,
                            data_1011d9c8);

extern "C" bool fn_02722c74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
