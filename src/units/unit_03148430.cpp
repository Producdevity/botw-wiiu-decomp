#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03141b58(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03141c2c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0385b3c4(int);

extern "C" void fn_03142404(void* object) { fn_0385b3c4(*(int*)((char*)object + 144)); }

namespace {
struct InferredInner {
    unsigned char unknown_0[12];
    unsigned int value;
};

struct InferredObject {
    unsigned char unknown_0[144];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned int fn_031438c0(const InferredObject* object) { return object->inner->value; }

extern "C" void fn_031438cc(void* object, int value) {
    *(int*)(*(char**)((char*)object + 144) + 12) = value;
}

extern "C" void fn_03143820(int);

extern "C" void fn_03147c68(int value) { fn_03143820(value); }

extern "C" void fn_03147c7c(void* p) { *(int*)((char*)p + 140) = 0; }

extern "C" unsigned data_1054b374;

extern "C" float data_1054b378;

extern "C" float data_1054b37c;

extern "C" unsigned data_1054b380;

extern "C" const float data_102862e8;

extern "C" const float data_102862ec;

extern "C" void fn_03148430() {
    data_1054b374 = 0;
    data_1054b378 = data_102862e8;
    data_1054b37c = data_102862ec;
    data_1054b380 = 0x8004efu;
}

extern "C" void fn_03148470(void* object, unsigned flags) {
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

extern "C" void* fn_03148484(void* memory, void* payload) {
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

extern "C" bool fn_03148690(const SafeString* self, const SafeString* other) {
    safe_string_assure_termination(self);
    if (safe_string_cstr(self) == safe_string_cstr(other))
        return true;
    for (int i = 0; i <= 0x80000; i++) {
        if (self->string[i] != other->string[i])
            return false;
        if (self->string[i] == (char)data_10263a00[0])
            return true;
    }
    return false;
}

extern "C" void fn_03148818(void* p) { *((unsigned char*)p + 0) = 0; }

namespace {
struct ZeroedWord {
    unsigned value;
};
} // namespace

extern "C" void* fn_0314883c(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

extern "C" void fn_03148878(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0314888c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
