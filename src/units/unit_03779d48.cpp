#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_03776fa4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03776fc0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03777094(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03777168(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_037771e8(void* p) { return true; }

extern "C" void fn_03777218(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03777230(void* p) { return true; }

extern "C" bool fn_0377723c(void* p) { return true; }

extern "C" void fn_03777264(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03777278(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0377734c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03777420(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" void fn_03779d8c(InferredObject* object) { object->value += 164u; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03779d9c(const unsigned* value) { return *value; }

extern "C" void fn_03779da4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03779db8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03779f64(const unsigned* value) { return *value; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_0377a040(void* memory, void* payload) {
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

extern "C" void fn_0377a090(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0377a21c(const InferredObject* object) { return object->value != 0; }

extern "C" void fn_0377a22c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0377a460(const InferredObject* object) { return object->value != 0; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0377a470(const unsigned* value) { return *value; }

extern "C" void fn_0377a568(InferredObject* object) { object->value += 20u; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0377a578(const unsigned* value) { return *value; }

extern "C" void fn_0377a6dc(InferredObject* object) { object->value += 84u; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0377a6ec(const unsigned* value) { return *value; }

extern "C" void* fn_0377a758(void* object, void* other) {
    *(float*)((char*)object + 12) = *(float*)other;
    return (char*)object + 12;
}
