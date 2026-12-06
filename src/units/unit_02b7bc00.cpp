#include "botw/runtime_tag_query.h"
#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

namespace {
struct InferredObject {
    unsigned char unknown_0[640];
    float value;
};
} // namespace

extern "C" int fn_02b61ed4(const void* firstContext, const void* secondContext) {
    const InferredObject* first = static_cast<const InferredObject*>(firstContext);
    const InferredObject* second = static_cast<const InferredObject*>(secondContext);
    float left = first->value;
    float right = second->value;
    if (left > right)
        return -1;
    return left < right;
}

using runtime_tag_query::Token;

extern "C" unsigned data_10486254;

extern "C" RuntimeTag data_10486510;

extern "C" const RuntimeVTable data_101afef8;

typedef Token<&data_10486254, &data_10486510, &data_101afef8> DerivedType;

namespace {
struct Base;
typedef bool (*DerivedQuery)(const Base* object, const RuntimeTag* type);

struct Base {
    unsigned char unknown_0[28];
    void* const* vtable;
};

struct Owner;
typedef Base* (*ComponentGetter)(Owner* owner);

struct Owner {
    unsigned char unknown_0[232];
    void* const* vtable;
};

inline bool is_derived_from(const Base* object) {
    const RuntimeTag* type = &DerivedType::get();
    return object != 0 && reinterpret_cast<DerivedQuery>(object->vtable[3])(object, type);
}
} // namespace

extern "C" void* fn_02b62bc8(void* raw) {
    Owner* owner = static_cast<Owner*>(raw);
    Base* object = reinterpret_cast<ComponentGetter>(owner->vtable[255])(owner);
    Base* result = is_derived_from(object) ? object : 0;
    return result;
}

extern "C" void fn_0339bd70(void* context);

extern "C" void fn_02c1a924(void* context);

extern "C" void fn_02b62e04(void* context) {
    __schedule_barrier();
    fn_0339bd70(context);
    fn_02c1a924(context);
}

extern "C" float data_101afd00;

extern "C" float fn_02b68620(void* self) {
    char** owner = (char**)((char*)self + 0xE8);
    char* (**method)(void) = (char* (**)(void))(*owner + 0x16C);
    char* target = (*method)();
    if (target != 0) {
        return *(float*)(target + 0x25C) * *(float*)(target + 0x260);
    }
    return data_101afd00;
}

namespace {}

extern "C" bool fn_02b6c8ec(int value) { return value == 9 || value == 10 || value == 14; }

extern "C" int fn_0339488c(void*, void*);

extern "C" int fn_02b71a30(void* object) { return fn_0339488c(object, (void*)0xF3A5F416); }

extern "C" int fn_02b71a3c(void* object) { return fn_0339488c(object, (void*)0xFFB4932F); }

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_02e17644(void*);

extern "C" int fn_02e17654(void*);

extern "C" u8 fn_02b71a48(void) {
    s32 result = 0;
    if ((fn_02e17644(0) != 0) && (fn_02e17654(0) == 0)) {
        result = 1;
    }
    return result;
}

extern "C" int fn_03394870(int, int);

extern "C" int fn_02b71eb0(int hash, void* other) {
    if ((fn_03394870(hash, -0x268A10F2) != 0 && fn_0339488c(other, (void*)0xD975EF0E) != 0) ||
        (fn_03394870(hash, 0x1C516745) != 0 && fn_0339488c(other, (void*)0x1C516745) != 0)) {
        return 1;
    }
    return 0;
}

extern "C" bool fn_02b7270c(int value) { return value == 25 || value == 26; }

extern "C" int fn_02b738b0(void* object) {
    return *(int*)(*(char**)(*(char**)((char*)object + 924) + 144) + 852);
}

extern "C" void fn_02b74e68(void* p) {
    if (p)
        *(unsigned*)((char*)p + 24) = 65533;
}

namespace {
struct Object {
    unsigned char unknown_0[24];
    unsigned state;
};
} // namespace

extern "C" void fn_02b74e80(Object* object) {
    if (object)
        object->state = 21;
}

extern "C" void fn_02b74e94(Object* object) {
    if (object)
        object->state = 8;
}

extern "C" void fn_02b74ea8(Object* object) {
    if (object)
        object->state = 5;
}

extern "C" void fn_02b74ebc(Object* object) {
    if (object)
        object->state = 1;
}

extern "C" void fn_02b74ed0(void* p) {
    if (p)
        *(unsigned*)((char*)p + 24) = 65535;
}

extern "C" void fn_02b74f38(void* object) {
    if (object) {
        *(unsigned short*)((char*)object + 20) = 0x10;
    }
}

extern "C" void fn_02b7513c(void*, void*);

extern "C" void* fn_02c19614(void*);

extern "C" void fn_0344a064(void);

extern "C" void* fn_037966a8(void*);

extern "C" void fn_02b7514c(void* object) {
    fn_02b7513c(object, fn_02c19614(object));
    if (fn_037966a8(object) != 0) {
        fn_0344a064();
    }
}

namespace {
struct Entry {
    char unknown_0[0x50];
    int index;
};
} // namespace

extern "C" void* fn_02b62bc8(void*);

extern "C" void* fn_02c1974c(void*, int);

extern "C" int fn_02c19788(void*);

extern "C" void* fn_02b75304(void* object) {
    Entry* entry = (Entry*)fn_02b62bc8(object);
    if (entry != 0) {
        int index = entry->index;
        if (index >= 0) {
            return fn_02c1974c(object, index);
        }
    }
    void* result = 0;
    if (fn_02c19788(object) != 0) {
        result = fn_02c1974c(object, 0);
    }
    return result;
}

extern "C" void fn_02e17f58(void*, void*);

extern "C" void fn_02e17fb8(void*, void*);

extern "C" void fn_03074240(int);

extern "C" void fn_02b76570(void* object) {
    fn_03074240(1);
    fn_02e17f58(object, 0);
    fn_02e17fb8(object, 0);
}

extern "C" void fn_02b7661c(void*, void*);

extern "C" void fn_02b769c4(void*, void*);

extern "C" void fn_02b77260(void* object, void* other) {
    fn_02b7661c(0, object);
    fn_02b769c4(object, other);
}

extern "C" unsigned char fn_02b62164(void* context);

extern "C" bool fn_02b78530(void* context) { return fn_02b62164(context) == 0; }

extern "C" unsigned char fn_02b621e4(void* context);

extern "C" bool fn_02b78558(void* context) { return fn_02b621e4(context) == 0; }

extern "C" int fn_03072538(void*, void*);

extern "C" int fn_03072870(void);

extern "C" int fn_02b7865c(void* object, void* other) {
    if (fn_03072538(object, other) == 0 && fn_03072870() != 0) {
        return 0;
    }
    return 1;
}

extern "C" void fn_02b7c84c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02b7c860(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02b7c874(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02b7c888(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02b7c8b0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02b7ca74(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02b7cc1c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02b7ccf0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02b7cd04(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02b7cdd8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02b7cec0(void* storage) {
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

extern "C" unsigned char data_101b0094[];

extern "C" void* fn_02b7cf48() { return data_101b0094; }
