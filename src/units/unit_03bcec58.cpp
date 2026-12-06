#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"
#include "botw/heap_manager.h"

extern "C" void fn_03bca788(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03bca878(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03bca94c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bcaa20(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

struct ListLink;

extern "C" void fn_0308e7e8(ListLink*, ListLink*);

extern "C" void fn_03bcb110(void*);

namespace {
struct List {
    char unknown_0[0x1C];
    char link[1];
    char unknown_1d[0x7];
    int count;
    int link_offset;
};
} // namespace

extern "C" void fn_03bcb1f0(void* list, int item) {
    List* view = (List*)list;
    if (item != 0) {
        fn_0308e7e8((ListLink*)view->link, (ListLink*)(item + view->link_offset));
        view->count = view->count + 1;
        fn_03bcb110(list);
    }
}

struct ListLink {
    ListLink* next;
    ListLink* previous;
};

extern "C" void fn_0308e7e8(ListLink* predecessor, ListLink* link);

namespace {

struct OwnerView {
    unsigned char unknown_0[8];
    ListLink sentinel;
    unsigned count;
    unsigned linkOffset;
};

typedef char OwnerViewSize[sizeof(OwnerView) == 24 ? 1 : -1];

} // namespace

extern "C" void fn_03bcb2e8(void* context, void* object) {
    OwnerView* owner = static_cast<OwnerView*>(context);
    if (!object)
        return;
    unsigned char* storage = static_cast<unsigned char*>(object);
    ListLink* link = reinterpret_cast<ListLink*>(storage + owner->linkOffset);
    fn_0308e7e8(&owner->sentinel, link);
    ++owner->count;
}

namespace {
struct OffsetLinkTarget {
    char unknown_0[0x24];
    int count;
    int offset;
};
} // namespace

extern "C" void fn_0308e808(ListLink*);

extern "C" void fn_03bcbee8(void* object, int base) {
    OffsetLinkTarget* view = static_cast<OffsetLinkTarget*>(object);
    fn_0308e808((ListLink*)(base + view->offset));
    view->count--;
    fn_03bcb110(object);
}

extern "C" void fn_03bcbe70(void*);

extern "C" void fn_03bcbf30(void*);

extern "C" void fn_03bcc008(void*);

extern "C" void fn_03bcc0e0(void*);

extern "C" void fn_03bcc170(void* object) {
    fn_03bcbe70(object);
    fn_03bcbf30(object);
    fn_03bcc008(object);
    fn_03bcc0e0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain, Pointer, data_104974b4, data_104974b8, data_103ce758,
                                    Pointer, data_10485ef8, data_10491370, data_103ce580, Pointer,
                                    data_10485ef4, data_10491324, data_103ce290);

extern "C" bool fn_03bcf328(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" BufferedSafeString* fn_03bcf6cc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bcf7a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03bcf7b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03bcf7c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03bcf89c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bcf970(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03bcfa6c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bcfb40(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_103ce934[];

extern "C" unsigned char data_103ce94c[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03bd0744(void*);

extern "C" void fn_03bd1140(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        {
            const void* const table = data_103ce934;
            (*(const void**)((char*)object + 8)) = table;
        }
        {
            const void* const table2 = data_103ce94c;
            (*(const void**)((char*)object + 56)) = table2;
        }
        fn_03bd0744(object);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_03bd1508(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03bd15f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03bd16cc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bd17a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03bd1870(void* p, float* q) {
    if (q) {
        q[0] = *(float*)((char*)p + 12);
        q[1] = *(float*)((char*)p + 28);
        q[2] = *(float*)((char*)p + 44);
    }
}

extern "C" void fn_03bd1a9c(void* context);

extern "C" void fn_03bd1b30(void* context);

extern "C" void fn_03bd1b70(void* context) {
    __schedule_barrier();
    fn_03bd1a9c(context);
    fn_03bd1b30(context);
}

extern "C" void fn_03bd19a0(void* context);

extern "C" void fn_03bd1ba4(void* context) {
    __schedule_barrier();
    fn_03bd19a0(context);
    fn_03bd1b30(context);
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03bd1bec(void* storage);

extern "C" const unsigned char data_103cea30[];

extern "C" void* data_1047f0bc;

extern "C" Disposer* data_1047f0c0;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_103cea30;
    }
};
} // namespace

extern "C" void* fn_03bd1c9c(void* heap) {
    if (data_1047f0bc == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x68, heap, 4));
        data_1047f0c0 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03bd1bec(instance);
        }
        data_1047f0bc = instance;
    }
    return data_1047f0bc;
}
