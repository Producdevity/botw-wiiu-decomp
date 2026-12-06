#include "botw/ghs_intrinsics.h"
#include "botw/proc_accessor.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

typedef unsigned int u32;

extern "C" void fn_0313d928(void*, void*, void*);

namespace {
struct ChildOwnerTarget {
    char unknown_0[0x28];
    void* child;
};
} // namespace

extern "C" void fn_031374a8(void* object, u32 flags) {
    ChildOwnerTarget* self;
    void* child;

    self = static_cast<ChildOwnerTarget*>(object);
    child = self->child;
    if (child != 0) {
        fn_0313d928(child, object, (void*)flags);
        self->child = 0;
    }
}

extern "C" void fn_031374a8(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_031374f0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_031374a8(object, 1);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_03138188(float* output, const float* input) {
    output[14] = input[0];
    output[15] = input[1];
    output[16] = input[2];
}

extern "C" void fn_03138318(unsigned char* p) {
    unsigned char v = p[9];
    if (v)
        p[9] = v - 1;
}

extern "C" void* fn_03138418(void* owner, bool flag);

extern "C" bool fn_03138570(void* owner, ProcAccessor* accessor) {
    void* proc = fn_03138418(owner, true);
    return fn_031f9dc0(accessor, proc);
}

extern "C" void fn_031387bc(void* p, unsigned v) { *(unsigned*)((char*)p + 36) = v; }

typedef int s32;

extern "C" void* fn_0308e5a0(unsigned, void*, int);

extern "C" int fn_0313d09c(void);

extern "C" s32 fn_031387c4(void* owner, void* heap) {
    ChildOwnerTarget* object = static_cast<ChildOwnerTarget*>(owner);
    void* child;

    child = fn_0308e5a0(0x38U, heap, 4);
    if (child != 0) {
        child = (void*)fn_0313d09c();
    }
    object->child = child;
    return child != 0;
}

extern "C" bool fn_0313a8d8(void* object) { return (*(unsigned char*)((char*)object + 10)) == 0; }

extern "C" void fn_0313c6b8(void* object, unsigned flags) {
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

extern "C" void* fn_0313c718(void* memory, void* payload) {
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

extern "C" void* fn_0313c924(void* context) {
    if (!context)
        context = fn_0308e578(12);
    return context;
}

extern "C" void fn_0313c950(float* output, const float* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
}

extern "C" float fn_0313c96c(float* a, float* b) {
    float dz = a[2] - b[2];
    float dx = a[0] - b[0];
    return dx * dx + dz * dz;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0313c9c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0313ca9c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char* fn_0313cca0(unsigned char* base, unsigned index) {
    if (index < 2) {
        return base + index * 4;
    }
    return base;
}

namespace {
struct Record {
    unsigned char unknown_0[12];
};
} // namespace

extern "C" Record* fn_0313ccb4(Record* records, unsigned index) {
    if (index >= 2u)
        return records;
    return records + index;
}
