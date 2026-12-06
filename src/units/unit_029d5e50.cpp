extern "C" bool fn_029d5bfc(void* p) { return false; }

extern "C" bool fn_029d5c04(void* p) { return false; }

extern "C" bool fn_029d5c10(void* p) { return true; }

extern "C" int fn_029d4c98(void);

extern "C" int fn_029d5d78(void* self) {
    char* object = (char*)self;
    if (fn_029d4c98() == 0) {
        return 0;
    }
    *(int*)(object + 0x30) = **(int**)(object + 0x18);
    return 1;
}

extern "C" void fn_029d4d34(void*);

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_10181004;

namespace {
struct SubobjectOwner {
    char unknown_0[0x18];
    char member_18[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029d5dd4(void* object) {
    Pair pair;
    fn_029d4d34(object);
    pair.second = &data_10263910;
    pair.first = &data_10181004;
    fn_030ff774(object, static_cast<SubobjectOwner*>(object)->member_18, &pair);
}

extern "C" bool fn_029d5e28(void* p) { return false; }

extern "C" bool fn_029d5e30(void* p) { return false; }

extern "C" bool fn_029d5e3c(void* p) { return true; }

extern "C" void* fn_029d5e48(void* p) { return (char*)p + 28; }

extern "C" unsigned data_104f9de0;

extern "C" float data_104f9de4;

extern "C" float data_104f9de8;

extern "C" unsigned data_104f9dec;

extern "C" const float data_10181094;

extern "C" const float data_10181098;

extern "C" void fn_029d5e50() {
    data_104f9de0 = 0;
    data_104f9de4 = data_10181094;
    data_104f9de8 = data_10181098;
    data_104f9dec = 0x8004efu;
}
