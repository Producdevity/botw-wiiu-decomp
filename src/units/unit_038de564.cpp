#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_034d7d84(void*, void*, int, void*);

extern "C" unsigned char data_10333a48[];

extern "C" unsigned char data_10333ac8[];

namespace {
struct TwoVtableInitTarget {
    const void* first_vtable;
    const void* second_vtable;
};
} // namespace

extern "C" void* fn_038dbfbc(void* self, int first, int second) {
    if (self != 0 || (self = fn_0308e578(0x70)) != 0) {
        fn_034d7d84(self, (void*)first, 1, (void*)second);
        static_cast<TwoVtableInitTarget*>(self)->first_vtable = data_10333a48;
        static_cast<TwoVtableInitTarget*>(self)->second_vtable = data_10333ac8;
    }
    return self;
}

extern "C" void* fn_0308e5a0(unsigned size, void* heap, int alignment);

extern "C" void fn_034d7e78(void*, void*);

extern "C" void* fn_038dbfbc(void*, int, int);

extern "C" void* fn_038dc040(int id, void* heap) {
    void* object = fn_0308e5a0(0x70U, heap, 4);

    if (object != 0) {
        object = fn_038dbfbc(object, id, 24);
    }
    fn_034d7e78(object, heap);
    return object;
}

extern "C" void fn_038dc6e0(void*, void*, void*, int);

extern "C" void fn_038dcb00(void*, void*, void*);

extern "C" void fn_038dcd70(void*, void*, void*);

extern "C" void fn_038dcf54(void*, void*);

extern "C" void fn_038dd350(void*, void*);

extern "C" void fn_038dd474(void* object, void* context, void* first, void* second, void* third,
                            void* fourth) {
    fn_038dc6e0(object, context, first, 0);
    fn_038dc6e0(object, context, second, 1);
    fn_038dcb00(object, context, third);
    fn_038dcd70(object, context, fourth);
    fn_038dcf54(object, context);
    fn_038dd350(object, context);
}

extern "C" void fn_038dd6e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_038dd6f4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_038dd7c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_038dd89c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038dd910(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038dd9a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_038dd9ec(void* p) { return true; }

extern "C" bool fn_038dd9f8(void* p) { return true; }

extern "C" bool fn_038dda20(void* p) { return true; }

extern "C" void fn_038dda50(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
