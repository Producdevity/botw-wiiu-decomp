#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022747b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_024469e8(void* context);

extern "C" void fn_02274848(void* context);

extern "C" void fn_022749bc(void* context) {
    __schedule_barrier();
    fn_024469e8(context);
    fn_02274848(context);
}

extern "C" bool fn_022753c4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02275408(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02275414(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02275420(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0227542c(void* p) { return false; }

extern "C" bool fn_02275434(void* p) { return false; }

extern "C" bool fn_0227543c(void* p) { return true; }

extern "C" bool fn_02275444(void* p) { return true; }

extern "C" bool fn_0227544c(void* p) { return false; }

extern "C" bool fn_02275454(void* p) { return false; }

extern "C" bool fn_0227545c(void* p) { return true; }

extern "C" void* fn_02275468(void*, void*) { return 0; }

extern "C" int fn_02275470(const void*) { return 0; }

extern "C" bool fn_02275478(void* p) { return true; }

extern "C" void* fn_02275480(const void*) { return 0; }

extern "C" bool fn_02275488(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0227549c(void*) {}

extern "C" void* fn_022754a0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02275638(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_02275640, Token, data_10489310, data_10489314,
                            data_100698b8, Token, data_10489308, data_1048930c, data_100698a8,
                            Pointer, data_104876f0, data_104876f4, data_10069898, Token,
                            data_10487388, data_10487384, data_10069888, Token, data_10487130,
                            data_10487158, data_10069878, Pointer, data_10485ed4, data_10486d3c,
                            data_10069868, Token, data_10485ed0, data_10486d38, data_10069858);

extern "C" bool fn_02275640(const void*, const RuntimeTag* other) {
    return RuntimeType_02275640::isDerivedFrom(other);
}
