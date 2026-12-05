#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0230b068(void* object, unsigned flags);

extern "C" void fn_0227c758(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0230b068, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02437f54(void*, const void*);

extern "C" unsigned char data_1006b3a4[];

extern "C" void* fn_0227c7ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(100);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02437f54(storage, a);
    *(const void**)((char*)storage + 12) = data_1006b3a4;
    *(unsigned*)((char*)storage + 96) = 0;
    return storage;
}

extern "C" bool fn_0227cb3c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0227cb48(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0227cb54(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0227cb60(void*) { return false; }

extern "C" bool fn_0227cb68(void*) { return false; }

extern "C" bool fn_0227cb70(void* p) { return true; }

extern "C" bool fn_0227cb78(void*, void*) { return true; }

extern "C" bool fn_0227cb80(void* p) { return false; }

extern "C" bool fn_0227cb88(void* p) { return false; }

extern "C" bool fn_0227cb90(void*) { return true; }

extern "C" void fn_0227cb98(void*) {}

extern "C" void* fn_0227cb9c(void*, void*) { return 0; }

extern "C" int fn_0227cba4(const void*) { return 0; }

extern "C" bool fn_0227cbac(void*, void*, void*) { return true; }

extern "C" void* fn_0227cbb4(const void*) { return 0; }

extern "C" bool fn_0227cbbc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0227cbd0(void*) {}

extern "C" void* fn_0227cbd4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0227cbdc(void*, const void*) { return true; }

extern "C" bool fn_0227cc48(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104893fc, data_104893f8, data_1006b364, Pointer,
                            data_10489210, data_1048920c, data_1006b354, Pointer, data_10487130,
                            data_10487158, data_1006b344, Token, data_10485ed4, data_10486d3c,
                            data_1006b334, Token, data_10485ed0, data_10486d38, data_1006b324);

extern "C" bool fn_0227cc50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
