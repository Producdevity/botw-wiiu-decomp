#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_0207a9a4(void* p) { return *(unsigned*)(*(char**)((char*)p + 72) + 0); }

extern "C" unsigned fn_0207a9b0(void* p) { return *(unsigned*)(*(char**)((char*)p + 76) + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021d2360(void*, const void*);

extern "C" unsigned char data_1000dbb4[];

extern "C" void* fn_0207a9bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_021d2360(storage, arg);
    *(const void**)((char*)storage + 12) = data_1000dbb4;
    return storage;
}

extern "C" void fn_021d2430(void* object, unsigned flags);

extern "C" void fn_0207aa20(void* object, unsigned flags) {
    teardown::destroy<fn_021d2430, 0, 0>(object, flags);
}

extern "C" unsigned data_1049b928;

extern "C" float data_1049b92c;

extern "C" float data_1049b930;

extern "C" unsigned data_1049b934;

extern "C" const float data_1000dbac;

extern "C" const float data_1000dbb0;

extern "C" void fn_0207ade4() {
    data_1049b928 = 0;
    data_1049b92c = data_1000dbac;
    data_1049b930 = data_1000dbb0;
    data_1049b934 = 0x8004efu;
}

extern "C" bool fn_0207ae24(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207ae30(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207ae3c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0207ae48(void*) { return false; }

extern "C" bool fn_0207ae50(void*) { return false; }

extern "C" bool fn_0207ae58(void*) { return true; }

extern "C" bool fn_0207ae60(void*) { return false; }

extern "C" bool fn_0207ae68(void*) { return false; }

extern "C" bool fn_0207ae70(void*) { return true; }

extern "C" void fn_0207ae78(void*) {}

extern "C" void* fn_0207ae7c(void*, void*) { return 0; }

extern "C" int fn_0207ae84(const void*) { return 0; }

extern "C" bool fn_0207ae8c(void*, void*, void*) { return true; }

extern "C" void* fn_0207ae94(const void*) { return 0; }

extern "C" bool fn_0207ae9c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207aeb0(void*) {}

extern "C" void* fn_0207aeb4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207aebc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486f44, data_10486f48, data_1000db84, Pointer,
                            data_10486f38, data_10486f3c, data_1000db74, Pointer, data_10485ed4,
                            data_10486d3c, data_1000db64, Pointer, data_10485ed0, data_10486d38,
                            data_1000db54);

extern "C" bool fn_0207aec4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
