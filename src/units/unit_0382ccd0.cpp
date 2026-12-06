#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

extern "C" float data_103236b0;

extern "C" float data_10323d94;

extern "C" unsigned char data_1047c4b4;

extern "C" void fn_0382a054(void* self) {
    *(float*)((char*)self + 0x88) = data_103236b0;
    if (data_1047c4b4 == 0) {
        void* owner = *(void**)((char*)self + 4);
        if (owner != 0) {
            void* target = *(void**)((char*)owner + 0x3b0);
            if (target != 0 && *(signed char*)((char*)target + 0x25) == -1) {
                float value = *(float*)((char*)target + 0x28);
                if (value < data_10323d94)
                    *(float*)((char*)self + 0x88) = value;
            }
        }
    }
}

extern "C" void fn_03b9f3f4(void*);

extern "C" void fn_03b9f5f0(void*);

namespace {
struct Child {
    char unknown_0[0x50];
    unsigned char flags;
};
struct ChildFlagTarget {
    char unknown_0[0x40];
    Child* child;
};
} // namespace

extern "C" void fn_0382b88c(void* object) {
    Child* child = static_cast<ChildFlagTarget*>(object)->child;
    if (child != 0 && !((child->flags >> 1) & 1)) {
        void* target = child;
        fn_03b9f3f4(target);
        fn_03b9f5f0(static_cast<ChildFlagTarget*>(object)->child);
    }
}

extern "C" void fn_0382bebc(int, int, int);

extern "C" void fn_0382c6f4(int value, int index) { fn_0382bebc(value, index, 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_0382cc8c(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(12));
    if (context) {
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" void fn_0382d404(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_0382d418(void* memory, void* payload) {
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

extern "C" void fn_0382d55c(void* p, unsigned i) { *(unsigned*)((char*)p + 0) |= 1u << i; }

extern "C" void fn_0382d58c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0382d5a0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0382d674(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0382d75c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0382d770(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0382d844(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0382d918(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0382da9c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0382dab0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
