#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" const float data_10319d70;

struct Vector3 {
    float x;
    float y;
    float z;
};

extern "C" Vector3* fn_03793f2c(Vector3* storage) {
    __schedule_barrier();
    if (storage == 0) {
        storage = static_cast<Vector3*>(fn_0308e578(12));
        if (storage == 0) {
            return storage;
        }
    }
    storage->x = data_10319d70;
    storage->y = data_10319d70;
    storage->z = data_10319d70;
    return storage;
}

extern "C" void* fn_030e9980(void* storage, const void* source);

extern "C" const unsigned char data_10319db0[];

extern "C" void* fn_0379468c(void* storage, const void* source) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_030e9980(storage, source);
    *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(storage) + 12) =
        data_10319db0;
    return storage;
}

extern "C" unsigned data_1057f3fc;

extern "C" float data_1057f400;

extern "C" float data_1057f404;

extern "C" unsigned data_1057f408;

extern "C" const float data_10319da8;

extern "C" const float data_10319dac;

extern "C" void fn_037948ac() {
    data_1057f3fc = 0;
    data_1057f400 = data_10319da8;
    data_1057f404 = data_10319dac;
    data_1057f408 = 0x8004efu;
}

extern "C" bool fn_037948ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_037948f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03794904(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03794910(void* p) { return false; }

extern "C" bool fn_03794918(void* p) { return false; }

extern "C" bool fn_03794920(void* p) { return true; }

extern "C" bool fn_03794928(void* p) { return true; }

extern "C" bool fn_0379493c(void* p) { return false; }

extern "C" bool fn_03794944(void* p) { return false; }

extern "C" bool fn_0379494c(void* p) { return true; }

extern "C" void* fn_03794958(void*, void*) { return 0; }

extern "C" int fn_03794960(const void*) { return 0; }

extern "C" bool fn_03794968(void* p) { return true; }

extern "C" void* fn_03794970(const void*) { return 0; }

extern "C" bool fn_03794978(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0379498c(void*) {}

extern "C" void* fn_03794990(const void*, unsigned int) { return 0; }
