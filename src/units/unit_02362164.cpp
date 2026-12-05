#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b7e148(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void* object, unsigned flags);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b7e148((char*)object + 0x4C, 2);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02361c10(void* object, void* flags) { destroy(object, (unsigned)flags); }

extern "C" void fn_0236202c(int a0) {}

extern "C" bool fn_023621d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023621e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023621f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023621fc(void* p) { return false; }

extern "C" bool fn_02362204(void* p) { return false; }

extern "C" bool fn_0236220c(void* p) { return true; }

extern "C" bool fn_02362214(void* p) { return false; }

extern "C" bool fn_0236221c(void* p) { return false; }

extern "C" bool fn_02362224(void* p) { return true; }

extern "C" void* fn_02362230(void*, void*) { return 0; }

extern "C" int fn_02362238(const void*) { return 0; }

extern "C" bool fn_02362240(void* p) { return true; }

extern "C" void* fn_02362248(const void*) { return 0; }

extern "C" bool fn_02362250(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02362264(void*) {}

extern "C" void* fn_02362268(const void*, unsigned int) { return 0; }

extern "C" bool fn_02362270(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104895e0, data_104895e4, data_1008f69c, Token,
                            data_10485ed4, data_10486d3c, data_1008f68c, Token, data_10485ed0,
                            data_10486d38, data_1008f67c);

extern "C" bool fn_02362278(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
