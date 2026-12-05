#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022a3d5c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_022a4804(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<10>(owner, output, key);
}

extern "C" bool fn_022a4848(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a4854(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a4860(void* p) { return false; }

extern "C" bool fn_022a4868(void* p) { return false; }

extern "C" bool fn_022a4870(void* p) { return true; }

extern "C" bool fn_022a4878(void* p) { return true; }

extern "C" bool fn_022a4880(void* p) { return false; }

extern "C" bool fn_022a4888(void* p) { return false; }

extern "C" bool fn_022a4890(void* p) { return true; }

extern "C" void* fn_022a489c(void*, void*) { return 0; }

extern "C" int fn_022a48a4(const void*) { return 0; }

extern "C" bool fn_022a48ac(void* p) { return true; }

extern "C" void* fn_022a48b4(const void*) { return 0; }

extern "C" bool fn_022a48bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a48d0(void*) {}

extern "C" void* fn_022a48d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a4a6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_022a4ac4, Token, data_10489634, data_10489630,
                            data_100710c0, Token, data_104877bc, data_104877c0, data_100710b0,
                            Pointer, data_1048739c, data_104873a0, data_100710a0, Token,
                            data_10487388, data_10487384, data_10071090, Token, data_10487130,
                            data_10487158, data_10071080, Pointer, data_10485ed4, data_10486d3c,
                            data_10071070, Token, data_10485ed0, data_10486d38, data_10071060);

extern "C" bool fn_022a4ac4(const void*, const RuntimeTag* other) {
    return RuntimeType_022a4ac4::isDerivedFrom(other);
}
