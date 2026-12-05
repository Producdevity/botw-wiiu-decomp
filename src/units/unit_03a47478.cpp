#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03a4346c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a43540(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain, Pointer, data_104974b4, data_104974b8, data_1035df0c,
                                    Pointer, data_10485ef8, data_10491370, data_1035de7c, Pointer,
                                    data_10485ef4, data_10491324, data_1035ddf4);

extern "C" bool fn_03a43554(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

typedef int s32;

namespace {
struct ObjectView {
    unsigned char padding_0[0x130];
    s32* firstVtable;
    unsigned char padding_134[0xC];
    s32* secondVtable;
};
} // namespace

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_030be71c(void*);

extern "C" s32 data_1035df40;

extern "C" s32 data_1035df78;

extern "C" void* fn_03a43648(void* object) {
    ObjectView* view;

    view = (ObjectView*)object;
    if ((view != 0) || (view = (ObjectView*)fn_0308e578(0x1F4U), ((view == 0) == 0))) {
        fn_030be71c(view);
        view->firstVtable = &data_1035df40;
        view->secondVtable = &data_1035df78;
    }
    return view;
}

extern "C" void fn_03a43bac(void*, void*);

extern "C" void fn_03a43fe0(void*);

extern "C" void fn_03a44a70(void*, void*);

extern "C" void fn_03a4740c(void* object, void* context) {
    fn_03a43bac(object, context);
    fn_03a43fe0(object);
    fn_03a44a70(object, context);
}

extern "C" char* data_1047f478;

extern "C" int fn_03a47458() { return *(int*)(data_1047f478 + 4); }
