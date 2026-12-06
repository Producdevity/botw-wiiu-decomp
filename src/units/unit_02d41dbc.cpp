#include "botw/proc_accessor.h"
#include "botw/runtime_tag_query.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02d318a0(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 0x20;
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 0x3c), 2);
        fn_0378da14(handle);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02d31914(void* p) { return true; }

extern "C" char* data_10463798;

extern "C" int fn_02d33190() { return ((*(unsigned*)(data_10463798 + 76)) >> 5) & 1; }

struct TableEntry {
    unsigned int words[2];
};

extern "C" TableEntry data_10523770[];

extern "C" TableEntry* fn_02d331b4(void* context, int index) { return &data_10523770[index]; }

extern "C" int fn_02d33c20() { return ((*(unsigned*)(data_10463798 + 76)) >> 4) & 1; }

extern "C" int fn_02d33c34() { return ((*(unsigned*)(data_10463798 + 80)) >> 2) & 1; }

extern "C" int fn_02d33c48() { return (*(int*)(data_10463798 + 80)) & 1; }

namespace {
struct Inner {
    char unknown_0[0x5C];
    int flags;
};
struct Handle {
    char unknown_0[0x6C];
    Inner* inner;
};
struct Object {
    char unknown_0[0xE8];
    void* const* vtable;
    char unknown_ec[0x7F4];
    unsigned int state;
};
} // namespace

extern "C" int fn_02d33c5c(void* object) {
    Object* self = (Object*)object;
    Inner* inner;

    if ((self->state >> 0x17U) & 1) {
        inner = ((Handle*)((void* (*)())self->vtable[529])())->inner;
        if (inner != 0) {
            return inner->flags & 1;
        }
    }
    return 0;
}

extern "C" void* fn_02c1974c(void* context, int index);

extern "C" void* fn_02d33da8(void* object, int value) { return fn_02c1974c(object, 0); }

extern "C" void fn_02de4280(int, int);

extern "C" void fn_02d353d4(void* object) { fn_02de4280(*(int*)((char*)object + 4760), 5); }

extern "C" int fn_02de42bc(void*, int);

extern "C" void fn_02d353e0(void* object) { fn_02de42bc(*(void**)((char*)object + 4760), 3); }

extern "C" void fn_02d353ec(void* object) { fn_02de42bc(*(void**)((char*)object + 4760), 0xf); }

extern "C" void fn_02d35a14(void* object) { fn_02de4280(*(int*)((char*)object + 4760), 0x23); }

extern "C" void fn_03079a24(int);

extern "C" void fn_02d35a28() { fn_03079a24(0); }

extern "C" void* fn_02c19904(void* context, int index);

extern "C" void* fn_02d35acc(void* context) { return fn_02c19904(context, 0); }

typedef int s32;

typedef unsigned int u32;

extern "C" int fn_024b3850(void*);

extern "C" s32 fn_02d36df4(void* object) {
    u32 kind = fn_024b3850(object);
    switch (kind) {
    case 3:
        return 2;
    case 4:
        return 1;
    default:
        return 0;
    }
}

using runtime_tag_query::Token;

extern "C" unsigned data_10485cd8;

extern "C" RuntimeTag data_10485cdc;

extern "C" const RuntimeVTable data_101e28d4;

typedef Token<&data_10485cd8, &data_10485cdc, &data_101e28d4> ProcType;

namespace {
struct Base;
typedef bool (*DerivedQuery)(const Base* object, const RuntimeTag* type);

struct Base {
    unsigned char unknown_0[232];
    const RuntimeVTable* vtable;
};

struct ProcHandle {
    unsigned char unknown_00[0x34];
    void* context;
    int index;
    unsigned char checked;
};
typedef char ProcHandleSize[sizeof(ProcHandle) == 0x40 ? 1 : -1];

inline bool is_proc(const Base* object) {
    const RuntimeTag* type = &ProcType::get();
    return object != 0 && reinterpret_cast<DerivedQuery>(
                              reinterpret_cast<void* const*>(object->vtable)[3])(object, type);
}
} // namespace

extern "C" ProcHandle* data_10463f38;

extern "C" void* fn_0378d87c(void* context);

extern "C" void* fn_0378d8dc(void* context, int index, unsigned char checked);

extern "C" void fn_030bb69c(void* state);

namespace {
struct ScopedLock {
    void* lock;
    ScopedLock(void* context) : lock(fn_0378d87c(context)) {}
    ~ScopedLock() {
        if (lock)
            fn_030bb69c(lock);
    }
};
} // namespace

extern "C" bool fn_02d41c94(ProcAccessor* accessor) {
    ProcHandle* handle = data_10463f38;
    if (!handle)
        return false;
    if (handle->index != -1) {
        ScopedLock lock(handle->context);
        Base* object =
            static_cast<Base*>(fn_0378d8dc(handle->context, handle->index, handle->checked));
        if (object) {
            Base* proc = is_proc(object) ? object : 0;
            fn_031f9dc0(accessor, proc);
        }
    } else {
        fn_031f9dc0(accessor, 0);
    }
    return accessor->proc != 0;
}

extern "C" void fn_02d427f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02d42b60(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02d42c34(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02d42d08(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02d42f7c(void* p) { return false; }

extern "C" bool fn_02d42f88(void* p) { return false; }

extern "C" bool fn_02d42f90(void* p) { return false; }

extern "C" bool fn_02d42fa0(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02d430a4(void* storage) {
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

extern "C" const float data_101e2f4c;

extern "C" float fn_02d43140(void* p) { return data_101e2f4c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10486320, data_10486324, data_101e2954, Pointer,
                            data_10486330, data_10486334, data_101e2924, Pointer, data_10485ce0,
                            data_10485ce4, data_101e28e4, Token, data_10485cd8, data_10485cdc,
                            data_101e28d4, Token, data_10485cd0, data_10485cd4, data_101e27e4);

extern "C" bool fn_02d4315c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" int fn_02d43384() { return 0; }

extern "C" int fn_02d43414() { return 0; }

extern "C" int fn_02d4341c() { return 0; }
