extern "C" void fn_02a07648(int a0) {}

extern "C" void fn_02a0764c(int a0) {}

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

namespace {
struct LockedValueOwner {
    char unknown_0[0x14];
    char lock[0x490];
    int value;
};
} // namespace

extern "C" int fn_02a07b98(void* self) {
    void* lock = static_cast<LockedValueOwner*>(self)->lock;
    int* field = &static_cast<LockedValueOwner*>(self)->value;
    int value;
    fn_030bb668(lock);
    value = *field;
    fn_030bb69c(lock);
    return value;
}
