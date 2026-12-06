#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

struct ListLink {
    ListLink* next;
    ListLink* previous;
};

extern "C" void fn_0308e7e8(ListLink* predecessor, ListLink* link);

namespace {

struct OwnerView {
    unsigned char unknown_0[32];
    ListLink sentinel;
    unsigned count;
    unsigned linkOffset;
};

typedef char OwnerViewSize[sizeof(OwnerView) == 48 ? 1 : -1];

} // namespace

extern "C" void fn_03bc5db0(void* context, void* object) {
    OwnerView* owner = static_cast<OwnerView*>(context);
    __schedule_barrier();
    unsigned char* storage = static_cast<unsigned char*>(object);
    ListLink* link = reinterpret_cast<ListLink*>(storage + owner->linkOffset);
    fn_0308e7e8(&owner->sentinel, link);
    ++owner->count;
}

extern "C" void fn_03bc630c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03bc6320(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03bc63f4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bc64c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const float data_103cdb70;

extern "C" const float data_103cdb74;

extern "C" void fn_03bc6950(void* p, float v) {
    if (!(data_103cdb70 > v) && !(v > data_103cdb74))
        *(float*)((char*)p + 24) = v;
}

extern "C" bool fn_03bc6ee0(void* p) { return false; }

extern "C" bool fn_03bc6ee8(void* p) { return false; }

extern "C" bool fn_03bc6ef0(void* p) { return true; }

extern "C" bool fn_03bc6f18(void* p) { return false; }

extern "C" bool fn_03bc6f20(void* p) { return false; }

extern "C" bool fn_03bc6f28(void* p) { return true; }

extern "C" bool fn_03bc6f50(void* p) { return true; }

extern "C" bool fn_03bc6f58(void* p) { return true; }

extern "C" bool fn_03bc6f60(void* p) { return true; }

extern "C" bool fn_03bc6f88(void* p) { return false; }

extern "C" bool fn_03bc6f90(void* p) { return true; }

extern "C" bool fn_03bc6f98(void* p) { return true; }

extern "C" bool fn_03bc6fc0(void* p) { return false; }

extern "C" bool fn_03bc6fc8(void* p) { return false; }

extern "C" bool fn_03bc6fd0(void* p) { return false; }

extern "C" void fn_0308eacc(void*, int, void*, int);

extern "C" void fn_03bc7400(void*, void*, int);

namespace {
struct Buffer {
    int unknown_0;
    char data[1];
};
} // namespace

extern "C" void fn_03bc74a8(void* buffer, int* countPtr, int value) {
    int count = *countPtr;

    if (count <= 0) {
        count = 1;
    }
    fn_0308eacc(((Buffer*)buffer)->data, count, (void*)(value), 4);
    fn_03bc7400(buffer, countPtr, value);
}

extern "C" const float data_103cdef4;

extern "C" void fn_03bc7788(void* p, float v) {
    if (!(data_103cdef4 > v))
        *(float*)((char*)p + 16) = v;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void fn_03bc7afc(void*);

extern "C" unsigned char data_103cdf9c[];

namespace {
struct TableValueInitTarget {
    unsigned char* table;
    char unknown_4[0x18];
    int value_1c;
};
} // namespace

extern "C" void* fn_03bc7d0c(void* self) {
    if (self != 0 || (self = fn_0308e578(0x20)) != 0) {
        fn_03bc7afc(self);
        static_cast<TableValueInitTarget*>(self)->value_1c = 0;
        static_cast<TableValueInitTarget*>(self)->table = data_103cdf9c;
    }
    return self;
}

extern "C" bool fn_03bc7e9c(void* p) { return false; }

extern "C" bool fn_03bc7ea4(void* p) { return false; }

extern "C" unsigned fn_03bc7eb0(void* p) { return *(unsigned*)((char*)p + 24); }

extern "C" unsigned fn_03bc7eb8(void* p) { return *(unsigned*)((char*)p + 28); }

namespace {
struct Range {
    int min;
    int max;
};
} // namespace

extern "C" void fn_03bc83f4(void* range, int signedRange) {
    if (signedRange == 0) {
        static_cast<Range*>(range)->min = 0;
        static_cast<Range*>(range)->max = 0x7FFFFFFF;
        return;
    }
    static_cast<Range*>(range)->min = 0x80000000;
    static_cast<Range*>(range)->max = -1;
}

extern "C" void fn_03bc9f24(void* p) { *((unsigned char*)p + 5) = 0; }
