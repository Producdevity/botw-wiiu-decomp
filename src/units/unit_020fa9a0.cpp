#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020fc9b8(void*, const void*);

extern "C" unsigned char data_1001ff50[];

extern "C" void* fn_020fa8bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(136);
        if (!storage)
            return storage;
    }
    fn_020fc9b8(storage, arg);
    *(const void**)((char*)storage + 12) = data_1001ff50;
    return storage;
}

extern "C" unsigned data_1049f3f8;

extern "C" float data_1049f3fc;

extern "C" float data_1049f400;

extern "C" unsigned data_1049f404;

extern "C" const float data_1001ff48;

extern "C" const float data_1001ff4c;

extern "C" void fn_020fa9a0() {
    data_1049f3f8 = 0;
    data_1049f3fc = data_1001ff48;
    data_1049f400 = data_1001ff4c;
    data_1049f404 = 0x8004efu;
}

extern "C" bool fn_020fa9e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020fa9ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020fa9f8(void*) { return false; }

extern "C" bool fn_020faa00(void*) { return false; }

extern "C" bool fn_020faa08(void* p) { return true; }

extern "C" bool fn_020faa10(void* p) { return false; }

extern "C" bool fn_020faa18(void* p) { return false; }

extern "C" bool fn_020faa20(void*) { return true; }

extern "C" void fn_020faa28(void*) {}

extern "C" void* fn_020faa2c(void*, void*) { return 0; }

extern "C" int fn_020faa34(const void*) { return 0; }

extern "C" bool fn_020faa3c(void*, void*, void*) { return true; }

extern "C" void* fn_020faa44(const void*) { return 0; }

extern "C" bool fn_020faa4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020faa60(void*) {}

extern "C" void* fn_020faa64(const void*, unsigned int) { return 0; }

extern "C" bool fn_020faa6c(void*, const void*) { return true; }

extern "C" bool fn_020faa74(const unsigned char*) { return false; }

extern "C" float fn_020faa7c(void* p) { return *(float*)(*(char**)((char*)p + 28) + 0); }
