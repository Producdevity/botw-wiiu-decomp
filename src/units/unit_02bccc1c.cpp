#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" const float data_101b9378;

extern "C" float fn_02bcc274(void* p) { return data_101b9378; }

extern "C" const float data_101b937c;

extern "C" float fn_02bcc280(void* p) { return data_101b937c; }

extern "C" const float data_101b9380;

extern "C" float fn_02bcc28c(void* p) { return data_101b9380; }

extern "C" const float data_101b9384;

extern "C" float fn_02bcc298(void* p) { return data_101b9384; }

extern "C" const float data_101b9388;

extern "C" float fn_02bcc2a4(void* p) { return data_101b9388; }

extern "C" const float data_101b9334;

extern "C" float fn_02bcc2b0(void* p) { return data_101b9334; }

extern "C" bool fn_02bcc2bc(void* p) { return false; }

extern "C" int data_101b96ac;

extern "C" int data_101b98ac;

extern "C" void fn_02bca8ec(void*, void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02bcc2c4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(256);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02bca8ec(storage, (void*)a);
    *(const void**)((char*)storage + 12) = &data_101b96ac;
    *(const void**)((char*)storage + 20) = &data_101b98ac;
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
    *(unsigned*)((char*)storage + 240) = 0;
    *(unsigned*)((char*)storage + 244) = 0;
    *(unsigned*)((char*)storage + 248) = 0;
    *(unsigned*)((char*)storage + 252) = 0;
    return storage;
}

namespace {
struct ValidatedSourceCopy {
    char unknown_0[0xC0];
    int* source_c0;
    char unknown_c4[0x38];
    int value_fc;
};
} // namespace

extern "C" int fn_02c10774(int value);

extern "C" void fn_02bcc87c(void* object) {
    ValidatedSourceCopy* view = static_cast<ValidatedSourceCopy*>(object);
    int value = *view->source_c0;
    view->value_fc = value;
    if (fn_02c10774(value) == 0) {
        view->value_fc = 0;
    }
}

extern "C" float fn_02bccb80(void* p) { return *(float*)(*(char**)((char*)p + 196) + 0); }

extern "C" float fn_02bccb8c(void* p) { return *(float*)(*(char**)((char*)p + 200) + 0); }

extern "C" float fn_02bccb98(void* p) { return *(float*)(*(char**)((char*)p + 204) + 0); }

extern "C" float fn_02bccba4(void* p) { return *(float*)(*(char**)((char*)p + 208) + 0); }

extern "C" float fn_02bccbb0(void* p) { return *(float*)(*(char**)((char*)p + 212) + 0); }

extern "C" float fn_02bccbbc(void* p) { return *(float*)(*(char**)((char*)p + 216) + 0); }

extern "C" float fn_02bccbc8(void* p) { return *(float*)(*(char**)((char*)p + 220) + 0); }

extern "C" float fn_02bccbd4(void* p) { return *(float*)(*(char**)((char*)p + 224) + 0); }

extern "C" float fn_02bccbe0(void* p) { return *(float*)(*(char**)((char*)p + 228) + 0); }

extern "C" float fn_02bccbec(void* p) { return *(float*)(*(char**)((char*)p + 232) + 0); }

extern "C" float fn_02bccbf8(void* p) { return *(float*)(*(char**)((char*)p + 240) + 0); }

extern "C" float fn_02bccc04(void* p) { return *(float*)(*(char**)((char*)p + 236) + 0); }

extern "C" unsigned char fn_02bccc10(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 248) + 0);
}

extern "C" unsigned data_1050e940;

extern "C" float data_1050e944;

extern "C" float data_1050e948;

extern "C" unsigned data_1050e94c;

extern "C" const float data_101b96a4;

extern "C" const float data_101b96a8;

extern "C" void fn_02bccc1c() {
    data_1050e940 = 0;
    data_1050e944 = data_101b96a4;
    data_1050e948 = data_101b96a8;
    data_1050e94c = 0x8004efu;
}

extern "C" bool fn_02bccd08(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bccd4c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02bccd90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bccd9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bccda8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bccdb4(void*) { return false; }

extern "C" bool fn_02bccdbc(void*) { return false; }

extern "C" bool fn_02bccdc4(void* p) { return true; }

extern "C" bool fn_02bccdcc(void* p) { return false; }

extern "C" bool fn_02bccdd4(void* p) { return false; }

extern "C" bool fn_02bccddc(void*) { return true; }

extern "C" void fn_02bccde4(void*) {}

extern "C" void* fn_02bccde8(void*, void*) { return 0; }

extern "C" int fn_02bccdf0(const void*) { return 0; }

extern "C" bool fn_02bccdf8(void*, void*, void*) { return true; }

extern "C" void* fn_02bcce00(const void*) { return 0; }

extern "C" bool fn_02bcce08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bcce1c(void*) {}

extern "C" void* fn_02bcce20(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bcd148(void*, const void*) { return true; }

extern "C" bool fn_02bcd150(void* p) { return true; }

extern "C" bool fn_02bcd158(void* p) { return true; }

extern "C" bool fn_02bcd164(void* p) { return false; }
