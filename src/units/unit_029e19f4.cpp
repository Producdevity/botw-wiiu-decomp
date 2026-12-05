#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029e1220(void* p) { return false; }

extern "C" bool fn_029e1228(void* p) { return false; }

extern "C" bool fn_029e1234(void* p) { return true; }

extern "C" void fn_029df1c0(void* object, unsigned flags);

extern "C" void fn_029e12f8(void* object, unsigned flags) {
    teardown::destroy<fn_029df1c0, 0, 0>(object, flags);
}

extern "C" unsigned char data_10183bdc[];

extern "C" unsigned char data_10183bd4[];

extern "C" unsigned char data_10183bec[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029df368(void*);

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_029e1944(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_029df368(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10183bdc;
            fn_030ff774(self, (char*)self + 36, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10183bd4;
        }
        fn_030ff7a8(self, (char*)self + 40, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10183bdc;
        key.string = (const char*)data_10183bec;
    }
    fn_030ff7a8(self, (char*)self + 44, &key);
}

extern "C" void fn_029e19e0(int value, void* object, float x) {
    *(float*)((char*)object + 3972) = x;
    *(int*)((char*)object + 3980) = 2;
    *(int*)((char*)object + 3984) = 2;
}
