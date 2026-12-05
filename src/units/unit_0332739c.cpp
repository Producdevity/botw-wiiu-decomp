#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_102b0f4c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03326e08(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102b0f4c;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03326e9c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned data_1054df74;

extern "C" float data_1054df78;

extern "C" float data_1054df7c;

extern "C" unsigned data_1054df80;

extern "C" const float data_102b0f44;

extern "C" const float data_102b0f48;

extern "C" void fn_0332739c() {
    data_1054df74 = 0;
    data_1054df78 = data_102b0f44;
    data_1054df7c = data_102b0f48;
    data_1054df80 = 0x8004efu;
}

extern "C" void fn_033273f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03327404(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03327410(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0332741c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03327428(void* p) { return false; }

extern "C" bool fn_03327430(void* p) { return false; }

extern "C" bool fn_03327438(void* p) { return true; }

extern "C" bool fn_03327440(void* p) { return true; }

extern "C" bool fn_03327448(void* p) { return false; }

extern "C" bool fn_03327450(void* p) { return false; }

extern "C" bool fn_03327458(void* p) { return true; }

extern "C" void* fn_03327464(void*, void*) { return 0; }

extern "C" int fn_0332746c(const void*) { return 0; }

extern "C" bool fn_03327474(void* p) { return true; }

extern "C" void* fn_0332747c(const void*) { return 0; }

extern "C" bool fn_03327484(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03327498(void*) {}

extern "C" void* fn_0332749c(const void*, unsigned int) { return 0; }

extern "C" bool fn_03327658(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe24, data_10492e38, data_102b0eb8, Token,
                            data_10485ed4, data_10486d3c, data_102b0ea8, Token, data_10485ed0,
                            data_10486d38, data_102b0e98);

extern "C" bool fn_03327660(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
