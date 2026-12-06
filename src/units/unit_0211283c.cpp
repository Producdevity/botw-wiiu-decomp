#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_02112388(void* p) { return 2; }

namespace {
struct FlaggedMemberOwner {
    char unknown_0[0xB];
    unsigned char flags;
    char unknown_c[0x58];
    char member_64[1];
};
} // namespace

extern "C" void fn_02309a88(void*);

extern "C" void fn_02b140d4(void*, void*);

extern "C" void fn_021125c4(void* object) {
    FlaggedMemberOwner* view = static_cast<FlaggedMemberOwner*>(object);
    fn_02309a88(object);
    view->flags |= 4;
    fn_02b140d4(view->member_64, 0);
}

typedef int s32;

typedef unsigned int u32;

extern "C" void fn_02b140d4(void*, void*);

extern "C" void fn_02b14274(void*, int);

extern "C" s32 fn_02112794(s32 object, void** context) {
    void* const* vt1;
    void* const* vt2;
    if ((u32) * ((u32 * (*)(void**))(vt1 = *(void* const**)&(*context))[9])(context) ==
        0x03000003U) {
        fn_02b14274((void*)(object + 0x64), 1);
        return 0;
    }
    if ((u32) * ((u32 * (*)(void**))(vt2 = *(void* const**)&(*context))[9])(context) ==
        0x03000004U) {
        fn_02b140d4((void*)(object + 0x64), (void*)1);
    }
    return 0;
}

extern "C" unsigned data_1049f7a0;

extern "C" float data_1049f7a4;

extern "C" float data_1049f7a8;

extern "C" unsigned data_1049f7ac;

extern "C" const float data_100245fc;

extern "C" const float data_10024600;

extern "C" void fn_0211283c() {
    data_1049f7a0 = 0;
    data_1049f7a4 = data_100245fc;
    data_1049f7a8 = data_10024600;
    data_1049f7ac = 0x8004efu;
}

extern "C" bool fn_0211287c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02112888(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02112894(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021128a0(void* p) { return false; }

extern "C" bool fn_021128a8(void* p) { return false; }

extern "C" bool fn_021128b0(void* p) { return true; }

extern "C" bool fn_021128b8(void* p) { return false; }

extern "C" bool fn_021128c0(void* p) { return true; }

extern "C" void* fn_021128cc(void*, void*) { return 0; }

extern "C" int fn_021128d4(const void*) { return 0; }

extern "C" bool fn_021128dc(void* p) { return true; }

extern "C" void* fn_021128e4(const void*) { return 0; }

extern "C" bool fn_021128ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02112900(void*) {}

extern "C" void* fn_02112904(const void*, unsigned int) { return 0; }

extern "C" bool fn_0211290c(void*, const void*) { return true; }

extern "C" float fn_02112914(void* p) { return *(float*)((char*)p + 52); }

DECLARE_RUNTIME_TYPE_CHAIN7(BeamNeckSpinRuntimeType, Token, data_1048796c, data_10487970,
                            data_10024588, Token, data_10487964, data_10487968, data_10024578,
                            Pointer, data_1048795c, data_10487960, data_10024568, Token,
                            data_10487388, data_10487384, data_10024558, Token, data_10487130,
                            data_10487158, data_10024548, Pointer, data_10485ed4, data_10486d3c,
                            data_10024538, Token, data_10485ed0, data_10486d38, data_10024528);

extern "C" bool fn_0211291c(const void*, const RuntimeTag* other) {
    return BeamNeckSpinRuntimeType::isDerivedFrom(other);
}
