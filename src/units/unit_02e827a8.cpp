#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

namespace {
struct InferredInner {
    unsigned char unknown_0[60];
    unsigned int value;
};

struct InferredObject {
    unsigned char unknown_0[12];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned int fn_02e73e38(const InferredObject* object) { return object->inner->value; }

extern "C" int fn_02e73e44(void* object) {
    return *(int*)(*(char**)(*(char**)((char*)object + 8) + 4) + 628);
}

namespace {
struct Extents {
    unsigned char unknown_0[564];
    int rows;
    int columns;
};
struct Stride {
    unsigned char unknown_0[12];
    int bytes;
};
struct Layout {
    unsigned char unknown_0[4];
    Extents* extents;
    unsigned char unknown_8[20];
    Stride* stride;
};
struct Block {
    unsigned char unknown_0[8];
    Layout* layout;
    unsigned char unknown_c[20];
    unsigned char* base;
};
typedef char BlockSize[sizeof(Block) == 36 ? 1 : -1];
} // namespace

namespace {
inline unsigned char* impl(Block* block) {
    Extents* extents = block->layout->extents;
    return block->base + block->layout->stride->bytes * (extents->rows * extents->columns);
}
} // namespace

extern "C" unsigned char* fn_02e73e54(void* block) { return impl(static_cast<Block*>(block)); }

struct FloatPair {
    float x;
    float y;
};

extern "C" FloatPair fn_02e74378(void* context, int index, unsigned group);

extern "C" FloatPair fn_02e74434(void* context, int index, unsigned group) {
    return fn_02e74378(context, index, group);
}

extern "C" void fn_02e7607c(void*, void*);

extern "C" void fn_02e76138(void*, void*);

extern "C" void fn_02e7639c(void*);

extern "C" void fn_02e7774c(void*);

extern "C" void fn_02e7777c(void* object, void* other) {
    fn_02e7607c(object, other);
    fn_02e76138(object, other);
    fn_02e7639c(object);
    fn_02e7774c(object);
}

namespace {
struct Object {
    unsigned char unknown_0[696];
    int value;
};
} // namespace

extern "C" void fn_02e7b510(Object* object, int value) {
    if (object->value <= value)
        object->value = value;
}

extern "C" void fn_02e7b524(void* object, int value) {
    if ((*(int*)((char*)object + 696)) <= value) {
        *(int*)((char*)object + 696) = value;
    }
}

extern "C" void fn_02e7d254(int);

extern "C" void fn_02e7d2e4(int value) { fn_02e7d254(value); }

extern "C" void fn_02e82fbc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02e82fd0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02e82ff8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02e831bc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" unsigned data_104916d8;

extern "C" RuntimeTag data_1049177c;

extern "C" const RuntimeVTable data_10217b34;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10217b34; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_1049177c;
    if (data_104916d8 == 0) {
        data_104916d8 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_02e83290(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
