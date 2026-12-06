typedef unsigned char u8;

typedef int s32;

extern "C" void fn_0355bca0(void*);

extern "C" void fn_0355bd44(void*);

namespace {
struct FlagGateTarget {
    char unknown_0[0x60];
    u8 flag_60;
};
} // namespace

extern "C" void fn_0355bde8(void* object) {
    if (static_cast<FlagGateTarget*>(object)->flag_60 != 0) {
        fn_0355bca0(object);
        fn_0355bd44(object);
    }
}

extern "C" void fn_0355be2c(void* p) { *((unsigned char*)p + 96) = 1; }

extern "C" void fn_0355be38(void* p) { *((unsigned char*)p + 96) = 0; }

extern "C" void fn_0355be44(void* p) { *((unsigned char*)p + 96) = 0; }

extern "C" unsigned data_10556368;

extern "C" float data_1055636c;

extern "C" float data_10556370;

extern "C" unsigned data_10556374;

extern "C" const float data_102e29a0;

extern "C" const float data_102e29a4;

extern "C" void fn_0355c3ac() {
    data_10556368 = 0;
    data_1055636c = data_102e29a0;
    data_10556370 = data_102e29a4;
    data_10556374 = 0x8004efu;
}
