#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023455c0(void*, const void*);

extern "C" unsigned char data_100986c8[];

extern "C" void* fn_02398dc8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023455c0(storage, a);
    *(const void**)((char*)storage + 12) = data_100986c8;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02398e38(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02398e8c(void*, void*) { return true; }

typedef int s32;

typedef float f32;

extern "C" void fn_02345624(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_100986a0;

extern "C" s32 data_100986a4;

extern "C" void fn_02398e94(void* object, void* value) {
    fn_02345624(object, value);
    fn_037946f0(object, (s32)&data_100986a4, 0, 0, 0, data_100986a0);
}

extern "C" unsigned char data_100986b4[];

extern "C" unsigned char data_100986ac[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_023fea2c(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02398fec(void* self) {
    SafeString key;
    if (true) {
        fn_023fea2c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100986b4;
        fn_030e9b44(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100986ac;
    }
    fn_030e9be0(self, (char*)self + 28, &key);
}

extern "C" bool fn_023990bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023990c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023990d4(void*) { return false; }

extern "C" bool fn_023990dc(void*) { return false; }

extern "C" bool fn_023990e4(void* p) { return true; }

extern "C" bool fn_023990ec(void* p) { return false; }

extern "C" bool fn_023990f4(void* p) { return false; }

extern "C" bool fn_023990fc(void*) { return true; }

extern "C" void fn_02399104(void*) {}

extern "C" void* fn_02399108(void*, void*) { return 0; }

extern "C" int fn_02399110(const void*) { return 0; }

extern "C" bool fn_02399118(void*, void*, void*) { return true; }

extern "C" void* fn_02399120(const void*) { return 0; }

extern "C" bool fn_02399128(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239913c(void*) {}

extern "C" void* fn_02399140(const void*, unsigned int) { return 0; }

extern "C" bool fn_02399148(void*, const void*) { return true; }
