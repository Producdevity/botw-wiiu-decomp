#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

extern "C" unsigned data_10580e4c;

extern "C" float data_10580e50;

extern "C" float data_10580e54;

extern "C" unsigned data_10580e58;

extern "C" const float data_1032973c;

extern "C" const float data_10329740;

extern "C" void fn_0386c73c() {
    data_10580e4c = 0;
    data_10580e50 = data_1032973c;
    data_10580e54 = data_10329740;
    data_10580e58 = 0x8004efu;
}

extern "C" void fn_0386c77c(void* object, unsigned flags) {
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

extern "C" void* fn_0386c790(void* memory, void* payload) {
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

extern "C" bool fn_0386c99c(const SafeString* self, const SafeString* other) {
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

extern "C" unsigned fn_0386ca84(void* p) { return *(unsigned*)((char*)p + 904); }
