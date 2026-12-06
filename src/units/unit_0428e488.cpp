typedef signed char s8;

typedef int s32;

namespace {
struct Task {
    char unknown_0[8];
    s32 (*callback)();
    s32* resultTarget;
    s32 result;
    char unknown_14[1];
    s8 finished;
};
} // namespace

extern "C" void fn_0428e428(void* object) {
    s32 (*callback)();
    s32* resultTarget;

    callback = ((Task*)object)->callback;
    ((Task*)object)->finished = 1;
    if (callback != 0) {
        callback();
    }
    resultTarget = ((Task*)object)->resultTarget;
    if (resultTarget != 0) {
        *resultTarget = ((Task*)object)->result;
    }
}
