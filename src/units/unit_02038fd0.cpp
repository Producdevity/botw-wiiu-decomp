typedef int s32;

extern "C" s32 fn_02b6adf0(s32, s32);

extern "C" s32 fn_03394870(s32, s32);

extern "C" void fn_02037840(s32 object, s32 count) {
    if (count >= 2 && fn_03394870(object, 0xC2CB78AD) != 0) {
        fn_02b6adf0(object, count);
    }
}

extern "C" void fn_020372e8(void*, void*);

extern "C" void fn_02af63ec(void*, void*);

namespace {
struct SubObjectOwner {
    char unknown_0[0xE8C];
    char sub_object;
};
} // namespace

extern "C" void fn_02037fb8(void* object, void* context) {
    fn_02af63ec(object, context);
    fn_020372e8(&static_cast<SubObjectOwner*>(object)->sub_object, context);
}

extern "C" void fn_02037438(void*, void*);

extern "C" void fn_0379c0c0(void*, void*);

extern "C" void fn_02037ffc(void* object, void* context) {
    fn_0379c0c0(object, context);
    fn_02037438(&static_cast<SubObjectOwner*>(object)->sub_object, context);
}

extern "C" bool fn_02039538(void*) { return false; }

extern "C" bool fn_02039544(void*) { return false; }

extern "C" bool fn_0203954c(void*) { return false; }

extern "C" bool fn_0203955c(void*) { return false; }

extern "C" const float data_10007320;

extern "C" float fn_02039648(void* p) { return data_10007320; }
