#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378c734((ProcLink*)((char*)object + 0x28));
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02153d90(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02153dec(void* p) { return true; }

extern "C" unsigned data_104a28a4;

extern "C" float data_104a28a8;

extern "C" float data_104a28ac;

extern "C" unsigned data_104a28b0;

extern "C" const float data_1002f8b0;

extern "C" const float data_1002f8b4;

extern "C" void fn_021545c8() {
    data_104a28a4 = 0;
    data_104a28a8 = data_1002f8b0;
    data_104a28ac = data_1002f8b4;
    data_104a28b0 = 0x8004efu;
}

extern "C" bool fn_02154608(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0215464c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02154690(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0215469c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021546a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021546b4(void* p) { return false; }

extern "C" bool fn_021546bc(void* p) { return false; }

extern "C" bool fn_021546c4(void* p) { return true; }

extern "C" bool fn_021546cc(void* p) { return false; }

extern "C" bool fn_021546d4(void* p) { return false; }

extern "C" bool fn_021546dc(void* p) { return true; }

extern "C" void* fn_021546e8(void*, void*) { return 0; }

extern "C" int fn_021546f0(const void*) { return 0; }

extern "C" bool fn_021546f8(void* p) { return true; }

extern "C" void* fn_02154700(const void*) { return 0; }

extern "C" bool fn_02154708(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0215471c(void*) {}

extern "C" void* fn_02154720(const void*, unsigned int) { return 0; }

extern "C" bool fn_02154bf8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487df8, data_10487dfc, data_1002f840, Token,
                            data_10485ed4, data_10486d3c, data_1002f830, Token, data_10485ed0,
                            data_10486d38, data_1002f820);

extern "C" bool fn_02154c00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
