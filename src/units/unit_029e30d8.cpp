extern "C" bool fn_029e2f98(void* p) { return false; }

extern "C" bool fn_029e2fa0(void* p) { return false; }

extern "C" bool fn_029e2fac(void* p) { return true; }

extern "C" void* fn_029e2fb8(void* p) { return (char*)p + 16; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029c84d4(void*, const void*);

extern "C" unsigned char data_10183fcc[];

extern "C" void* fn_029e2fc0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(176);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029c84d4(storage, a);
    *(const void**)((char*)storage + 16) = data_10183fcc;
    *(unsigned char*)((char*)storage + 172) = 0;
    *(unsigned char*)((char*)storage + 173) = 0;
    return storage;
}

typedef signed char s8;

extern "C" void fn_029c875c(void*);

extern "C" void fn_029c9284(void*);

namespace {
struct FlagPairTarget {
    char unknown_0[0xAC];
    s8 flag_ac;
    s8 flag_ad;
};
} // namespace

extern "C" void fn_029e3030(void* object) {
    fn_029c875c(object);
    static_cast<FlagPairTarget*>(object)->flag_ac = 1;
    static_cast<FlagPairTarget*>(object)->flag_ad = 0;
    fn_029c9284(object);
}

extern "C" unsigned data_104fb4d0;

extern "C" float data_104fb4d4;

extern "C" float data_104fb4d8;

extern "C" unsigned data_104fb4dc;

extern "C" const float data_10183fc4;

extern "C" const float data_10183fc8;

extern "C" void fn_029e30d8() {
    data_104fb4d0 = 0;
    data_104fb4d4 = data_10183fc4;
    data_104fb4d8 = data_10183fc8;
    data_104fb4dc = 0x8004efu;
}
