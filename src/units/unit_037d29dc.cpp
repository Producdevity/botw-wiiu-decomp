#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" unsigned char data_1031ca40[];

extern "C" void* fn_037d16e0() { return data_1031ca40; }

typedef int s32;

extern "C" void fn_030a1d68(void*, int);

extern "C" void* data_1047c33c;

extern "C" void fn_037d1a48(void) {
    if ((void*)data_1047c33c != 0) {
        fn_030a1d68((*(void**)((char*)(data_1047c33c) + (0x5C))), (s32)data_1047c33c);
        data_1047c33c = 0;
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490bd8, data_10490d20, data_1031cac0, Token,
                            data_10486208, data_10490b24, data_1031caa0, Token, data_104861f8,
                            data_10490b20, data_1031ca70);

extern "C" bool fn_037d1f5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

typedef float f32;

namespace {
struct ObjectView {
    s32* vtable;
    unsigned char padding_4[8];
    f32 value;
};
} // namespace

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_0308f754(void*);

extern "C" f32 data_1031cce0;

extern "C" s32 data_1031cd18;

extern "C" void* fn_037d2464(void* object) {
    ObjectView* view;

    view = (ObjectView*)object;
    if ((view != 0) || (view = (ObjectView*)fn_0308e578(0x10U), ((view == 0) == 0))) {
        fn_0308f754(view);
        view->vtable = &data_1031cd18;
        view->value = data_1031cce0;
    }
    return view;
}

extern "C" void fn_0308f7b8(void* object, unsigned flags);

extern "C" void fn_037d24c4(void* object, unsigned flags) {
    teardown::destroy<fn_0308f7b8, 0, 0>(object, flags);
}
