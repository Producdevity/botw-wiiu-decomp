#include "botw/runtime_tag_query.h"
#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" unsigned data_10486274;

extern "C" RuntimeTag data_10490d7c;

extern "C" const RuntimeVTable data_102cf848;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102cf848; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10490d7c;
    if (data_10486274 == 0) {
        data_10486274 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_034eeac4(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_034eecd8(void*);

extern "C" void fn_037e5be8(void* object, unsigned flags);

extern "C" void fn_037e6024(void* storage, unsigned flags);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_034eecd8(object);
        if (((char*)object + 60) != 0) {
            fn_037e5be8((char*)object + 68, 0U);
        }
        fn_037e6024((char*)object + 12, 2);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_034eedf4(void* object, unsigned flags) { destroy(object, flags); }

extern "C" int fn_034eee64(void* object, void* other) {
    *(int*)((char*)object + 8) = *(int*)other;
    return 1;
}

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" unsigned int fn_034eee74(const InferredObject* object) {
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

struct LinkedHolder;

extern "C" void* fn_037e61a8(LinkedHolder*);

namespace {
struct FallbackHolderTarget {
    char unknown_0[4];
    void* fallback;
    char unknown_8[4];
    char holder;
};
} // namespace

extern "C" void* fn_034ef6d0(void* object) {
    FallbackHolderTarget* self = static_cast<FallbackHolderTarget*>(object);
    if (fn_037e61a8((LinkedHolder*)&self->holder) != 0) {
        return fn_037e61a8((LinkedHolder*)&self->holder);
    }
    return self->fallback;
}

extern "C" unsigned fn_037e6208(void* p);

extern "C" unsigned fn_034ef728(void* object) { return fn_037e6208((char*)object + 12); }

extern "C" void fn_034ef930(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034ef944(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_034ef958(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034efa2c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034efb14(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_034efb28(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034efbfc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034efcd0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_034efce4(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(8));
    if (context) {
        context[1] = 0;
        context[0] = 0;
    }
    return context;
}

extern "C" unsigned fn_034efef8(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_034f0640(void* object) {
    unsigned int flags = *(unsigned char*)((char*)object + 8);
    flags &= ~1;
    *(unsigned char*)((char*)object + 8) = flags;
}

extern "C" int data_1046ff88;

extern "C" int fn_034f0780() { return data_1046ff88; }

extern "C" unsigned short fn_034f1af4(void* p) { return *(unsigned short*)((char*)p + 10); }

extern "C" unsigned fn_034f1b4c(void* p) { return *(unsigned*)((char*)p + 240); }

extern "C" void fn_038e7c0c(int value, int result);

extern "C" void fn_034f1cb8(int value, int index) { fn_038e7c0c(value + 384, index); }

extern "C" void fn_034f078c(int);

extern "C" void fn_034f1cc0(int value) { fn_034f078c(value); }

extern "C" unsigned fn_034f1e20(void* p) {
    if (*(unsigned*)((char*)p + 76))
        return *(unsigned*)((char*)p + 88);
    return 0;
}

extern "C" int data_1046ff80;

extern "C" void fn_034f1f38(int value) { data_1046ff80 = value; }

extern "C" int fn_034f1f44(int value) { return data_1046ff80 + value; }

extern "C" void fn_034f21bc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034f21d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034f21e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_034f21f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034f22cc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034f2524(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_034f2538(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034f260c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" int data_1046ff84;

extern "C" int fn_034f26f4() { return data_1046ff84; }

extern "C" void fn_034f2700(void* object) {
    *(int*)object = 0;
    *(int*)((char*)object + 4) = 0;
}

extern "C" unsigned char data_102d020c[];

extern "C" void fn_034f28c0(void*);

extern "C" void fn_034f2930(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        {
            const void* const table = data_102d020c;
            (*(const void**)((char*)object + 228)) = table;
        }
        fn_034f28c0(object);
        fn_037e6024((char*)object + 172, 2);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned int fn_034f2a94(const InferredObject* object) {
    return (static_cast<unsigned int>(object->value) & 0x1u);
}
