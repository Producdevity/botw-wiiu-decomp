#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378c734((ProcLink*)((char*)object + 0x58));
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02242e34(void* object, s32 flags) { destroy(object, flags); }

extern "C" bool fn_02242e90(void* p) { return true; }

extern "C" bool fn_02243fa8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02243fec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02243ff8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02244004(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02244010(void* p) { return false; }

extern "C" bool fn_02244018(void* p) { return false; }

extern "C" bool fn_02244020(void* p) { return true; }

extern "C" bool fn_02244028(void* p) { return false; }

extern "C" bool fn_02244030(void* p) { return false; }

extern "C" bool fn_02244038(void* p) { return true; }

extern "C" void* fn_02244044(void*, void*) { return 0; }

extern "C" int fn_0224404c(const void*) { return 0; }

extern "C" bool fn_02244054(void* p) { return true; }

extern "C" void* fn_0224405c(const void*) { return 0; }

extern "C" bool fn_02244064(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02244078(void*) {}

extern "C" void* fn_0224407c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02244214(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488fa4, data_10488fa0, data_1005fdb8, Token,
                            data_10485ed4, data_10486d3c, data_1005fda8, Token, data_10485ed0,
                            data_10486d38, data_1005fd98);

extern "C" bool fn_0224421c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
