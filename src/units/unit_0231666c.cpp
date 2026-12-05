#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100837cc[];

extern "C" void* fn_02316450(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100837cc;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023164bc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_02316510(void* p) { *((unsigned char*)p + 16) = 0; }

extern "C" bool fn_02316894(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023168a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023168ac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023168b8(void*) { return false; }

extern "C" bool fn_023168c0(void*) { return false; }

extern "C" bool fn_023168c8(void* p) { return true; }

extern "C" bool fn_023168d0(void*, void*) { return true; }

extern "C" void fn_023168d8(void*) {}

extern "C" bool fn_023168e0(void* p) { return false; }

extern "C" bool fn_023168e8(void* p) { return false; }

extern "C" bool fn_023168f0(void*) { return true; }

extern "C" void fn_023168f8(void*) {}

extern "C" void* fn_023168fc(void*, void*) { return 0; }

extern "C" int fn_02316904(const void*) { return 0; }

extern "C" bool fn_0231690c(void*, void*, void*) { return true; }

extern "C" void* fn_02316914(const void*) { return 0; }

extern "C" bool fn_0231691c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02316930(void*) {}

extern "C" void* fn_02316934(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231693c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d10, data_10489d14, data_10083794, Token,
                            data_10485ed4, data_10486d3c, data_10083784, Token, data_10485ed0,
                            data_10486d38, data_10083774);

extern "C" bool fn_02316944(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
