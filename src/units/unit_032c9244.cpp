#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102a7ef0[];

extern "C" void* fn_032c8a68(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_102a7ef0;
    *(unsigned*)((char*)storage + 16) = -1;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032c8ad4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032c8b28(void*, void*) { return true; }

extern "C" void fn_032c923c(void*) {}

extern "C" unsigned data_1054d2ac;

extern "C" float data_1054d2b0;

extern "C" float data_1054d2b4;

extern "C" unsigned data_1054d2b8;

extern "C" const float data_102a7ee8;

extern "C" const float data_102a7eec;

extern "C" void fn_032c9244() {
    data_1054d2ac = 0;
    data_1054d2b0 = data_102a7ee8;
    data_1054d2b4 = data_102a7eec;
    data_1054d2b8 = 0x8004efu;
}

extern "C" bool fn_032c9284(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032c9290(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032c929c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032c92a8(void*) { return false; }

extern "C" bool fn_032c92b0(void*) { return false; }

extern "C" bool fn_032c92b8(void* p) { return true; }

extern "C" bool fn_032c92c0(void* p) { return false; }

extern "C" bool fn_032c92c8(void* p) { return false; }

extern "C" bool fn_032c92d0(void*) { return true; }

extern "C" void fn_032c92d8(void*) {}

extern "C" void* fn_032c92dc(void*, void*) { return 0; }

extern "C" int fn_032c92e4(const void*) { return 0; }

extern "C" bool fn_032c92ec(void*, void*, void*) { return true; }

extern "C" void* fn_032c92f4(const void*) { return 0; }

extern "C" bool fn_032c92fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032c9310(void*) {}

extern "C" void* fn_032c9314(const void*, unsigned int) { return 0; }

extern "C" bool fn_032c931c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fdd0, data_10492ce0, data_102a7ea4, Token,
                            data_10485ed4, data_10486d3c, data_102a7e94, Token, data_10485ed0,
                            data_10486d38, data_102a7e84);

extern "C" bool fn_032c9324(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
