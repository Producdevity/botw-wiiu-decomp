#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

extern "C" void* data_104637c4;

extern "C" char* data_104637c0;

extern "C" void fn_02a30804() {
    if (data_104637c4) {
        void* p = data_104637c4;
        data_104637c4 = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_104637c0) {
            void* q = (void*)data_104637c0;
            (*(void (**)(void*, int))(*(char**)q + 12))(q, 3);
        }
        data_104637c0 = 0;
    }
}

namespace {
struct InferredObject {
    unsigned char unknown_0[258];
    unsigned char value;
};
} // namespace

extern "C" bool fn_02a32dac(const InferredObject* object) { return object->value == 1u; }

extern "C" bool fn_0378da88(void* context);

extern "C" bool fn_02a32e00(void* object) { return fn_0378da88((char*)object + 20); }

extern "C" bool fn_0378da88(void*);

extern "C" bool fn_0378dacc(void*, void*);

struct Opaque_Table_fn_02a32e08 {
    unsigned char unknown_0[1044];
    void* (*lookup)(void*);
};

struct Opaque_Key_fn_02a32e08 {
    unsigned char unknown_0[232];
    Opaque_Table_fn_02a32e08* table;
};

struct Opaque_fn_02a32e08 {
    unsigned char unknown_0[20];
    unsigned char slot[1];
};

extern "C" bool fn_02a32e08(Opaque_fn_02a32e08* object, Opaque_Key_fn_02a32e08* key) {
    char* found = (char*)key->table->lookup(key);
    if (found && fn_0378da88(object->slot) && fn_0378dacc(found + 8, object->slot)) {
        return true;
    }
    return false;
}

typedef unsigned char u8;

typedef int s32;

struct HandleSlot;

struct HandleTarget;

extern "C" bool fn_0378da58(const HandleSlot*, const HandleTarget*);

extern "C" u8 fn_02a33ebc(s32 owner_address, struct HandleTarget* target) {
    s32 result = 0;
    if ((target != 0) && (fn_0378da58((const HandleSlot*)(owner_address + 0x14), target) != 0)) {
        result = 1;
    }
    return result;
}

extern "C" void fn_02a34868(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02a34890(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02a348a4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02a34a68(BufferedSafeString* self, const SafeString* other) {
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

extern "C" unsigned data_1048657c;

extern "C" RuntimeTag data_104896f0;

extern "C" const RuntimeVTable data_10188488;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10188488; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104896f0;
    if (data_1048657c == 0) {
        data_1048657c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_02a34b3c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_02a34bf0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02a34c50(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
