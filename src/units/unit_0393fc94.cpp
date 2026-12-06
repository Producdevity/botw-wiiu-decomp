#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_1033ec1c;

namespace {
struct ValueTableInitTarget {
    s32* table;
    s32 value;
};
} // namespace

extern "C" void fn_0393ebbc(void* memory, s32 value) {
    ValueTableInitTarget* object = static_cast<ValueTableInitTarget*>(memory);

    if (object != 0 ||
        (object = static_cast<ValueTableInitTarget*>(fn_0308e578(8U)), object != 0)) {
        object->value = value;
        object->table = &data_1033ec1c;
    }
}

extern "C" void fn_0393ec0c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void*, unsigned);

extern "C" void fn_036276c8(void*, void*);

extern "C" void fn_0393f020(void* object, s32 flags) {
    if (object != 0) {
        fn_030bb614((char*)object + 0x70, 2U);
        fn_036276c8(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned data_10595444;

extern "C" float data_10595448;

extern "C" float data_1059544c;

extern "C" unsigned data_10595450;

extern "C" const float data_1033ed8c;

extern "C" const float data_1033ed90;

extern "C" void fn_0393fc94() {
    data_10595444 = 0;
    data_10595448 = data_1033ed8c;
    data_1059544c = data_1033ed90;
    data_10595450 = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10495c8c, data_10496c38, data_1033ecac, Token,
                            data_10486550, data_104927ec, data_1033ec9c, Token, data_10486548,
                            data_104927e4, data_1033ec8c);

extern "C" bool fn_0393fdc8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
