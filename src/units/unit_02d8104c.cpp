#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"

extern "C" unsigned char fn_02d7e164(void* p) { return *((unsigned char*)p + 2304); }

extern "C" void fn_02d81274(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02d81288(const SafeString* self, const SafeString* other) {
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

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_02d81370(void* memory, void* payload) {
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

extern "C" void* fn_02d81444(void* p) { return (char*)p + 60; }

namespace {
struct InferredTable {
    unsigned char unknown_0[576];
    unsigned count;
    char** entries;
};
struct InferredOwner {
    unsigned char unknown_0[120];
    InferredTable* table;
};
struct InferredObject {
    unsigned char unknown_0[924];
    InferredOwner* owner;
};
struct InferredResult {
    unsigned char unknown_0[1900];
    float value;
};
} // namespace

extern "C" float fn_02d8166c(void* context) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    InferredTable* table = object->owner->table;
    char** entry = table->entries;
    if (table->count > 21)
        entry += 21;
    return reinterpret_cast<const InferredResult*>(*entry)->value;
}
