#include "botw/ptr_array.h"

extern "C" void fn_03448a5c(void* object, int value) {
    *(unsigned char*)(*(char**)((char*)object + 36) + 64) = value;
}

struct EnableTreeNode {
    unsigned char unknown_0[4];
    void* primary;
    unsigned char unknown_8[0xE4 - 8];
    unsigned short flags;
    unsigned char unknown_e6[0x228 - 0xE6];
    PtrArray children;
};
typedef char EnableTreeNodeSize[sizeof(EnableTreeNode) == 0x230 ? 1 : -1];

extern "C" void fn_0348d300(void* object, bool enable);

static inline void set_children_enabled(PtrArray* children, int first, bool enable) {
    for (int i = first; i < children->count; ++i) {
        void* child = *ptr_array_slot(children, i);
        if (child == 0)
            continue;
        fn_0348d300(*ptr_array_slot(children, i), enable);
    }
}

extern "C" void fn_03448a68(EnableTreeNode* node, bool enable) {
    fn_0348d300(node->primary, enable);
    if ((node->flags >> 13) & 1) {
        set_children_enabled(&node->children, 0, enable);
    }
}

extern "C" void fn_03448b38(void* object, float x) {
    *(float*)(*(char**)((char*)object + 44) + 8) = x;
}

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_04078480(void*, unsigned char);

extern "C" unsigned fn_0415a468(void*);

namespace {
struct OwnerModeTarget {
    unsigned char unknown_0[8];
    void* owner;
};
} // namespace

extern "C" void fn_03448be8(void* self, s32 enabled) {
    u8 mode;
    OwnerModeTarget* object = static_cast<OwnerModeTarget*>(self);

    mode = 1;
    if (enabled != 0) {
        mode = 2;
    }
    fn_04078480((void*)(fn_0415a468(object->owner) + 0xE0), mode);
}

extern "C" bool fn_03485c18(const void* object);

extern "C" bool fn_03449cb8(void* object) { return fn_03485c18(*(char**)((char*)object + 4)); }

