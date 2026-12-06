extern "C" bool fn_02b0d850(void* p) { return true; }

extern "C" void fn_02b0d858(void* object) {
    int value = 0;
    *(unsigned char*)((char*)object + 28) = value;
    *(unsigned short*)object = value;
}

namespace {
struct State {
    unsigned char unknown_0[2028];
    int value;
};
} // namespace

extern "C" void* fn_02af8fd8(void* context);

extern "C" int fn_02b0d918(void* context) {
    const State* state = static_cast<const State*>(fn_02af8fd8(context));
    int value = 0;
    if (state)
        value = state->value;
    return value;
}

struct Opaque_fn_02b0d9e8_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};
struct Opaque_fn_02b0d9e8 {
    unsigned char unknown_00[32];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_3d[3];
    Opaque_fn_02b0d9e8_vtable* vtable;
};
extern "C" void fn_0378da14(void* handle);

extern "C" void fn_02b0d97c(void* object);

extern "C" void fn_02b0d9e8(Opaque_fn_02b0d9e8* self) {
    if (self->flag) {
        fn_02b0d97c(self);
        unsigned char cleared = 0;
        self->flag = cleared;
        fn_0378da14(self->handle);
        self->vtable->release(self->handle);
    }
}

extern "C" int fn_02b0da48(int);

extern "C" int fn_02b0da78(int);

extern "C" int fn_02b0daa8(int);

extern "C" void fn_02b0e0c4(int, int);

extern "C" void fn_02b0e180(int, int);

extern "C" void fn_02b0e23c(int, int);

extern "C" void fn_02b0e9e8(int object, unsigned int kind) {
    switch (kind) {
    case 3:
        if (fn_02b0da78(object) != 0) {
            fn_02b0e180(object, -1);
            return;
        }
        return;
    case 2:
        if (fn_02b0da48(object) != 0) {
            fn_02b0e0c4(object, -1);
            return;
        }
        break;
    case 4:
        if (fn_02b0daa8(object) != 0) {
            fn_02b0e23c(object, -1);
        }
        break;
    }
}
