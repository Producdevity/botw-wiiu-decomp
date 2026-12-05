#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_032e1cec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03458474(void*);

extern "C" bool fn_03485c18(const void*);

extern "C" void fn_03485f68(void*);

namespace {
struct Entry {
    char padding_0[0x24];
    unsigned short flags;
};
struct Object {
    char padding_0[4];
    void* handle;
    Entry* entry;
};
} // namespace

extern "C" void fn_032e35d4(void* self, void* context) {
    void* target = ((Object*)self)->entry;
    if (target != 0) {
        Entry* entry = (Entry*)target;
        Object* object = (Object*)self;
        if (entry->flags & 1) {
            fn_03458474(entry);
        }
        if (fn_03485c18(object->handle) != 0) {
            void** slot = &object->handle;
            fn_03485f68(*slot);
        }
    }
}

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_034cc350(int);

extern "C" void fn_032e36f8(s32* object, s32 flags) {
    if (object != 0) {
        s32 handle = *object;
        if (handle != 0) {
            fn_034cc350(handle);
        }
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

struct HandleTarget;

struct HandleSlot;

extern "C" bool fn_0378da58(const HandleSlot* slot, const HandleTarget* target);

extern "C" bool fn_032e45cc(char* object, const HandleTarget* argument) {
    return fn_0378da58((const HandleSlot*)(object + 1376), argument);
}

extern "C" bool fn_032e50e0(char* object, const HandleTarget* argument) {
    return fn_0378da58((const HandleSlot*)(object + 1388), argument);
}

extern "C" void fn_032f08fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_032f0910(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_032f0964(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" void* fn_032f09b4(void* context) {
    if (!context)
        context = fn_0308e578(12);
    return context;
}

// Observed behavior: write three float components in observed order. Original type and symbol names
// are unknown.
extern "C" void fn_032f09e0(float* values, float x, float y, float z) {
    values[1] = y;
    values[2] = z;
    values[0] = x;
}

extern "C" void fn_032f0b60(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_032f0b74(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_032f0b88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_032f0c70(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_032f0d44(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_032f0e18(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_032f0f00(void* p) { return true; }

extern "C" void* fn_032f10dc(void* p) { return (char*)p + 4; }

extern "C" void* fn_032f1338(void* p) { return (char*)p + 4; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048688c, data_104868f0, data_102ab6c0, Token,
                            data_10485cd8, data_10485cdc, data_102ab6b0, Token, data_10485cd0,
                            data_10485cd4, data_102ab5d0);

extern "C" bool fn_032f152c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" BufferedSafeString* fn_032f18fc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_032f19d0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_032f1aa4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_032f1ac8(void* p) { return false; }

extern "C" const float data_102abaa4;

extern "C" float fn_032f1b0c(void* p) { return data_102abaa4; }

extern "C" bool fn_032f1b18(void* p) { return false; }

extern "C" bool fn_032f1b20(void* p) { return false; }

extern "C" bool fn_032f1b30(void* p) { return false; }

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_032f1c54(void* storage) {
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
