typedef int s32;

typedef float f32;

namespace {
struct Inner {
    unsigned char unknown_0[0x44];
    void* target;
};

struct Owner {
    unsigned char unknown_0[0x398];
    Inner* inner;
};
} // namespace

extern "C" void fn_03b9fe0c(void*, int, float);

extern "C" s32 fn_0359c048(void* object, s32 index, f32 value) {
    Inner* inner = ((Owner*)object)->inner;
    if (inner != 0) {
        void* target = inner->target;
        if (target != 0) {
            fn_03b9fe0c(target, index, value);
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_03b9fc80(void*, unsigned int, int);

namespace {
struct Slots {
    char unknown_0[0x44];
    void* target;
};

struct SlotsTargetForwardTarget {
    char unknown_0[0x398];
    Slots* slots;
};
} // namespace

extern "C" s32 fn_0359c098(void* object, unsigned int index, int value) {
    Slots* slots = static_cast<SlotsTargetForwardTarget*>(object)->slots;

    if (slots != 0) {
        void* target = slots->target;
        if (target != 0) {
            fn_03b9fc80(target, index, value);
            return 1;
        }
    }
    return 0;
}

extern "C" int fn_0359c1d0(char* self) {
    if (!self)
        return 0;
    int value = *(int*)(self + 76);
    if (value != 0)
        return value;
    return 0;
}

extern "C" void* fn_03bb14c0();

extern "C" f32 data_102e8934;

namespace {
struct Settings {
    char unknown_0[0x20];
    f32 value;
};
} // namespace

extern "C" f32 fn_0359c4d8(void* object) {
    Settings* settings;

    settings = (Settings*)fn_03bb14c0();
    if (settings == 0) {
        return data_102e8934;
    }
    return settings->value;
}
