#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_03a3ddf8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03a3def4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a3dfc8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03a3e0b0(BufferedSafeString* self, const SafeString* other) {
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

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_1035d86c;

namespace {
struct ValueTableInitTarget {
    s32* table;
    s32 value;
};
} // namespace

extern "C" void fn_03a3e184(void* memory, s32 value) {
    ValueTableInitTarget* object = static_cast<ValueTableInitTarget*>(memory);

    if (object != 0 ||
        (object = static_cast<ValueTableInitTarget*>(fn_0308e578(8U)), object != 0)) {
        object->value = value;
        object->table = &data_1035d86c;
    }
}

extern "C" void fn_03a3e1d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

struct SignedStateBytes {
    char unknown_0[0x95];
    signed char level;
    signed char mode;
};

extern "C" bool fn_03a3e4dc(const SignedStateBytes* state) {
    return state->mode == 0 && state->level <= 0;
}

struct OwnedList;

struct OwnedListNode;

extern "C" void fn_03c0e68c(OwnedList* list, OwnedListNode* node);

extern "C" void fn_03a3f360(void* object, void* other) {
    fn_03c0e68c((OwnedList*)((char*)object + 68), (OwnedListNode*)((char*)other + 36));
}

extern "C" void fn_03a3fd18(void* p) { *((unsigned char*)p + 157) = 1; }

extern "C" void fn_03a307b8(int);

extern "C" void fn_03a3fd94(void* object) { fn_03a307b8(*(int*)((char*)object + 24)); }

extern "C" void fn_03a40334(void* p, unsigned v) { *(unsigned*)((char*)p + 128) = v; }

extern "C" void fn_03a405f4(void* p) { *((unsigned char*)p + 158) = 0; }

extern "C" bool fn_03a40600(void* p) { return false; }

extern "C" void* fn_0308e5a0(unsigned int size, void* allocator, int alignment);

extern "C" void fn_03a2f540(void* object, void* owner);

extern "C" void fn_03a40628(void* p, void* allocator) {
    void* object = fn_0308e5a0(88, allocator, 4);
    if (object)
        fn_03a2f540(object, p);
}

extern "C" float fn_03a409c8(void* p) { return *(float*)(*(char**)((char*)p + 20) + 804); }

extern "C" BufferedSafeString* fn_03a41794(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a41868(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a4187c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a41890(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03a418e8(void* p) { return false; }

extern "C" bool fn_03a418f0(void* p) { return false; }

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_10549fec;

extern "C" int fn_03a418f8() {
    ((Action)data_10549fec.vtable[7])(&data_10549fec);
    return data_10549fec.value;
}

extern "C" const float data_1035dae8;

extern "C" float fn_03a4193c(void* p) { return data_1035dae8; }

extern "C" unsigned data_104866f8;

extern "C" RuntimeTag data_10486f78;

extern "C" const RuntimeVTable data_1035d968;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1035d968; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10486f78;
    if (data_104866f8 == 0) {
        data_104866f8 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03a41948(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" bool fn_03a41984(void* p) { return false; }

extern "C" int fn_03a4198c() { return 0; }

extern "C" int fn_03a41998(int value, int index) { return index; }

extern "C" void fn_03a419a8() {}

extern "C" bool fn_03a419ac(void* p) { return false; }

extern "C" bool fn_03a419b4(void* p) { return true; }

extern "C" void fn_03a419c4() {}

extern "C" bool fn_03a419fc(void* p) { return false; }

extern "C" bool fn_03a41a04(void* p) { return false; }

extern "C" bool fn_03a41a10(void* p) { return false; }

extern "C" BufferedSafeString* fn_03a421ac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a42280(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_03a42368(void* p) { return false; }
