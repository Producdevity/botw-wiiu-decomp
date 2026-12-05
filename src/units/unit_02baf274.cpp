#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" int data_101b63d4;

extern "C" int data_101b655c;

extern "C" void fn_02bac440(void*, void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02baea94(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(216);
        if (!storage)
            return storage;
    }
    fn_02bac440(storage, (void*)arg);
    *(const void**)((char*)storage + 12) = &data_101b63d4;
    *(const void**)((char*)storage + 20) = &data_101b655c;
    *(unsigned*)((char*)storage + 192) = 0;
    *(unsigned*)((char*)storage + 196) = 0;
    *(unsigned*)((char*)storage + 200) = 0;
    *(unsigned*)((char*)storage + 204) = 0;
    *(unsigned*)((char*)storage + 208) = 0;
    *(unsigned*)((char*)storage + 212) = 0;
    return storage;
}

extern "C" unsigned data_1050e56c;

extern "C" float data_1050e570;

extern "C" float data_1050e574;

extern "C" unsigned data_1050e578;

extern "C" const float data_101b63cc;

extern "C" const float data_101b63d0;

extern "C" void fn_02baf274() {
    data_1050e56c = 0;
    data_1050e570 = data_101b63cc;
    data_1050e574 = data_101b63d0;
    data_1050e578 = 0x8004efu;
}

extern "C" bool fn_02baf354(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02baf398(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02baf3a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02baf3b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02baf3bc(void*) { return false; }

extern "C" bool fn_02baf3c4(void*) { return false; }

extern "C" bool fn_02baf3cc(void* p) { return true; }

extern "C" bool fn_02baf3d4(void* p) { return false; }

extern "C" bool fn_02baf3dc(void* p) { return false; }

extern "C" bool fn_02baf3e4(void*) { return true; }

extern "C" void fn_02baf3ec(void*) {}

extern "C" void* fn_02baf3f0(void*, void*) { return 0; }

extern "C" int fn_02baf3f8(const void*) { return 0; }

extern "C" bool fn_02baf400(void*, void*, void*) { return true; }

extern "C" void* fn_02baf408(const void*) { return 0; }

extern "C" bool fn_02baf410(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02baf424(void*) {}

extern "C" void* fn_02baf428(const void*, unsigned int) { return 0; }

extern "C" bool fn_02baf5c0(void*, const void*) { return true; }

extern "C" bool fn_02baf5c8(void* p) { return true; }

extern "C" bool fn_02baf5d0(void* p) { return true; }

extern "C" bool fn_02baf5dc(void* p) { return true; }
