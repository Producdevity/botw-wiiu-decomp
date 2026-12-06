#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0357e270(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0357e344(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_0357e3e0() { return 0; }

extern "C" void fn_0357ed68(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0357ed7c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0357ee50(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0357ef24(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0357ef38(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0357ef4c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0357f020(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0357f0f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0357f1f0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0357f2c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0357f3c0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0357f494(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0357f524(void*);

extern "C" void fn_03ba0058(void*);

extern "C" void fn_0357f588(void** slot) {
    void* owned;

    fn_0357f524(slot);
    owned = *slot;
    if (owned != 0) {
        fn_03ba0058(owned);
        *slot = 0;
    }
}

typedef int s32;

extern "C" int fn_0359ca44(void*, void*, void*, void*, void*);

extern "C" void fn_03b9f5f0(void*);

extern "C" void fn_0357f634(s32* outHandle, void* name, void* param, void* owner) {
    s32 handle;

    if (name != 0) {
        handle = fn_0359ca44(name, owner, 0, 0, param);
        *outHandle = handle;
        if (handle != 0) {
            fn_03b9f5f0((void*)handle);
        }
    }
}

extern "C" void fn_0357f68c(void*);

struct DependentNode;

extern "C" void fn_03b9f39c(DependentNode*);

extern "C" void fn_03b9f3f4(void*);

namespace {
struct Container {
    DependentNode* node;
    unsigned char unknown_4[8];
    s32 count;
};
} // namespace

extern "C" void fn_0357f758(void* object) {
    Container* container = (Container*)object;
    fn_0357f68c(object);
    if (container->count > 0) {
        DependentNode* node = container->node;
        if (node != 0) {
            fn_03b9f39c(node);
            fn_03b9f3f4(node);
        }
    }
}

extern "C" void fn_0357fecc(void*, void*);

namespace {
struct Binding {
    unsigned char unknown_0[0x64];
    void* owner;
    void* resource;
};
} // namespace

extern "C" void fn_035800bc(void* object) {
    void* resource;
    Binding* binding = (Binding*)object;

    if (binding->owner != 0) {
        resource = binding->resource;
        if (resource != 0) {
            fn_0357fecc(binding->owner, resource);
            binding->resource = 0;
        }
    }
}

extern "C" const unsigned char data_10263a00[];

namespace {
struct Entry {
    char unknown_0[0xC];
    unsigned int value_c;
};

struct EntryMatchGate {
    char unknown_0[4];
    unsigned char* flag_4;
    char unknown_8[0x48];
    unsigned char flag_50;
    char unknown_51[0xB];
    Entry* entry_5c;
    unsigned int value_60;
};
} // namespace

extern "C" int fn_03580908(void* self) {
    EntryMatchGate* object = static_cast<EntryMatchGate*>(self);
    if (((object->entry_5c != 0 && object->entry_5c->value_c == object->value_60) ||
         *object->flag_4 != *data_10263a00) ||
        object->flag_50 != 0) {
        return 1;
    }
    return 0;
}
