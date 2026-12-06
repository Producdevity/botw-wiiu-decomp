#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/heap_manager.h"
#include "botw/proc_accessor.h"

struct ListLink {
    ListLink* next;
    ListLink* previous;
};

extern "C" void fn_0308e7e8(ListLink* predecessor, ListLink* link);

namespace {

struct OwnerView {
    unsigned char unknown_0[436];
    ListLink sentinel;
    unsigned count;
    unsigned linkOffset;
};

typedef char OwnerViewSize[sizeof(OwnerView) == 452 ? 1 : -1];

} // namespace

extern "C" void fn_039f7540(void* context, void* object) {
    OwnerView* owner = static_cast<OwnerView*>(context);
    __schedule_barrier();
    unsigned char* storage = static_cast<unsigned char*>(object);
    ListLink* link = reinterpret_cast<ListLink*>(storage + owner->linkOffset);
    fn_0308e7e8(&owner->sentinel, link);
    ++owner->count;
}

extern "C" void fn_039f7604(void* context, void* object) {
    OwnerView* owner = static_cast<OwnerView*>(context);
    __schedule_barrier();
    unsigned char* storage = static_cast<unsigned char*>(object);
    ListLink* link = reinterpret_cast<ListLink*>(storage + owner->linkOffset);
    fn_0308e7e8(&owner->sentinel, link);
    ++owner->count;
}

extern "C" void fn_03a1bbd4(void*, int);

extern "C" void fn_039fa760(int value) { fn_03a1bbd4((void*)value, 11); }

extern "C" void fn_039fa9b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039fa9c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039fa9dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039fa9f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039faa04(void* object, unsigned flags) {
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

extern "C" void* fn_039faa18(void* memory, void* payload) {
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

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_039fad20(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039faf44(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039fb018(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_039fb02c(void* p) { return true; }

extern "C" bool fn_039fb038(void* p) { return true; }

extern "C" void fn_039fb060(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039fb6e0(void* p) { *(int*)((char*)p + 1432) = 0; }

extern "C" void fn_039fbb0c(void* object, int value, int index, int count) {
    *(int*)((char*)object + ((value << 2) & 0x3fc) + 6096) = index;
    *(int*)((char*)object + ((value << 2) & 0x3fc) + 6112) = count;
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_039fbb74(void* storage);

extern "C" const unsigned char data_1035582c[];

extern "C" void* data_1047e3f0;

extern "C" Disposer* data_1047e3f4;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1035582c;
    }
};
} // namespace

extern "C" void* fn_039fbea4(void* heap) {
    if (data_1047e3f0 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x6e88, heap, 8));
        data_1047e3f4 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_039fbb74(instance);
        }
        data_1047e3f0 = instance;
    }
    return data_1047e3f0;
}

extern "C" void fn_04348428(int, int, int, int);

extern "C" void fn_039fe164(int value, int index) { fn_04348428(0xcc, index, 0, 1); }

extern "C" void fn_039fe7a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039ffbec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_039ffc00(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039ffcd4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039ffda8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_039ffdbc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_039ffe90(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_039fff64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a00074() {}

extern "C" void fn_030dfefc(void* object, unsigned flags);

extern "C" void fn_03a00078(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" void fn_039854c4(void*);

extern "C" int fn_03a00168(void** slot) {
    void* object = *slot;

    if (object != 0) {
        fn_039854c4(object);
        *slot = 0;
    }
    return 1;
}

extern "C" void fn_03a001ac(ProcAccessor* accessor);

extern "C" void fn_03a0026c(ProcAccessor* accessor, unsigned flags) {
    if (accessor) {
        fn_03a001ac(accessor);
        if (flags & 1)
            fn_0308e6d0(accessor);
    }
}

typedef int s32;

namespace {
struct Table {
    unsigned char unknown_0[4];
    s32 count;
    unsigned char unknown_8[0xC];
    s32 entries;
    unsigned char unknown_18[0x54 - 0x18];
    unsigned char lock[4];
};
} // namespace

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" s32 fn_03a00830(void* object, s32 index) {
    s32 entry;
    void* lock;

    lock = ((Table*)object)->lock;
    fn_030bb668(lock);
    if ((index >= ((Table*)object)->count) || (index < 0)) {
        fn_030bb69c(lock);
        return 0;
    }
    entry = ((Table*)object)->entries + (index * 0xA8);
    fn_030bb69c(lock);
    return entry;
}

extern "C" const unsigned char data_1035638c[];

extern "C" void fn_03a03114(void* object, unsigned flags);

extern "C" void fn_03a01dbc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            data_1035638c;
        fn_03a03114(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_03a029d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a029e8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_03a02a20(void* p) { return (char*)p + 124; }

extern "C" int fn_03a02a38(void* object) { return (*(unsigned char*)((char*)object + 110)) & 1; }

extern "C" void fn_03a02a44(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_1035614c[];

extern "C" void fn_03a98038(void* object, unsigned flags);

extern "C" void fn_03a02a58(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_1035614c;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03a98038(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_03a02c2c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03a02e2c(void* p) { return true; }

extern "C" bool fn_03a02e34(void* p) { return true; }

extern "C" void* fn_03a02e78(void* p) { return (char*)p + 64; }

extern "C" const unsigned char data_1035626c[];

extern "C" void fn_039a43b0(void* object, unsigned flags);

extern "C" void fn_03a03114(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            data_1035626c;
        fn_039a43b0(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}
