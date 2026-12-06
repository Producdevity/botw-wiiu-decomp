#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022a2524(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

typedef unsigned char u8;

extern "C" int fn_02c1b38c(void*, void*);

namespace {
struct TargetFlagOwner {
    void* target;
    char unknown_4[0x1C];
    u8* flag;
};
} // namespace

extern "C" u8 fn_022a25dc(void* object) {
    TargetFlagOwner* self = static_cast<TargetFlagOwner*>(object);

    int result = 0;

    if (*self->flag != 0 && fn_02c1b38c(self->target, 0) != 0) {
        result = 1;
    }
    return result;
}

extern "C" bool fn_022a2704(void* p) { return true; }

extern "C" bool fn_022a31c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a31d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a31dc(void* p) { return false; }

extern "C" bool fn_022a31e4(void* p) { return false; }

extern "C" bool fn_022a31ec(void* p) { return true; }

extern "C" bool fn_022a31f4(void* p) { return false; }

extern "C" bool fn_022a31fc(void* p) { return false; }

extern "C" bool fn_022a3204(void* p) { return true; }

extern "C" void* fn_022a3210(void*, void*) { return 0; }

extern "C" int fn_022a3218(const void*) { return 0; }

extern "C" bool fn_022a3220(void* p) { return true; }

extern "C" void* fn_022a3228(const void*) { return 0; }

extern "C" bool fn_022a3230(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a3244(void*) {}

extern "C" void* fn_022a3248(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a3250(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489620, data_10489624, data_10070ca0, Token,
                            data_10485ed4, data_10486d3c, data_10070c90, Token, data_10485ed0,
                            data_10486d38, data_10070c80);

extern "C" bool fn_022a3258(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
