#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_03588260(void*, void*) {}

extern "C" void fn_03588264(void*) {}

extern "C" void fn_03588268(void*) {}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0358826c(void* storage) {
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

extern "C" void fn_03589ecc(void* p) { *(int*)((char*)p + 112) = 0; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0358a0d8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0358a1ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_104940b4;

extern "C" RuntimeTag data_104953e8;

extern "C" const RuntimeVTable data_102e59f0;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102e59f0; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104953e8;
    if (data_104940b4 == 0) {
        data_104940b4 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0358a1c0(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