namespace {
struct InferredInner {
    unsigned char unknown_0[96];
    unsigned int value;
};

struct InferredObject {
    unsigned char unknown_0[4];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned int fn_0344a280(const InferredObject* object) { return object->inner->value; }

extern "C" void fn_034874dc(void*);

extern "C" void fn_0344a28c(void* object) { fn_034874dc(*(void**)((char*)object + 4)); }

extern "C" unsigned int fn_03486c10(const void* raw);

extern "C" void fn_0344a294(void* object) { fn_03486c10(*(void**)((char*)object + 4)); }

extern "C" void fn_0344a29c(float* output, const float* input) {
    output[13] = input[0];
    output[14] = input[1];
    output[15] = input[2];
}

extern "C" void fn_0344a2b8(void* p, float v) { *(float*)((char*)p + 204) = v; }

extern "C" float fn_0344a2c0(void* p) { return *(float*)((char*)p + 48); }

extern "C" void fn_0344a2c8(void* p, float v) { *(float*)((char*)p + 208) = v; }

namespace {
struct TimedState {
    unsigned char unknown_000[224];
    float value;
    unsigned short flags;
};
} // namespace

extern "C" void fn_0344a37c(void* raw, float value) {
    TimedState* state = static_cast<TimedState*>(raw);
    state->value = value;
    state->flags |= 0x20;
}

extern "C" void fn_0344a390(float* values, float value) { values[53] = value; }

extern "C" void fn_0344a398(void* object, float x) {
    *(float*)(*(char**)((char*)object + 8) + 96) = x;
}

extern "C" void fn_0344a3a4(void* p, float v) { *(float*)((char*)p + 476) = v; }

extern "C" float fn_0344a3d0(void* p) { return *(float*)((char*)p + 256); }

extern "C" void fn_0344a3d8(void* p, float v) { *(float*)((char*)p + 260) = v; }

extern "C" float fn_0344a3e0(void* p) { return *(float*)((char*)p + 260); }

struct Opaque_0344a3e8 {
    unsigned char unknown_000[224];
    float value;
    unsigned short flags;
    unsigned char unknown_0e6[2];
    unsigned int options;
};

extern "C" void fn_0344a3e8(Opaque_0344a3e8* state, bool enable) {
    unsigned int options = state->options;
    if (enable)
        options |= 1;
    else
        options &= ~1;
    state->options = options;
    state->flags |= 0x20;
}

extern "C" void fn_0344a4e0(int);

extern "C" void fn_0344a508(int value) { fn_0344a4e0(value); }

struct Opaque_0344a50c {
    unsigned char unknown_0[230];
    unsigned short value;
};

extern "C" unsigned int fn_0344a50c(const Opaque_0344a50c* object) {
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

extern "C" void fn_03488aec(void* object, void* argument);

extern "C" void fn_0344a890(void* object, void* arg1) {
    fn_03488aec(*(void**)((char*)object + 4), arg1);
}

extern "C" void fn_0348ccc8(int);

extern "C" void fn_0344b764(void* object) { fn_0348ccc8(*(int*)((char*)object + 4)); }

struct BodyOwner;

extern "C" float fn_0348cd20(const BodyOwner* owner);

extern "C" float fn_0344b76c(void* object) {
    return fn_0348cd20(*(const BodyOwner**)((char*)object + 4));
}

extern "C" float fn_0344b78c(void* p) { return *(float*)((char*)p + 264); }

extern "C" const float data_102c7dac;

extern "C" void fn_0344b84c(void* p) {
    *(float*)((char*)p + 100) = data_102c7dac;
    *(float*)((char*)p + 104) = data_102c7dac;
    *(float*)((char*)p + 108) = data_102c7dac;
}

extern "C" void fn_0344ba40(void* object) {
    unsigned int flags = *(unsigned short*)((char*)object + 230);
    flags &= ~0x1000;
    *(unsigned short*)((char*)object + 230) = flags;
}

extern "C" void fn_0344ba78(float* output, const float* input) {
    output[31] = input[0];
    output[35] = input[1];
    output[39] = input[2];
}

namespace {
struct Context {
    unsigned char unknown_00[4];
    void* target;
};
} // namespace

extern "C" void fn_034878b0(void* target, const unsigned* mode);

extern "C" void fn_0344ba94(void* context, const unsigned* mode) {
    unsigned copy = *mode;
    fn_034878b0(static_cast<Context*>(context)->target, &copy);
}

extern "C" void fn_03487920(void* p);

extern "C" void fn_0344bac4(void* object) { fn_03487920(*(char**)((char*)object + 4)); }

extern "C" void fn_0348792c(void* target, const unsigned* mode);

extern "C" void fn_0344bacc(void* context, const unsigned* mode) {
    unsigned copy = *mode;
    fn_0348792c(static_cast<Context*>(context)->target, &copy);
}

extern "C" void fn_0348799c(void* object);

namespace {

struct Listener {
    void* const* vtable;
};

struct Notifier {
    unsigned char unknown_0[4];
    void* target;
    unsigned char unknown_8[0x200 - 8];
    Listener* listener;
};

typedef void (*NotifyFn)(Listener*, Notifier*);

} // namespace

// namespace

extern "C" void fn_0344bafc(void* object) {
    Notifier* self = static_cast<Notifier*>(object);
    fn_0348799c(self->target);
    Listener* listener = self->listener;
    if (listener) {
        reinterpret_cast<NotifyFn>(listener->vtable[3])(listener, self);
    }
}

struct Opaque_0344bf90 {
    unsigned char unknown_0[32];
    unsigned int value;
};

extern "C" unsigned int fn_0344bf90(const Opaque_0344bf90* object) { return object->value + 16u; }

extern "C" unsigned fn_0344c5c4(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_03488c2c(void*);

extern "C" void fn_0344c5cc(void* object) { fn_03488c2c(*(void**)((char*)object + 4)); }

extern "C" int fn_0344dda4(void* object) {
    return ((((*(unsigned*)((char*)object + 232)) >> 6) & 1) ^ 1) & 0xff;
}

extern "C" void fn_03488b8c(void* object, void* argument);

extern "C" void fn_0344e698(void* object, void* arg1) {
    fn_03488b8c(*(void**)((char*)object + 4), arg1);
}

struct Opaque_0344e73c {
    unsigned char unknown_0[4];
    unsigned int value;
};

extern "C" unsigned int fn_0344e73c(const Opaque_0344e73c* object) { return object->value + 112u; }

extern "C" void fn_03487098(void*, void*);

extern "C" void fn_0344e748(void* object, void* arg1) {
    fn_03487098(*(void**)((char*)object + 4), arg1);
}

extern "C" void fn_03486fe8(void*, void*);

extern "C" void fn_0344e768(void* object, void* arg1) {
    fn_03486fe8(*(void**)((char*)object + 4), arg1);
}

extern "C" void fn_0344e840(void* p, float v) { *(float*)((char*)p + 236) = v; }

extern "C" float fn_0344e848(void* p) { return *(float*)((char*)p + 236); }

extern "C" void* fn_0344e850(void* p) { return (char*)p + 240; }

extern "C" void fn_0344e858(float* output, const float* input) {
    output[60] = input[0];
    output[61] = input[1];
    output[62] = input[2];
}

extern "C" void fn_0344e874(void* object, float x) {
    *(float*)(*(char**)((char*)object + 40) + 20) = x;
}

extern "C" void fn_0348d0b0(void*);

extern "C" void fn_0344e9d8(void* object) { fn_0348d0b0(*(void**)((char*)object + 4)); }

extern "C" void fn_0348d1a8(int);

extern "C" void fn_0344eaa0(void* object) { fn_0348d1a8(*(int*)((char*)object + 4)); }

extern "C" void fn_0348d39c(int);

extern "C" void fn_0344eb68(void* object) { fn_0348d39c(*(int*)((char*)object + 4)); }

extern "C" void fn_0348e684(void*);

extern "C" void fn_0344ec40(void* object) { fn_0348e684(*(void**)((char*)object + 4)); }

extern "C" void fn_0348c390(void*);

extern "C" void fn_0344ec48(void* object) { fn_0348c390(*(void**)((char*)object + 4)); }

extern "C" void fn_03488c8c(void*);

extern "C" void fn_0344ec50(void* object) { fn_03488c8c(*(void**)((char*)object + 4)); }

extern "C" float fn_0344edb8(void* p) { return *(float*)((char*)p + 468); }

extern "C" bool fn_0344f15c(void* p) { return *(unsigned*)(*(char**)((char*)p + 32) + 8) == 1u; }

extern "C" void fn_0344a830(void*, int);

extern "C" void fn_0344f5c4(int value) { fn_0344a830((void*)value, 1); }

extern "C" void fn_0344f5cc(int value) { fn_0344a830((void*)value, 0); }

extern "C" void fn_0344f600(float* output, const float* input) {
    output[47] = input[0];
    output[48] = input[1];
    output[49] = input[2];
}

extern "C" void fn_0348f038(int);

extern "C" void fn_0344f61c(void* object) { fn_0348f038(*(int*)((char*)object + 4)); }

extern "C" void fn_0344fbf8(void* object) {
    int flags = *(unsigned short*)((char*)object + 230) | 0x3000;
    unsigned short* slot = (unsigned short*)((char*)object + 230);
    *slot = flags;
}

extern "C" float fn_0344fee8(void* p) { return data_102c7dac; }

extern "C" const float data_102c7db0;

extern "C" float fn_0344fef4(void* p) { return data_102c7db0; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03485a50(void*, void*);

extern "C" s32 data_102c7efc;

namespace {
struct Layout {
    char unknown_0[0x10];
    s32* vtable;
};
} // namespace

extern "C" void fn_0344ff3c(void* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_102c7efc;
        fn_03485a50(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned char fn_03453438(void* p) { return *((unsigned char*)p + 74); }

extern "C" void* fn_03453dc4(void* p) { return (char*)p + 84; }
