#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02ba7bd8(void*, const void*);

extern "C" unsigned char data_101b499c[];

extern "C" unsigned char data_101b497c[];

extern "C" void* fn_02ba77b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(252);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02ba7bd8(storage, a);
    *(const void**)((char*)storage + 12) = data_101b499c;
    *(const void**)((char*)storage + 20) = data_101b497c;
    return storage;
}

extern "C" unsigned data_1050e250;

extern "C" float data_1050e254;

extern "C" float data_1050e258;

extern "C" unsigned data_1050e25c;

extern "C" const float data_101b4b84;

extern "C" const float data_101b4b88;

extern "C" void fn_02ba7824() {
    data_1050e250 = 0;
    data_1050e254 = data_101b4b84;
    data_1050e258 = data_101b4b88;
    data_1050e25c = 0x8004efu;
}

extern "C" bool fn_02ba7920(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ba792c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ba7938(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02ba7944(void*) { return false; }

extern "C" bool fn_02ba794c(void*) { return false; }

extern "C" bool fn_02ba7954(void* p) { return true; }

extern "C" bool fn_02ba795c(void* p) { return false; }

extern "C" bool fn_02ba7964(void*) { return true; }

extern "C" void fn_02ba796c(void*) {}

extern "C" void* fn_02ba7970(void*, void*) { return 0; }

extern "C" int fn_02ba7978(const void*) { return 0; }

extern "C" bool fn_02ba7980(void*, void*, void*) { return true; }

extern "C" void* fn_02ba7988(const void*) { return 0; }

extern "C" bool fn_02ba7990(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ba79a4(void*) {}

extern "C" void* fn_02ba79a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ba79b0(void*, const void*) { return true; }

extern "C" bool fn_02ba79b8(void* p) { return true; }

extern "C" bool fn_02ba79c0(void* p) { return true; }

extern "C" bool fn_02ba79c8(void* p) { return false; }

extern "C" int fn_02ba79d0(void* p) { return -1; }

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_02ba79dc() { return data_10549fec; }

extern "C" void* fn_02ba79e8() { return data_10549fec; }

extern "C" int fn_02ba79f4(void* p) { return 3; }

extern "C" int fn_02ba7a00(void* p) { return 3; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_02ba7a0c, Token, data_1048fc0c, data_10490570,
                            data_101b498c, Token, data_1048fc04, data_10490568, data_101b496c,
                            Pointer, data_1048fbfc, data_1049055c, data_101b495c, Token,
                            data_1048fbf8, data_10490558, data_101b494c, Token, data_1048fbdc,
                            data_10490534, data_101b493c, Pointer, data_10485ed4, data_10486d3c,
                            data_101b492c, Token, data_10485ed0, data_10486d38, data_101b491c);

extern "C" bool fn_02ba7a0c(const void*, const RuntimeTag* other) {
    return RuntimeType_02ba7a0c::isDerivedFrom(other);
}
