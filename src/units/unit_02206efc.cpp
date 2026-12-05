#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02231678(void*, const void*);

extern "C" unsigned char data_10052e2c[];

extern "C" void* fn_02206dfc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_02231678(storage, arg);
    *(const void**)((char*)storage + 12) = data_10052e2c;
    return storage;
}

extern "C" void fn_022316e4(void* object, unsigned flags);

extern "C" void fn_02206e60(void* object, unsigned flags) {
    teardown::destroy<fn_022316e4, 0, 0>(object, flags);
}

extern "C" unsigned data_104ac438;

extern "C" float data_104ac43c;

extern "C" float data_104ac440;

extern "C" unsigned data_104ac444;

extern "C" const float data_10052e24;

extern "C" const float data_10052e28;

extern "C" void fn_02206efc() {
    data_104ac438 = 0;
    data_104ac43c = data_10052e24;
    data_104ac440 = data_10052e28;
    data_104ac444 = 0x8004efu;
}

extern "C" bool fn_02206f3c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02206f48(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02206f54(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02206f60(void*) { return false; }

extern "C" bool fn_02206f68(void*) { return false; }

extern "C" bool fn_02206f70(void* p) { return true; }

extern "C" bool fn_02206f78(void* p) { return false; }

extern "C" bool fn_02206f80(void* p) { return false; }

extern "C" bool fn_02206f88(void*) { return true; }

extern "C" void fn_02206f90(void*) {}

extern "C" void* fn_02206f94(void*, void*) { return 0; }

extern "C" int fn_02206f9c(const void*) { return 0; }

extern "C" bool fn_02206fa4(void*, void*, void*) { return true; }

extern "C" void* fn_02206fac(const void*) { return 0; }

extern "C" bool fn_02206fb4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02206fc8(void*) {}

extern "C" void* fn_02206fcc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02206fd4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488ae8, data_10488aec, data_10052e14, Pointer,
                            data_10487920, data_1048791c, data_10052e04, Pointer, data_10485ed4,
                            data_10486d3c, data_10052df4, Pointer, data_10485ed0, data_10486d38,
                            data_10052de4);

extern "C" bool fn_02206fdc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
