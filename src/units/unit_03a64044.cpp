#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_03a5f800(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a5f814(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03a5f93c(void* p) { return true; }

extern "C" bool fn_03a5f948(void* p) { return true; }

extern "C" void fn_03a5f970(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct OutputView {
    unsigned char unknown_0[436];
    unsigned field_1b4;
    unsigned char field_1b8;
    unsigned char field_1b9;
    unsigned char unknown_1ba[578];
    unsigned field_3fc;
    unsigned char unknown_400[12];
    unsigned char field_40c;
    unsigned char unknown_40d[15];
    unsigned char field_41c;
};
} // namespace

extern "C" void fn_03a60108(OutputView* output) {
    const unsigned output_3fc = output->field_3fc;
    const unsigned char output_40c = output->field_40c;
    output->field_1b4 = output_3fc;
    const unsigned char output_41c = output->field_41c;
    output->field_1b8 = output_40c;
    output->field_1b9 = output_41c;
}

extern "C" void fn_03a63f38(OutputView* output) {
    const unsigned output_1b4 = output->field_1b4;
    const unsigned char output_1b8 = output->field_1b8;
    output->field_3fc = output_1b4;
    const unsigned char output_1b9 = output->field_1b9;
    output->field_40c = output_1b8;
    output->field_41c = output_1b9;
}

extern "C" void fn_03a641f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a64204(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a642a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a642e8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a6432c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a64370(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03a643b4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a64488(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_03a64570(void* p) { return true; }

extern "C" void fn_03a645a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03a645b8(void* p) { return true; }

extern "C" bool fn_03a645c4(void* p) { return true; }

extern "C" void fn_03a645ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
