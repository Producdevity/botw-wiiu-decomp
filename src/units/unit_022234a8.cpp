#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02222e70(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02222ec4(void* p) { return true; }

typedef int s32;

namespace {
struct OwnerCountState {
    void* owner;
    char unknown_4[0x24];
    s32 count;
};
} // namespace

extern "C" void fn_02b5bb34(void*);

extern "C" void fn_02b5dab8(void);

extern "C" void fn_02b74ac8(void*);

extern "C" void fn_02223380(void* object) {
    void* owner = static_cast<OwnerCountState*>(object)->owner;
    if (static_cast<OwnerCountState*>(object)->count > 0) {
        static_cast<OwnerCountState*>(object)->count = 0;
        fn_02b5bb34(owner);
        fn_02b5dab8();
    }
    fn_02b74ac8(owner);
}

extern "C" bool fn_022234fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02223508(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02223514(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02223520(void* p) { return false; }

extern "C" bool fn_02223528(void* p) { return false; }

extern "C" bool fn_02223530(void* p) { return true; }

extern "C" bool fn_02223538(void* p) { return false; }

extern "C" bool fn_02223540(void* p) { return false; }

extern "C" bool fn_02223548(void* p) { return true; }

extern "C" void* fn_02223554(void*, void*) { return 0; }

extern "C" int fn_0222355c(const void*) { return 0; }

extern "C" bool fn_02223564(void* p) { return true; }

extern "C" void* fn_0222356c(const void*) { return 0; }

extern "C" bool fn_02223574(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02223588(void*) {}

extern "C" void* fn_0222358c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02223594(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488df8, data_10488df4, data_10059fd8, Token,
                            data_10485ed4, data_10486d3c, data_10059fc8, Token, data_10485ed0,
                            data_10486d38, data_10059fb8);

extern "C" bool fn_0222359c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
