#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022fa2f8() {}

extern "C" const float data_1007ce18;

extern "C" float fn_022fa2fc(void* p) { return data_1007ce18; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022fa308(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_022fa430(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022fa484(void* p) { return true; }

typedef float f32;

extern "C" void fn_0330970c(void*, void*, float);

extern "C" void* fn_037966a8(void*);

extern "C" f32 data_1007cf88;

namespace {
struct Owner {
    char padding_0[0x394];
    void* target;
};
} // namespace

extern "C" void fn_022fad20(void** object) {
    Owner* owner = (Owner*)*object;
    void* target = owner->target;
    void* source = fn_037966a8(owner);

    if ((target != 0) && (source != 0)) {
        fn_0330970c(target, source, data_1007cf88);
    }
}

extern "C" unsigned data_104b6138;

extern "C" float data_104b613c;

extern "C" float data_104b6140;

extern "C" unsigned data_104b6144;

extern "C" const float data_1007cfcc;

extern "C" const float data_1007cfd0;

extern "C" void fn_022fad74() {
    data_104b6138 = 0;
    data_104b613c = data_1007cfcc;
    data_104b6140 = data_1007cfd0;
    data_104b6144 = 0x8004efu;
}

extern "C" bool fn_022fadb4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022fadc0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022fadcc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022fadd8(void* p) { return false; }

extern "C" bool fn_022fade0(void* p) { return false; }

extern "C" bool fn_022fade8(void* p) { return true; }

extern "C" bool fn_022fadf0(void* p) { return false; }

extern "C" bool fn_022fadf8(void* p) { return false; }

extern "C" bool fn_022fae00(void* p) { return true; }

extern "C" bool fn_022fae0c(void* p) { return false; }

extern "C" bool fn_022fae14(void* p) { return false; }

extern "C" bool fn_022fae1c(void* p) { return true; }

extern "C" bool fn_022fae24(void* p) { return false; }

extern "C" bool fn_022fae44(void* p) { return false; }

extern "C" bool fn_022fae4c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487558, data_1048755c, data_1007cf64, Token,
                            data_10485ed4, data_10486d3c, data_1007cf54, Token, data_10485ed0,
                            data_10486d38, data_1007cf44);

extern "C" bool fn_022fae64(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
