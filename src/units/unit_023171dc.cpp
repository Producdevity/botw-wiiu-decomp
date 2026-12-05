#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10083a7c[];

extern "C" void* fn_02316fb0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10083a7c;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231701c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02317070(void*, void*) { return true; }

extern "C" void fn_02317078(void* p) { *((unsigned char*)p + 16) = 0; }

extern "C" void fn_023171d4(void*) {}

extern "C" bool fn_02317404(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02317410(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231741c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02317428(void*) { return false; }

extern "C" bool fn_02317430(void*) { return false; }

extern "C" bool fn_02317438(void* p) { return true; }

extern "C" bool fn_02317440(void* p) { return false; }

extern "C" bool fn_02317448(void* p) { return false; }

extern "C" bool fn_02317450(void*) { return true; }

extern "C" void fn_02317458(void*) {}

extern "C" void* fn_0231745c(void*, void*) { return 0; }

extern "C" int fn_02317464(const void*) { return 0; }

extern "C" bool fn_0231746c(void*, void*, void*) { return true; }

extern "C" void* fn_02317474(const void*) { return 0; }

extern "C" bool fn_0231747c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02317490(void*) {}

extern "C" void* fn_02317494(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231749c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d20, data_10489d24, data_10083a44, Token,
                            data_10485ed4, data_10486d3c, data_10083a34, Token, data_10485ed0,
                            data_10486d38, data_10083a24);

extern "C" bool fn_023174a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
