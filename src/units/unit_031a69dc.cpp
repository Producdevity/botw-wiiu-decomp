#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"

typedef int s32;

extern "C" void fn_031a24a4(void*, void*);

extern "C" void* data_1046d224;

extern "C" void fn_031a3908(void** object) {
    void* const* vt1;
    fn_031a24a4(data_1046d224, object);
    if (object != 0) {
        ((s32 (*)(void**, s32))(vt1 = *(void* const**)&(*object))[5])(object, 3);
    }
}

extern "C" void fn_031a3c74(char* self, float* value) {
    *(unsigned*)(self + 184) |= 64;
    *(float*)(self + 328) = value[0];
    *(float*)(self + 332) = value[1];
    *(float*)(self + 336) = value[2];
}

extern "C" void fn_031a3c9c(char* self, float* value) {
    *(unsigned*)(self + 184) |= 32;
    *(float*)(self + 328) = value[0];
    *(float*)(self + 332) = value[1];
    *(float*)(self + 336) = value[2];
}

namespace {
struct InferredObject {
    unsigned char unknown_0[184];
    unsigned int value;
};
} // namespace

extern "C" void fn_031a3cc4(InferredObject* object) { object->value |= 0x80u; }

extern "C" void fn_031a3e00(void*, void*) {}

extern "C" unsigned fn_031a3e3c(void* p) { return *(unsigned*)((char*)p + 220); }

extern "C" void fn_031a744c(int);

extern "C" void fn_031a4868(int value, void* object) {
    *(unsigned short*)((char*)object + 8) = (*(unsigned short*)((char*)object + 8)) | 0x20;
    fn_031a744c(value + 260);
}

extern "C" void fn_031a6cd8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_031a6cec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_031a6de8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_031a6ebc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_031a6f90(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" {
extern unsigned char data_1046d2d5;
}

extern "C" unsigned char fn_031a6ff4(void) { return data_1046d2d5; }

extern "C" {
extern unsigned char data_1046d2d7;
}

extern "C" unsigned char fn_031a7000(void) { return data_1046d2d7; }

extern "C" const float data_1046d238;

extern "C" float fn_031a700c(void* p) { return data_1046d238; }

extern "C" const float data_1046d23c;

extern "C" float fn_031a7018(void* p) { return data_1046d23c; }

extern "C" const float data_1046d240;

extern "C" float fn_031a7024(void* p) { return data_1046d240; }

extern "C" const float data_1046d24c;

extern "C" float fn_031a7030(void* p) { return data_1046d24c; }

extern "C" const float data_1046d270;

extern "C" float fn_031a703c(void* p) { return data_1046d270; }

extern "C" const float data_1046d264;

extern "C" float fn_031a7048(void* p) { return data_1046d264; }

extern "C" const float data_1046d268;

extern "C" float fn_031a7054(void* p) { return data_1046d268; }

extern "C" const float data_1046d27c;

extern "C" float fn_031a7060(void* p) { return data_1046d27c; }

extern "C" const float data_1046d280;

extern "C" float fn_031a706c(void* p) { return data_1046d280; }

extern "C" const float data_1046d284;

extern "C" float fn_031a7078(void* p) { return data_1046d284; }

extern "C" const float data_1046d288;

extern "C" float fn_031a7084(void* p) { return data_1046d288; }

extern "C" const float data_1046d274;

extern "C" float fn_031a7090(void* p) { return data_1046d274; }

extern "C" const float data_1046d278;

extern "C" float fn_031a709c(void* p) { return data_1046d278; }

extern "C" const float data_1046d248;

extern "C" float fn_031a70a8(void* p) { return data_1046d248; }

extern "C" const float data_1046d26c;

extern "C" float fn_031a70b4(void* p) { return data_1046d26c; }

extern "C" const float data_1046d28c;

extern "C" float fn_031a70c0(void* p) { return data_1046d28c; }

extern "C" const float data_1046d290;

extern "C" float fn_031a70cc(void* p) { return data_1046d290; }

extern "C" const float data_1046d294;

extern "C" float fn_031a70d8(void* p) { return data_1046d294; }

extern "C" const float data_1046d298;

extern "C" float fn_031a70e4(void* p) { return data_1046d298; }

extern "C" const float data_1046d2a8;

extern "C" float fn_031a70f0(void* p) { return data_1046d2a8; }

extern "C" const float data_1046d2ac;

extern "C" float fn_031a70fc(void* p) { return data_1046d2ac; }

extern "C" {
extern float data_1046d29c;
}

extern "C" float fn_031a7108(void) { return data_1046d29c; }

extern "C" const float data_1046d2a0;

extern "C" float fn_031a7114(void* p) { return data_1046d2a0; }

extern "C" const float data_1046d2a4;

extern "C" float fn_031a7120(void* p) { return data_1046d2a4; }

extern "C" const float data_1046d2b4;

extern "C" float fn_031a712c(void* p) { return data_1046d2b4; }

extern "C" const float data_1046d2b8;

extern "C" float fn_031a7138(void* p) { return data_1046d2b8; }

extern "C" const float data_1046d254;

extern "C" float fn_031a7144(void* p) { return data_1046d254; }

extern "C" const float data_1046d258;

extern "C" float fn_031a7150(void* p) { return data_1046d258; }

extern "C" const float data_1046d250;

extern "C" float fn_031a715c(void* p) { return data_1046d250; }

extern "C" const float data_1046d25c;

extern "C" float fn_031a7168(void* p) { return data_1046d25c; }

extern "C" const float data_1046d260;

extern "C" float fn_031a7174(void* p) { return data_1046d260; }

extern "C" const float data_1046d2bc;

extern "C" float fn_031a7180(void* p) { return data_1046d2bc; }

extern "C" const float data_1046d2c0;

extern "C" float fn_031a718c(void* p) { return data_1046d2c0; }

extern "C" const float data_1046d2c4;

extern "C" float fn_031a7198(void* p) { return data_1046d2c4; }

extern "C" int data_1046d2c8;

extern "C" int fn_031a71a4(void) { return data_1046d2c8; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_031a71b0(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(16));
    if (context) {
        context[3] = 0;
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" unsigned* fn_031a71f8(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(16));
    if (context) {
        context[3] = 0;
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" void fn_031a74b8(const int* count) {
    int remaining = *count;
    if (remaining > 0) {
        do {
            __memory_changed();
        } while (--remaining);
    }
}

extern "C" void fn_031a753c(const int* count) {
    int remaining = *count;
    if (remaining > 0) {
        do {
            __memory_changed();
        } while (--remaining);
    }
}
