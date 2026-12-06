#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03bbd2a4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bbd378(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03bbe538() { return 0; }

extern "C" int fn_03bbe540() { return 0; }

extern "C" void fn_03bbe548(void*) {}

extern "C" const float data_103cd3b4;

extern "C" const float data_103cd3b8;

extern "C" void fn_03bbe6cc(void* p, float v) {
    if (!(data_103cd3b4 > v) && !(v > data_103cd3b8))
        *(float*)((char*)p + 228) = v;
}

extern "C" void* fn_03bbe6f4(void* object) {
    char* value = *(char**)((char*)object + 60);
    return value ? (*(char**)(value + 16)) : value;
}

extern "C" void fn_03bbedc0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_03bbedd4(void* object) {
    unsigned value = *(unsigned*)((char*)object + 248);
    return (-value & ~value) >> 31;
}

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_03bbedf0() { return data_10549fec; }

extern "C" BufferedSafeString* fn_03bbeed8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03bbefac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bbf080(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_1048a8a4;

extern "C" RuntimeTag data_10494e50;

extern "C" const RuntimeVTable data_103cd2c4;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_103cd2c4; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10494e50;
    if (data_1048a8a4 == 0) {
        data_1048a8a4 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03bbf094(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

namespace {
struct Child;
struct ChildClass {
    char unknown_0[0x44];
    void (*visit)(Child*, int);
};
struct Child {
    char unknown_0[8];
    ChildClass* child_class;
};
struct Node {
    char unknown_0[8];
    Node* next;
    char unknown_c[4];
    Child* child;
};
struct FirstNodeVisitTarget {
    char unknown_0[0x40];
    Node* first;
};
} // namespace

extern "C" void fn_03bbf274(void* object, int value) {
    Child* child;
    Node* node;

    node = static_cast<FirstNodeVisitTarget*>(object)->first;
    if (node != 0) {
        do {
            child = node->child;
            child->child_class->visit(child, value);
            node = node->next;
        } while (node != 0);
    }
}

extern "C" unsigned fn_03bbf4e8(void* object) {
    unsigned value = *(unsigned*)((char*)object + 248);
    return (-value & ~value) >> 31;
}

extern "C" void fn_03bbf76c(void* p) { *((unsigned char*)p + 0) = 0; }

extern "C" void fn_03bbf7b8(void* p, unsigned v) {
    if (*((unsigned char*)p + 0))
        return;
    *(unsigned*)((char*)p + 4) = v;
    *((unsigned char*)p + 0) = 1;
}

extern "C" void fn_03bbfd64(void*);

extern "C" void fn_03bbfe30(void*);

extern "C" void fn_03bbfe98(void* object, void* arg) {
    int flag = *(unsigned char*)((char*)object + 4);
    if (flag != 0) {
        int value = 0;
        unsigned char* field = (unsigned char*)object + 4;
        fn_03bbfd64(object);
        fn_03bbfe30(object);
        *field = value;
    }
}

extern "C" void* fn_03bbffb8(void* context);

extern "C" bool fn_03bc0428(void* context) { return fn_03bbffb8(context) != 0; }

extern "C" unsigned char data_10598234[];

extern "C" void* fn_03bc1988() { return data_10598234; }
