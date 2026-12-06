extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_031e0ff4(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" void fn_031e5afc(void*, int);

namespace {
struct Object {
    char unknown_0[0x38];
    char lock[1];
};
} // namespace

extern "C" void fn_031e28f0(void* object, void* target) {
    void* lock;

    lock = ((Object*)object)->lock;
    fn_030bb668(lock);
    fn_031e5afc(target, 1);
    fn_030bb69c(lock);
}
