#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0217f290(void* context);

extern "C" void fn_0242a694(void* context);

extern "C" void fn_0217f4e0(void* context) {
    __schedule_barrier();
    fn_0217f290(context);
    fn_0242a694(context);
}

extern "C" bool fn_0217f838(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0217f844(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0217f850(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0217f85c(void* p) { return false; }

extern "C" bool fn_0217f864(void* p) { return false; }

extern "C" bool fn_0217f86c(void* p) { return true; }

extern "C" bool fn_0217f874(void* p) { return false; }

extern "C" bool fn_0217f87c(void* p) { return false; }

extern "C" bool fn_0217f884(void* p) { return true; }

extern "C" void* fn_0217f890(void*, void*) { return 0; }

extern "C" int fn_0217f898(const void*) { return 0; }

extern "C" bool fn_0217f8a0(void* p) { return true; }

extern "C" void* fn_0217f8a8(const void*) { return 0; }

extern "C" bool fn_0217f8b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0217f8c4(void*) {}

extern "C" void* fn_0217f8c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0217f8d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(ElectricAttackRuntimeType, Token, data_10488128, data_1048812c,
                            data_10037ab8, Token, data_10487af8, data_10487afc, data_10037aa8,
                            Pointer, data_104876f0, data_104876f4, data_10037a98, Token,
                            data_10487388, data_10487384, data_10037a88, Token, data_10487130,
                            data_10487158, data_10037a78, Pointer, data_10485ed4, data_10486d3c,
                            data_10037a68, Token, data_10485ed0, data_10486d38, data_10037a58);

extern "C" bool fn_0217f8d8(const void*, const RuntimeTag* other) {
    return ElectricAttackRuntimeType::isDerivedFrom(other);
}
