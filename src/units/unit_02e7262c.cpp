#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_02e7111c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02e7147c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02e715d4(void* object, int value, int index) {
    *(int*)((char*)object + 12) = value;
    *(int*)((char*)object + 16) = index;
}

namespace {
struct ObjectView {
    unsigned char unknown_0[44];
    const void* vtable;
    unsigned char base48[84];
    unsigned char member132[324];
    signed char flag;
};
} // namespace

extern "C" unsigned char data_102179a0[];

extern "C" void fn_02e73d2c(void*);

extern "C" void fn_02f27760(void*);

extern "C" void fn_0305d6b0(void*);

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02e716b4(void* object) {
    ObjectView* view;

    view = (ObjectView*)object;
    if ((view != 0) || (view = (ObjectView*)fn_0308e578(0x1CCU), ((view == 0) == 0))) {
        fn_02e73d2c(view);
        view->vtable = data_102179a0;
        fn_02f27760(view->base48);
        fn_0305d6b0(view->member132);
        view->flag = 0;
    }
    return view;
}

extern "C" void fn_02e73dd8(void* object, unsigned flags);

extern "C" void fn_02f277e4(void*, unsigned);

extern "C" void fn_0305d994(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_02e71720(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0305d994((char*)object + 132, 2);
        fn_02f277e4((char*)object + 48, 2);
        fn_02e73dd8(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

namespace {
struct Child {
    unsigned char unknown_0[0x10];
    void* const* vtable;
};

struct Parent {
    unsigned char unknown_0[4];
    Child* child;
    unsigned char unknown_8[0x1C0];
    signed char pending;
};
} // namespace

extern "C" void fn_02e7195c(void*);

extern "C" void fn_02e71d04(void* object) {
    Parent* parent = (Parent*)object;
    fn_02e7195c(object);
    Child* child = parent->child;
    ((int (*)(Child*))child->vtable[19])(child);
    parent->pending = 0;
}

namespace {
struct InferredValue {
    unsigned char unknown_0[28];
    float value;
};
struct InferredObject {
    unsigned char unknown_0[816];
    InferredValue* volatile source;
    float first;
    float second;
};
} // namespace

extern "C" void fn_02e71e40(void* context, void* sourceContext) {
    InferredObject* object = static_cast<InferredObject*>(context);
    InferredValue* source = static_cast<InferredValue*>(sourceContext);
    object->source = source;
    if (!source)
        return;
    float first = source->value;
    InferredValue* current = object->source;
    object->first = first;
    object->second = current->value;
}

extern "C" void fn_02e71518(int value, int result);

extern "C" void fn_02e71e64(int value, int index) { fn_02e71518(value + 832, index); }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02e7297c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02e72a50(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
