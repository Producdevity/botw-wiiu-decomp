extern "C" bool fn_029b3018(void* p) { return false; }

typedef unsigned char u8;

typedef int s32;

extern "C" bool fn_03485c18(const void*);

namespace {
struct TargetPointerOwner {
    unsigned char unknown_0[0x50];
    void* target;
};
} // namespace

extern "C" u8 fn_029b3028(void* object_ptr) {
    TargetPointerOwner* object = static_cast<TargetPointerOwner*>(object_ptr);
    void* target = object->target;
    s32 result = 1;
    if ((target != 0) && (fn_03485c18(target) != 0)) {
        result = 0;
    }
    return result;
}

extern "C" bool fn_029b3070(void* p) { return true; }

extern "C" unsigned data_104f66f8;

extern "C" float data_104f66fc;

extern "C" float data_104f6700;

extern "C" unsigned data_104f6704;

extern "C" const float data_10179c08;

extern "C" const float data_10179c0c;

extern "C" void fn_029b3268() {
    data_104f66f8 = 0;
    data_104f66fc = data_10179c08;
    data_104f6700 = data_10179c0c;
    data_104f6704 = 0x8004efu;
}
