extern "C" float data_1025b220;

extern "C" void fn_03060c80(void* object, float x) {
    *(float*)((char*)object + 12) = x * data_1025b220;
}

typedef int s32;

typedef float f32;

extern "C" void fn_03060d8c(void*);

extern "C" int fn_0379253c(void*, float);

extern "C" f32 data_1025b218;

namespace {
struct TimePendingTarget {
    char unknown_0[0xC];
    f32 time;
    char unknown_10[4];
    unsigned char pending;
};

inline TimePendingTarget* fields(void* object) {
    return reinterpret_cast<TimePendingTarget*>(object);
}
} // namespace

extern "C" s32 fn_03060e78(void* object, void* unused) {
    if (fields(object)->time == data_1025b218) {
        if (fields(object)->pending != 0) {
            fields(object)->pending = 0;
            return 1;
        }
        return 0;
    }
    fn_03060d8c(object);
    if (fn_0379253c(object, fields(object)->time) != 0) {
        return 1;
    }
    return 0;
}
