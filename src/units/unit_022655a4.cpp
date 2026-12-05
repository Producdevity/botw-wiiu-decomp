#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02264050(void* object, unsigned flags);

extern "C" void fn_02265034(void* object, unsigned flags) {
    teardown::destroy<fn_02264050, 0, 0>(object, flags);
}

extern "C" bool fn_02265618(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0226565c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02265668(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02265674(void* p) { return false; }

extern "C" bool fn_0226567c(void* p) { return false; }

extern "C" bool fn_02265684(void* p) { return true; }

extern "C" bool fn_0226568c(void* p) { return false; }

extern "C" bool fn_02265694(void* p) { return false; }

extern "C" bool fn_0226569c(void* p) { return true; }

extern "C" void* fn_022656a8(void*, void*) { return 0; }

extern "C" int fn_022656b0(const void*) { return 0; }

extern "C" bool fn_022656b8(void* p) { return true; }

extern "C" void* fn_022656c0(const void*) { return 0; }

extern "C" bool fn_022656c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022656dc(void*) {}

extern "C" void* fn_022656e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02265878(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_022658d0, Token, data_104891d8, data_104891d4,
                            data_10066078, Token, data_104891cc, data_104891d0, data_10066068,
                            Pointer, data_1048739c, data_104873a0, data_10066058, Token,
                            data_10487388, data_10487384, data_10066048, Token, data_10487130,
                            data_10487158, data_10066038, Pointer, data_10485ed4, data_10486d3c,
                            data_10066028, Token, data_10485ed0, data_10486d38, data_10066018);

extern "C" bool fn_022658d0(const void*, const RuntimeTag* other) {
    return RuntimeType_022658d0::isDerivedFrom(other);
}
