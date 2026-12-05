#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_033d428c(void* p) { return 4; }

extern "C" bool fn_033d42a4(void* p) { return (*(unsigned short*)((char*)p + 2456) >> 1) & 1; }

extern "C" void fn_033dc860(void*, void*) {}

extern "C" void fn_033de9ec(void* object, unsigned flags) {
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

extern "C" void* fn_033dea00(void* memory, void* payload) {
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

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb69c(void*);

extern "C" unsigned char data_102bcf20[];

extern "C" void fn_033debdc(void* self, int flags) {
    if (self != 0) {
        *(unsigned char**)((char*)self + 4) = data_102bcf20;
        void* base = *(void**)self;
        fn_030bb69c(base);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_033dec38(void* object, int value) {
    int* field = (int*)((char*)object + 0);
    int bits = *field & value;
    return bits != 0;
}

extern "C" void fn_033dedbc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033dedd0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" void fn_033def40(InferredObject* object) { object->value += 4u; }

extern "C" void fn_033def50(InferredObject* object) { object->value += 4u; }

extern "C" void fn_033def6c(InferredObject* object) { object->value += 4u; }

extern "C" void fn_033def88(InferredObject* object) { object->value += 4u; }

extern "C" void fn_033defa4(InferredObject* object) { object->value += 4u; }

extern "C" void fn_033defc0(InferredObject* object) { object->value += 4u; }

extern "C" void fn_033defdc(InferredObject* object) { object->value += 4u; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_033defec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_033df0c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_033dfd7c(void* p) { return -1; }

extern "C" void fn_033dfd84(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" bool fn_033dfe60(void* p) { return false; }

extern "C" unsigned char* fn_033dfef8(unsigned char* base, unsigned index) {
    if (index < 12) {
        return base + index * 180;
    }
    return base;
}

extern "C" BufferedSafeString* fn_033e00c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033e019c(BufferedSafeString* self, const SafeString* other) {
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

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain, Pointer, data_10492648, data_10493a78, data_102bd080,
                                    Pointer, data_1049264c, data_10493ae0, data_102bd140, Pointer,
                                    data_10486774, data_10493ad4, data_102bcf30);

extern "C" bool fn_033e0270(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_033e032c(void* p) { return true; }

extern "C" void* fn_033e0334(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 4;
    return base;
}

extern "C" void fn_033e0350(void*) {}

extern "C" void fn_033e0354(void*) {}

extern "C" void fn_033e0358(void*) {}

extern "C" void fn_033e035c(void*) {}

extern "C" void fn_033e0360(void*) {}

extern "C" unsigned fn_033e040c(void* p) { return *(unsigned*)((char*)p + 88); }

extern "C" unsigned fn_033e0428(void* p) { return *(unsigned*)((char*)p + 88); }

extern "C" unsigned fn_033e0444(void* p) { return *(unsigned*)((char*)p + 88); }

extern "C" unsigned fn_033e0460(void* p) { return *(unsigned*)((char*)p + 88); }

extern "C" unsigned fn_033e047c(void* p) { return *(unsigned*)((char*)p + 88); }

extern "C" const float data_1046f2e8;

extern "C" float fn_033e0498(void* p) { return data_1046f2e8; }
