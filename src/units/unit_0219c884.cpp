#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003c744[];

extern "C" void* fn_0219c7a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003c744;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0219c80c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" int fn_0219c860(void* self) {
    char* obj = *(char**)self;
    *(unsigned int*)(obj + 868) &= ~0x20u;
    return 1;
}

extern "C" bool fn_0219c878(void*, void*) { return true; }

extern "C" unsigned data_104a7540;

extern "C" float data_104a7544;

extern "C" float data_104a7548;

extern "C" unsigned data_104a754c;

extern "C" const float data_1003c73c;

extern "C" const float data_1003c740;

extern "C" void fn_0219c884() {
    data_104a7540 = 0;
    data_104a7544 = data_1003c73c;
    data_104a7548 = data_1003c740;
    data_104a754c = 0x8004efu;
}

extern "C" bool fn_0219c8c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0219c8d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0219c8dc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0219c8e8(void*) { return false; }

extern "C" bool fn_0219c8f0(void*) { return false; }

extern "C" void fn_0219c8fc(void*) {}

extern "C" bool fn_0219c900(void* p) { return false; }

extern "C" bool fn_0219c908(void* p) { return false; }

extern "C" bool fn_0219c910(void*) { return true; }

extern "C" void fn_0219c918(void*) {}

extern "C" void* fn_0219c91c(void*, void*) { return 0; }

extern "C" int fn_0219c924(const void*) { return 0; }

extern "C" bool fn_0219c92c(void*, void*, void*) { return true; }

extern "C" void* fn_0219c934(const void*) { return 0; }

extern "C" bool fn_0219c93c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0219c950(void*) {}

extern "C" void* fn_0219c954(const void*, unsigned int) { return 0; }

extern "C" bool fn_0219c960(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104882f4, data_104882f8, data_1003c72c, Token,
                            data_10485ed4, data_10486d3c, data_1003c71c, Token, data_10485ed0,
                            data_10486d38, data_1003c70c);

extern "C" bool fn_0219c968(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
