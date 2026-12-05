#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102a7c20[];

extern "C" void* fn_032c805c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_102a7c20;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032c80c0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032c8114(void*, void*) { return true; }

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_0344a570(void*);

extern "C" void* fn_037966a8(void*);

extern "C" void fn_032c8204(void** slot) {
    void* actor = fn_037966a8(*slot);
    if ((actor != 0) && (fn_0344a570(actor) != 0)) {
        fn_030ea2cc(slot);
    }
}

extern "C" unsigned data_1054d28c;

extern "C" float data_1054d290;

extern "C" float data_1054d294;

extern "C" unsigned data_1054d298;

extern "C" const float data_102a7c18;

extern "C" const float data_102a7c1c;

extern "C" void fn_032c82d4() {
    data_1054d28c = 0;
    data_1054d290 = data_102a7c18;
    data_1054d294 = data_102a7c1c;
    data_1054d298 = 0x8004efu;
}

extern "C" bool fn_032c8314(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032c8320(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032c832c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032c8338(void*) { return false; }

extern "C" bool fn_032c8340(void*) { return false; }

extern "C" bool fn_032c8348(void* p) { return true; }

extern "C" bool fn_032c8350(void* p) { return false; }

extern "C" bool fn_032c8358(void* p) { return false; }

extern "C" bool fn_032c8360(void*) { return true; }

extern "C" void fn_032c8368(void*) {}

extern "C" void* fn_032c836c(void*, void*) { return 0; }

extern "C" int fn_032c8374(const void*) { return 0; }

extern "C" bool fn_032c837c(void*, void*, void*) { return true; }

extern "C" void* fn_032c8384(const void*) { return 0; }

extern "C" bool fn_032c838c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032c83a0(void*) {}

extern "C" void* fn_032c83a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_032c83ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fdc8, data_10492cd8, data_102a7bf8, Token,
                            data_10485ed4, data_10486d3c, data_102a7be8, Token, data_10485ed0,
                            data_10486d38, data_102a7bd8);

extern "C" bool fn_032c83b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
