#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021269b8(void* object, unsigned flags) {
    unsigned char* bytes = static_cast<unsigned char*>(object);
    if (object) {
        void* handle = bytes + 24;
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 52), 2);
        fn_0378da14(handle);
        fn_030eb73c(bytes + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02126a2c(void* p) { return true; }

typedef int s32;

typedef float f32;

extern "C" void fn_02126a5c(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_10027a60;

extern "C" s32 data_10027a64;

extern "C" void fn_02126bac(void* object) {
    fn_02126a5c(object);
    fn_037946f0(object, (s32)&data_10027a64, 0, 0, 0, data_10027a60);
}

extern "C" unsigned data_104a057c;

extern "C" float data_104a0580;

extern "C" float data_104a0584;

extern "C" unsigned data_104a0588;

extern "C" const float data_10027a80;

extern "C" const float data_10027a84;

extern "C" void fn_02126e7c() {
    data_104a057c = 0;
    data_104a0580 = data_10027a80;
    data_104a0584 = data_10027a84;
    data_104a0588 = 0x8004efu;
}

extern "C" bool fn_02126ebc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02126f00(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02126f44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02126f50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02126f5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02126f68(void* p) { return false; }

extern "C" bool fn_02126f70(void* p) { return false; }

extern "C" bool fn_02126f78(void* p) { return true; }

extern "C" bool fn_02126f80(void* p) { return false; }

extern "C" bool fn_02126f88(void* p) { return false; }

extern "C" bool fn_02126f90(void* p) { return true; }

extern "C" void* fn_02126f9c(void*, void*) { return 0; }

extern "C" int fn_02126fa4(const void*) { return 0; }

extern "C" bool fn_02126fac(void* p) { return true; }

extern "C" void* fn_02126fb4(const void*) { return 0; }

extern "C" bool fn_02126fbc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02126fd0(void*) {}

extern "C" void* fn_02126fd4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021272fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487ab4, data_10487ab8, data_10027a1c, Token,
                            data_10485ed4, data_10486d3c, data_100279fc, Token, data_10485ed0,
                            data_10486d38, data_100279ec);

extern "C" bool fn_02127304(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
