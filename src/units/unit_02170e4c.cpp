#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02170b0c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02170b68(void* p) { return true; }

extern "C" bool fn_02171074(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02171080(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0217108c(void* p) { return false; }

extern "C" bool fn_02171094(void* p) { return false; }

extern "C" bool fn_0217109c(void* p) { return true; }

extern "C" bool fn_021710a4(void* p) { return false; }

extern "C" bool fn_021710ac(void* p) { return false; }

extern "C" bool fn_021710b4(void* p) { return true; }

extern "C" void* fn_021710c0(void*, void*) { return 0; }

extern "C" int fn_021710c8(const void*) { return 0; }

extern "C" bool fn_021710d0(void* p) { return true; }

extern "C" void* fn_021710d8(const void*) { return 0; }

extern "C" bool fn_021710e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021710f4(void*) {}

extern "C" void* fn_021710f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02171100(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_021711d0, Token, data_1048804c, data_10488048,
                            data_100351f4, Token, data_104877bc, data_104877c0, data_100351e4,
                            Pointer, data_1048739c, data_104873a0, data_100351d4, Token,
                            data_10487388, data_10487384, data_100351c4, Token, data_10487130,
                            data_10487158, data_100351b4, Pointer, data_10485ed4, data_10486d3c,
                            data_100351a4, Token, data_10485ed0, data_10486d38, data_10035194);

extern "C" bool fn_021711d0(const void*, const RuntimeTag* other) {
    return RuntimeType_021711d0::isDerivedFrom(other);
}
