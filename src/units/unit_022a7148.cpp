#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022a686c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_022a68c8(void* p) { return true; }

extern "C" bool fn_022a719c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022a71e0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<10>(owner, output, key);
}

extern "C" bool fn_022a7224(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a7230(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a723c(void* p) { return false; }

extern "C" bool fn_022a7244(void* p) { return false; }

extern "C" bool fn_022a724c(void* p) { return true; }

extern "C" bool fn_022a7254(void* p) { return false; }

extern "C" bool fn_022a725c(void* p) { return false; }

extern "C" bool fn_022a7264(void* p) { return true; }

extern "C" void* fn_022a7270(void*, void*) { return 0; }

extern "C" int fn_022a7278(const void*) { return 0; }

extern "C" bool fn_022a7280(void* p) { return true; }

extern "C" void* fn_022a7288(const void*) { return 0; }

extern "C" bool fn_022a7290(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a72a4(void*) {}

extern "C" void* fn_022a72a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a75d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_022a7628, Token, data_1048964c, data_10489648,
                            data_10071808, Token, data_104877bc, data_104877c0, data_100717f8,
                            Pointer, data_1048739c, data_104873a0, data_100717e8, Token,
                            data_10487388, data_10487384, data_100717d8, Token, data_10487130,
                            data_10487158, data_100717c8, Pointer, data_10485ed4, data_10486d3c,
                            data_100717b8, Token, data_10485ed0, data_10486d38, data_100717a8);

extern "C" bool fn_022a7628(const void*, const RuntimeTag* other) {
    return RuntimeType_022a7628::isDerivedFrom(other);
}
