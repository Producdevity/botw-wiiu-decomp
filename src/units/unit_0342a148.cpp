#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

typedef int s32;

extern "C" int fn_031a909c(void);

extern "C" int fn_031a927c(void);

extern "C" s32 fn_034274e0(void) {
    if ((fn_031a909c() != 0) && (fn_031a927c() == 0)) {
        return 1;
    }
    return 0;
}

extern "C" void fn_0342a188(void* object, unsigned flags) {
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

extern "C" void* fn_0342a19c(void* memory, void* payload) {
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

extern "C" const unsigned char data_10263a00[];

extern "C" void fn_0342a1ec(void* object) {
    *(unsigned char*)(*(char**)object) = *(unsigned char*)data_10263a00;
}

extern "C" void* fn_0342a200(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 4;
    return base;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb69c(void*);

extern "C" unsigned char data_102c3620[];

extern "C" void fn_0342a21c(void* self, int flags) {
    unsigned char* vtable = data_102c3620;
    if (self != 0) {
        *(unsigned char**)((char*)self + 4) = vtable;
        fn_030bb69c(*(void**)self);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_0342a288(void* object, int value) {
    unsigned short* field = (unsigned short*)object;
    unsigned short bits = (*field & value) != 0;
    return bits;
}

extern "C" unsigned char* fn_0342a2ac(unsigned char* base, unsigned index) {
    return index < 8 ? base + index : base;
}

extern "C" int fn_0342a2bc(int value, int index) {
    return (((unsigned)index) < 0x40) ? (value + index) : value;
}

extern "C" unsigned char* fn_0342a2cc(unsigned char* base, unsigned index) {
    if (index < 16) {
        return base + index * 4;
    }
    return base;
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0342a2fc(const unsigned* value) { return *value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0342a320(const unsigned* value) { return *value; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0342a410(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0342a4e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0342a580() {
    unsigned base = 0xA1B00000;
    return (void*)(base | 0xFA00);
}
