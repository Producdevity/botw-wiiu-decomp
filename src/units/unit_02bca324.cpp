#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_02bc9edc(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02bc9ee4(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" int data_101b90cc;

extern "C" int data_101b92cc;

extern "C" void fn_02bca8ec(void*, void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02bc9f24(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(240);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02bca8ec(storage, (void*)a);
    *(const void**)((char*)storage + 12) = &data_101b90cc;
    *(const void**)((char*)storage + 20) = &data_101b92cc;
    *(unsigned*)((char*)storage + 192) = 0;
    *(unsigned*)((char*)storage + 196) = 0;
    *(unsigned*)((char*)storage + 200) = 0;
    *(unsigned*)((char*)storage + 204) = 0;
    *(unsigned*)((char*)storage + 208) = 0;
    *(unsigned*)((char*)storage + 212) = 0;
    *(unsigned*)((char*)storage + 216) = 0;
    *(unsigned*)((char*)storage + 220) = 0;
    *(unsigned*)((char*)storage + 224) = 0;
    *(unsigned*)((char*)storage + 228) = 0;
    *(unsigned*)((char*)storage + 232) = 0;
    *(unsigned*)((char*)storage + 236) = 0;
    return storage;
}

extern "C" float fn_02bca294(void* p) { return *(float*)(*(char**)((char*)p + 192) + 0); }

extern "C" float fn_02bca2a0(void* p) { return *(float*)(*(char**)((char*)p + 196) + 0); }

extern "C" float fn_02bca2ac(void* p) { return *(float*)(*(char**)((char*)p + 200) + 0); }

extern "C" float fn_02bca2b8(void* p) { return *(float*)(*(char**)((char*)p + 204) + 0); }

extern "C" float fn_02bca2c4(void* p) { return *(float*)(*(char**)((char*)p + 208) + 0); }

extern "C" float fn_02bca2d0(void* p) { return *(float*)(*(char**)((char*)p + 212) + 0); }

extern "C" float fn_02bca2dc(void* p) { return *(float*)(*(char**)((char*)p + 216) + 0); }

extern "C" float fn_02bca2e8(void* p) { return *(float*)(*(char**)((char*)p + 220) + 0); }

extern "C" float fn_02bca2f4(void* p) { return *(float*)(*(char**)((char*)p + 224) + 0); }

extern "C" float fn_02bca300(void* p) { return *(float*)(*(char**)((char*)p + 228) + 0); }

extern "C" float fn_02bca30c(void* p) { return *(float*)(*(char**)((char*)p + 232) + 0); }

extern "C" unsigned char fn_02bca318(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 236) + 0);
}

extern "C" unsigned data_1050e920;

extern "C" float data_1050e924;

extern "C" float data_1050e928;

extern "C" unsigned data_1050e92c;

extern "C" const float data_101b90c4;

extern "C" const float data_101b90c8;

extern "C" void fn_02bca324() {
    data_1050e920 = 0;
    data_1050e924 = data_101b90c4;
    data_1050e928 = data_101b90c8;
    data_1050e92c = 0x8004efu;
}

extern "C" bool fn_02bca410(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02bca454(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bca460(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bca46c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bca478(void*) { return false; }

extern "C" bool fn_02bca480(void*) { return false; }

extern "C" bool fn_02bca488(void* p) { return true; }

extern "C" bool fn_02bca490(void* p) { return false; }

extern "C" bool fn_02bca498(void* p) { return false; }

extern "C" bool fn_02bca4a0(void*) { return true; }

extern "C" void fn_02bca4a8(void*) {}

extern "C" void* fn_02bca4ac(void*, void*) { return 0; }

extern "C" int fn_02bca4b4(const void*) { return 0; }

extern "C" bool fn_02bca4bc(void*, void*, void*) { return true; }

extern "C" void* fn_02bca4c4(const void*) { return 0; }

extern "C" bool fn_02bca4cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bca4e0(void*) {}

extern "C" void* fn_02bca4e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bca67c(void*, const void*) { return true; }

extern "C" bool fn_02bca684(void* p) { return true; }

extern "C" bool fn_02bca68c(void* p) { return true; }

extern "C" bool fn_02bca698(void* p) { return false; }

extern "C" bool fn_02bca6a4(void* p) { return true; }
