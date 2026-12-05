#include "botw/heap_manager.h"
#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03a04fdc(void* storage) {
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

extern "C" void fn_03ac4e2c(void*, void*);

extern "C" void* data_1047eb9c;

namespace {
struct Object {
    char padding_0[0x5B8];
    void* resource;
};
} // namespace

extern "C" void fn_03a05198(void* object) {
    Object* self;
    void* resource;

    self = (Object*)object;
    resource = self->resource;
    if (resource != 0) {
        fn_03ac4e2c(data_1047eb9c, resource);
        self->resource = 0;
    }
}

namespace {
struct Owner {
    char padding_0[0x5B0];
    void* resource;
};
} // namespace

extern "C" void fn_03a05230(void* owner) {
    Owner* self = (Owner*)owner;
    void* resource = self->resource;

    if (resource != 0) {
        fn_03ac4e2c(data_1047eb9c, resource);
        self->resource = 0;
    }
}

namespace {
struct InferredObject {
    unsigned char padding_0[1272];
    unsigned int value;
};
} // namespace

extern "C" bool fn_03a080a0(const InferredObject* object) { return object->value != 0; }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03a09168(void* storage);

extern "C" const unsigned char data_10356cd0[];

extern "C" void* data_1047e400;

extern "C" Disposer* data_1047e404;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_10356cd0;
    }
};
} // namespace

extern "C" void* fn_03a092c4(void* heap) {
    if (data_1047e400 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x1484, heap, 4));
        data_1047e404 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03a09168(instance);
        }
        data_1047e400 = instance;
    }
    return data_1047e400;
}

extern "C" void fn_03a093e4(void* object, int value) {
    if (((unsigned)(*(unsigned*)((char*)object + 20))) != value) {
        *(int*)((char*)object + 20) = value;
    }
}

extern "C" void fn_03a09470(void* p, unsigned v) { *(unsigned*)((char*)p + 5176) = v; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void*, unsigned);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_030bb614((char*)object + 0x1440, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_03a09478(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_03a094cc(void* p) { *(int*)((char*)p + 20) = 0; }

extern "C" void fn_03a09928(void*, void*, void*, void*, void*, void*) {}

extern "C" void fn_03a09a88(void*) {}

extern "C" void fn_03a09a8c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03a09aa0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a09b74(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a09c48(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a0a598(void* p, unsigned v) { *(unsigned*)((char*)p + 60) = v; }

extern "C" void fn_03a0d65c(void* object, int value, int index) {
    *(int*)((char*)object + 40) = value;
    *(int*)((char*)object + 44) = index;
}

typedef int s32;

extern "C" void fn_03a75b14(void*, unsigned);

extern "C" void fn_03a774c4(void*, unsigned);

extern "C" void fn_03a0e5d8(void* object, s32 flags) {
    if (object != 0) {
        fn_03a75b14((char*)object + 0x158, 2U);
        fn_03a774c4(object, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" const unsigned char data_103578b0[];

extern "C" void fn_03a0fa50(void* object, unsigned flags);

extern "C" void fn_03a0e684(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_103578b0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03a0fa50(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_03a0f2fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a0f310(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_03a0f348(void* p) { return (char*)p + 124; }

extern "C" int fn_03a0f360(void* object) { return (*(unsigned char*)((char*)object + 110)) & 1; }

extern "C" void fn_03a0f36c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_10357670[];

extern "C" void fn_03a980e4(void* object, unsigned flags);

extern "C" void fn_03a0f380(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_10357670;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03a980e4(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_03a0f554(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a0f754(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03a0f768(void* p) { return true; }

extern "C" bool fn_03a0f770(void* p) { return true; }

extern "C" void* fn_03a0f7b4(void* p) { return (char*)p + 64; }

extern "C" const unsigned char data_10357790[];

extern "C" void fn_039a43b0(void* object, unsigned flags);

extern "C" void fn_03a0fa50(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            data_10357790;
        fn_039a43b0(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}
