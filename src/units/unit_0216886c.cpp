#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_021681b8(const unsigned char*) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02168268(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021682bc(void* p) { return true; }

namespace {
struct ClassInfo {
    char unknown_0[0x30C];
    void* (*get_target)(void*);
};
struct Owner {
    char unknown_0[0xE8];
    ClassInfo* info;
};
} // namespace

extern "C" void* fn_02c1a1fc(void*, void*);

extern "C" void* fn_02c19cc4(void*);

extern "C" void* fn_031983c8(void*, void*);

extern "C" void fn_0216870c(void** owner_slot) {
    Owner* owner = (Owner*)*owner_slot;
    fn_02c1a1fc(owner, 0);
    fn_02c19cc4(owner);
    owner = (Owner*)*owner_slot;
    void* target = owner->info->get_target(owner);
    if (target != 0) {
        fn_031983c8(target, 0);
    }
}

extern "C" bool fn_02168f98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02168fa4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02168fb0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02168fbc(void* p) { return false; }

extern "C" bool fn_02168fc4(void* p) { return false; }

extern "C" bool fn_02168fcc(void* p) { return true; }

extern "C" bool fn_02168fd4(void* p) { return false; }

extern "C" bool fn_02168fdc(void* p) { return false; }

extern "C" bool fn_02168fe4(void* p) { return true; }

extern "C" void* fn_02168ff0(void*, void*) { return 0; }

extern "C" int fn_02168ff8(const void*) { return 0; }

extern "C" bool fn_02169000(void* p) { return true; }

extern "C" void* fn_02169008(const void*) { return 0; }

extern "C" bool fn_02169010(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02169024(void*) {}

extern "C" void* fn_02169028(const void*, unsigned int) { return 0; }

extern "C" bool fn_02169030(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f88, data_10487f84, data_10033a60, Token,
                            data_10485ed4, data_10486d3c, data_10033a50, Token, data_10485ed0,
                            data_10486d38, data_10033a40);

extern "C" bool fn_02169038(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
