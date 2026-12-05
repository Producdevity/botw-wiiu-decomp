#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022a4f90(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_022a4fec(void* p) { return true; }

extern "C" unsigned fn_022a58e0(void* p) { return *(unsigned*)(*(char**)((char*)p + 80) + 0); }

extern "C" bool fn_022a597c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022a59c0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<10>(owner, output, key);
}

extern "C" bool fn_022a5a04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a5a10(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a5a1c(void* p) { return false; }

extern "C" bool fn_022a5a24(void* p) { return false; }

extern "C" bool fn_022a5a2c(void* p) { return true; }

extern "C" bool fn_022a5a34(void* p) { return false; }

extern "C" bool fn_022a5a3c(void* p) { return false; }

extern "C" bool fn_022a5a44(void* p) { return true; }

extern "C" void* fn_022a5a50(void*, void*) { return 0; }

extern "C" int fn_022a5a58(const void*) { return 0; }

extern "C" bool fn_022a5a60(void* p) { return true; }

extern "C" void* fn_022a5a68(const void*) { return 0; }

extern "C" bool fn_022a5a70(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a5a84(void*) {}

extern "C" void* fn_022a5a88(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a5db0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_022a5e08, Token, data_10489644, data_10489640,
                            data_10071388, Token, data_104877bc, data_104877c0, data_10071378,
                            Pointer, data_1048739c, data_104873a0, data_10071368, Token,
                            data_10487388, data_10487384, data_10071358, Token, data_10487130,
                            data_10487158, data_10071348, Pointer, data_10485ed4, data_10486d3c,
                            data_10071338, Token, data_10485ed0, data_10486d38, data_10071328);

extern "C" bool fn_022a5e08(const void*, const RuntimeTag* other) {
    return RuntimeType_022a5e08::isDerivedFrom(other);
}
