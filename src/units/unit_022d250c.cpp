#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022d1ad4(const unsigned char*) { return true; }

extern "C" void fn_022d0e88(void* object, unsigned flags);

extern "C" void fn_022d1bc0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022d0e88, 0, 0>(object, release_flags);
}

typedef signed char s8;

namespace {
struct OwnerFlagResetter {
    void* owner;
    char unknown_4[0xA0];
    s8 flag;
};
} // namespace

extern "C" void fn_022d11f8(void*);

extern "C" void fn_0344afc8(void*, void*);

extern "C" void* fn_037966a8(void*);

extern "C" const unsigned char data_10549dd0[];

extern "C" void fn_022d1c14(void* self) {
    OwnerFlagResetter* object = static_cast<OwnerFlagResetter*>(self);
    fn_022d11f8(self);
    void* target = fn_037966a8(object->owner);
    if (target != 0) {
        fn_0344afc8(target, (void*)data_10549dd0);
    }
    object->flag = 0;
}

extern "C" bool fn_022d2560(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022d25a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022d25b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022d25bc(void* p) { return false; }

extern "C" bool fn_022d25c4(void* p) { return false; }

extern "C" bool fn_022d25cc(void* p) { return true; }

extern "C" bool fn_022d25d4(void* p) { return false; }

extern "C" bool fn_022d25dc(void* p) { return false; }

extern "C" bool fn_022d25e4(void* p) { return true; }

extern "C" void* fn_022d25f0(void*, void*) { return 0; }

extern "C" int fn_022d25f8(const void*) { return 0; }

extern "C" bool fn_022d2600(void* p) { return true; }

extern "C" void* fn_022d2608(const void*) { return 0; }

extern "C" bool fn_022d2610(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022d2624(void*) {}

extern "C" void* fn_022d2628(const void*, unsigned int) { return 0; }

extern "C" bool fn_022d27c0(void*, const void*) { return true; }

extern "C" bool fn_022d27c8(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104898e0, data_104898dc, data_100777a0, Pointer,
                            data_104898d4, data_104898d8, data_10077790, Pointer, data_10485ed4,
                            data_10486d3c, data_10077780, Pointer, data_10485ed0, data_10486d38,
                            data_10077770);

extern "C" bool fn_022d27d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
