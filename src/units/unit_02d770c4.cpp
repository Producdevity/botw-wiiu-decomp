#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_0328d744(void*);

extern "C" void fn_037988ac(void*, void*);

extern "C" bool fn_0379b9c0(void*);

namespace {
struct BlockRegionTarget {
    char unknown_0[0x1D94];
    char block_1d94[0x6A4];
    char block_2438[0x74];
    char block_24ac[1];
};
} // namespace

extern "C" int fn_02d5b0d8(void* object) {
    fn_037988ac(object, static_cast<BlockRegionTarget*>(object)->block_2438);
    fn_037988ac(object, static_cast<BlockRegionTarget*>(object)->block_24ac);
    fn_0379b9c0(object);
    fn_0328d744(static_cast<BlockRegionTarget*>(object)->block_1d94);
    return 1;
}

typedef float f32;

extern "C" void fn_02a2ca70(void*);

extern "C" int fn_03089a30(void);

extern "C" char* data_10463798;

extern "C" f32 data_101e5360;

extern "C" void* data_1046380c;

extern "C" void fn_02d5b128(void) {
    if (fn_03089a30() != 0) {
        fn_02a2ca70(data_10463798);
        if ((void*)data_1046380c != 0) {
            (*(f32*)((char*)(data_1046380c) + (0x24))) = (f32)data_101e5360;
        }
    }
}

extern "C" void fn_02d5b214(int a0, int a1, int a2) {}

typedef int s32;

extern "C" int fn_02d33cbc(void);

extern "C" int fn_02e17544(void*);

extern "C" s32 fn_02d628f4(void) {
    if (fn_02d33cbc() != 0) {
        return 0;
    }
    return fn_02e17544(0);
}

extern "C" void fn_0344ae90(void*, void*);

extern "C" void* fn_037966a8(void*);

extern "C" const unsigned char data_10549dd0[];

namespace {
struct Owner {
    char unknown_0[0x1AE4];
    f32 scaleX;
    f32 scaleY;
};
} // namespace

extern "C" void fn_02d69d08(void* owner) {
    Owner* self = (Owner*)owner;

    self->scaleX = data_101e5360;
    self->scaleY = data_101e5360;
    void* target = fn_037966a8(owner);
    if (target != 0) {
        fn_0344ae90(target, (void*)data_10549dd0);
    }
}

extern "C" int fn_02de33e8(void*, void*);

extern "C" void* data_104640d8;

extern "C" s32 fn_02d6e288(void) {
    struct {
        s32 f8;
    } sp;

    if ((void*)data_104640d8 != 0) {
        sp.f8 = 1;
        if (fn_02de33e8(data_104640d8, &sp.f8) == 0) {
            return 1;
        }
    }
    return 0;
}

namespace {
struct State {
    unsigned char unknown_0[24];
    unsigned flags;
};
} // namespace

extern "C" void* fn_02d35acc(void* context);

extern "C" bool fn_02d6e51c(void* context) {
    const State* state = static_cast<const State*>(fn_02d35acc(context));
    return (state->flags >> 1) & 1u;
}

extern "C" float data_101e4240;

extern "C" float fn_02d6e63c(float x) { return x * data_101e4240; }

extern "C" unsigned int fn_02d8f970(void* context);

extern "C" unsigned int fn_02d72c90(void* context) { return fn_02d8f970(context) ^ 1u; }

extern "C" void fn_02d7377c(void* p, float v) { *(float*)((char*)p + 6652) = v; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02d77fac(void* context) {
    if (!context)
        context = fn_0308e578(48);
    return context;
}

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_02d77fd8(void* memory, void* payload) {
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

extern "C" void fn_02d78028(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int data_1031c9f4;

extern "C" int fn_02d780ec(int value) { return value & data_1031c9f4; }

// Observed behavior: write one float to two adjacent elements. Original type and symbol names are
// unknown.
extern "C" void fn_02d784bc(float* values, float value) {
    values[0] = value;
    values[1] = value;
}

extern "C" void fn_02d784c8(float* values, float value) { values[2] = value; }

extern "C" bool fn_02d78670(const SafeString* self, const SafeString* other) {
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

extern "C" void* fn_02d78888(void* p) { return (char*)p + 60; }

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_030bb668(void*);

extern "C" void** fn_02d78a10(void** object, void* target) {
    void** self = object;
    if (self != 0 || (self = (void**)fn_0308e578(4U), self != 0)) {
        *self = target;
        fn_030bb668(target);
    }
    return self;
}

extern "C" void fn_02d78a68(void* p, unsigned i) { *(unsigned*)((char*)p + 0) |= 1u << i; }

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_02d78a80(const InferredObject* object) { return object->value + 60u; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb69c(void*);

static void destroy(void** object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_030bb69c(*object);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_02d78a8c(void** object, unsigned flags) { destroy(object, flags); }

typedef void (*Fn)(void*);

extern "C" unsigned fn_02d78b30(void* p) {
    void* const* vt = *(void* const**)((char*)p + 4);
    ((Fn)vt[7])(p);
    return *(unsigned*)((char*)p + 0);
}

extern "C" void fn_02d78fa8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02d78fbc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02d78fd0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02d79194(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02d79268(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02d79350(BufferedSafeString* self, const SafeString* other) {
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

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_02d79448() { return data_10549fec; }

extern "C" void* fn_02d79454() { return data_10549fec; }

extern "C" bool fn_02d79470(void* p) { return false; }

extern "C" bool fn_02d7947c(void* p) { return false; }

extern "C" bool fn_02d79484(void* p) { return false; }

extern "C" void* fn_02d799b8(void* p) { return (char*)p + 16; }

extern "C" void fn_02d7a668(int a0) {}

extern "C" void fn_02d7a66c(int a0) {}

extern "C" unsigned fn_02d7a670(void* p) { return *(unsigned*)((char*)p + 4896); }
