#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"

extern "C" {
extern unsigned char data_1047be2a;
}

extern "C" unsigned char fn_0364f30c(void) { return data_1047be2a; }

extern "C" unsigned char data_10558abc[];

extern "C" void* fn_0364f318() { return data_10558abc; }

extern "C" void fn_03655de8(void* context);

extern "C" void fn_03656950(void* context);

extern "C" void fn_03656b1c(void* context) {
    __schedule_barrier();
    fn_03655de8(context);
    fn_03656950(context);
}

extern "C" void* data_1047be88;

extern "C" void fn_03657fac(void*);

extern "C" void fn_0365867c(void*);

extern "C" void fn_03659fa8(void*);

extern "C" void fn_0365aa10(void*);

namespace {
struct Globals {
    unsigned char unknown_0[1328];
    int mode;
};
} // namespace

extern "C" void fn_0365acb0(void* object) {
    int mode;

    mode = ((Globals*)data_1047be88)->mode;
    if ((mode != 0) && (mode != 5) && (mode != 2)) {
        fn_03657fac(object);
        fn_0365867c(object);
        fn_03659fa8(object);
        fn_0365aa10(object);
    }
}

extern "C" void fn_03656be0(void*);

extern "C" void fn_0365acb0(void*);

extern "C" void fn_0365ad1c(void*);

extern "C" void fn_0365b084(void*);

extern "C" void fn_0365b0b4(void* object) {
    fn_03656be0(object);
    fn_0365acb0(object);
    fn_0365ad1c(object);
    fn_0365b084(object);
}

extern "C" void fn_0365bcc0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0365bcd4(void* object, unsigned flags) {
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

extern "C" void* fn_0365bcfc(void* memory, void* payload) {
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

extern "C" unsigned char* fn_0365bed0(unsigned char* object) { return object + 12; }

extern "C" bool fn_0365bf9c(void* p) { return true; }

extern "C" bool fn_0365bfa8(void* p) { return true; }

extern "C" void fn_0365bfd0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char* fn_0365bfe8(unsigned char* base, unsigned index) {
    if (index < 2) {
        return base + index * 652;
    }
    return base;
}

extern "C" unsigned char* fn_0365bffc(unsigned char* base, unsigned index) {
    if (index < 3) {
        return base + index * 1304;
    }
    return base;
}

extern "C" unsigned char* fn_0365cc08(unsigned char* base, unsigned index) {
    if (index < 3) {
        return base + index * 280;
    }
    return base;
}

extern "C" unsigned char* fn_0365cc1c(unsigned char* base, unsigned index) {
    if (index < 8) {
        return base + index * 156;
    }
    return base;
}

extern "C" unsigned char* fn_0365cc30(unsigned char* base, unsigned index) {
    if (index < 3) {
        return base + index * 124;
    }
    return base;
}

extern "C" unsigned char* fn_0365cc44(unsigned char* base, unsigned index) {
    if (index < 3) {
        return base + index * 60;
    }
    return base;
}
