#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102a66ac[];

extern "C" void* fn_032ba6ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_102a66ac;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032ba718(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032ba76c(void*, void*) { return true; }

extern "C" void fn_032ba774(void* p) { *((unsigned char*)p + 16) = 0; }

extern "C" void fn_032ba83c(void*) {}

extern "C" bool fn_032ba8c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032ba8d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032ba8dc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032ba8e8(void*) { return false; }

extern "C" bool fn_032ba8f0(void*) { return false; }

extern "C" bool fn_032ba8f8(void* p) { return true; }

extern "C" bool fn_032ba900(void* p) { return false; }

extern "C" bool fn_032ba908(void* p) { return false; }

extern "C" bool fn_032ba910(void*) { return true; }

extern "C" void fn_032ba918(void*) {}

extern "C" void* fn_032ba91c(void*, void*) { return 0; }

extern "C" int fn_032ba924(const void*) { return 0; }

extern "C" bool fn_032ba92c(void*, void*, void*) { return true; }

extern "C" void* fn_032ba934(const void*) { return 0; }

extern "C" bool fn_032ba93c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032ba950(void*) {}

extern "C" void* fn_032ba954(const void*, unsigned int) { return 0; }

extern "C" bool fn_032ba95c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fda4, data_10492cb0, data_102a6694, Token,
                            data_10485ed4, data_10486d3c, data_102a6684, Token, data_10485ed0,
                            data_10486d38, data_102a6674);

extern "C" bool fn_032ba964(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
