#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03194614(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_031946e8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_10486548;

extern "C" RuntimeTag data_104927e4;

extern "C" const RuntimeVTable data_1028c2d0;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1028c2d0; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104927e4;
    if (data_10486548 == 0) {
        data_10486548 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_031949f0(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" const unsigned char data_10549dd0[];

extern "C" const void* fn_03194a34() { return data_10549dd0; }

extern "C" const float data_1028c2cc;

extern "C" float fn_03194a40(void* p) { return data_1028c2cc; }

extern "C" bool fn_03194a50(void* p) { return false; }

extern "C" bool fn_03194a58(void* p) { return true; }

extern "C" bool fn_03194a68(void* p) { return false; }

extern "C" const float data_1028c2c8;

extern "C" float fn_03194a70(void* p) { return data_1028c2c8; }

extern "C" float fn_03194a7c(void* p) { return data_1028c2c8; }

extern "C" float fn_03194a88(void* p) { return data_1028c2c8; }

extern "C" float fn_03194a94(void* p) { return data_1028c2c8; }

extern "C" float fn_03194aa0(void* p) { return data_1028c2c8; }

extern "C" float fn_03194aac(void* p) { return data_1028c2c8; }

extern "C" bool fn_03194ab8(void* p) { return true; }

extern "C" bool fn_03194b2c(void* p) { return false; }

extern "C" void fn_031925fc(void*, int);

extern "C" void fn_03195a10(void*);

namespace {
struct Owner {
    unsigned char unknown_0[0x1A0];
    void* child;
};
} // namespace

extern "C" void fn_03195a74(void* object) {
    Owner* self = (Owner*)object;
    void* child = self->child;
    if (child != 0) {
        fn_031925fc(child, 1);
        self->child = 0;
    }
    fn_03195a10(object);
}

extern "C" void fn_03196528(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

namespace {
struct ResourceReleaseTarget {
    char unknown_0[0x1B8];
    void* resource;
};
} // namespace

extern "C" void fn_031966b4(void* object) {
    ResourceReleaseTarget* self;
    void* resource;

    self = static_cast<ResourceReleaseTarget*>(object);
    resource = self->resource;
    if (resource != 0) {
        fn_031925fc(resource, 1);
        self->resource = 0;
    }
}

struct Opaque_031983b0 {
    unsigned char unknown_0[134];
    unsigned char value;
};

extern "C" unsigned int fn_031983b0(const Opaque_031983b0* object) {
    return ((static_cast<unsigned int>(object->value) >> 5) & 0x1u);
}

namespace {
struct InferredObject {
    unsigned char unknown_0[134];
    unsigned char value;
};
} // namespace

extern "C" unsigned int fn_031983bc(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 6) & 0x1u);
}

extern "C" unsigned char fn_03198594(char* self) {
    char* owner = *(char**)(self + 400);
    unsigned char* field;
    unsigned char result;
    if (owner) {
        field = (unsigned char*)(owner + 10);
        return *field;
    }
    result = 0;
    if (*(unsigned char*)(self + 136) == 2) {
        result = *(unsigned char*)(self + 330);
    }
    return result;
}

extern "C" int fn_03198f0c(void* object) {
    return (((*(unsigned*)(*(char**)((char*)object + 20) + 412)) >> 13) & 1) ^ 1;
}

extern "C" float data_1028c564;

extern "C" void fn_031992ec(void* object) {
    float value = data_1028c564;
    *(float*)((char*)object + 380) = value;
    *(float*)((char*)object + 384) = value;
}

extern "C" float fn_03199300(void* object) {
    return (*(float*)((char*)object + 384)) * (*(float*)((char*)object + 380));
}
