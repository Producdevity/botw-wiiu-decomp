extern "C" bool fn_02a0ec9c(void* p) { return false; }

extern "C" int fn_02a07b98(void* self);

extern "C" void fn_030bb668(void* state);

extern "C" void fn_030bb69c(void* state);

extern "C" bool fn_0378da88(void* context);

namespace {
struct LockStateOwner {
    char unknown_0[0x1C];
    char lock[1];
    char unknown_1d[0x267];
    char state[1];
    char unknown_285[0xB];
    void* child;
};
} // namespace

extern "C" int fn_02a0f520(char* object) {
    char* lock = reinterpret_cast<LockStateOwner*>(object)->lock;
    fn_030bb668(lock);
    if (fn_0378da88(reinterpret_cast<LockStateOwner*>(object)->state) != 0) {
        void* child = reinterpret_cast<LockStateOwner*>(object)->child;
        if (child != 0) {
            int result = fn_02a07b98(child);
            fn_030bb69c(lock);
            return result;
        }
    }
    fn_030bb69c(lock);
    return 0;
}

namespace {
struct InferredObject {
    unsigned char unknown_0[2020];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_02a10068(const void* raw) {
    const InferredObject* object = static_cast<const InferredObject*>(raw);
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

extern "C" void fn_03c6fe5c(void*, int);

extern "C" void fn_02a104d8(int value, void* object) {
    int sum = value + 192;
    fn_03c6fe5c(object, sum);
}

extern "C" void fn_02a104e8(int value, void* object) {
    int sum = value + 240;
    fn_03c6fe5c(object, sum);
}

extern "C" int fn_02a084c0(void*);

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" bool fn_0378da88(void*);

extern "C" int fn_02a10e1c(char* object) {
    char* lock = reinterpret_cast<LockStateOwner*>(object)->lock;
    fn_030bb668(lock);
    if (fn_0378da88(reinterpret_cast<LockStateOwner*>(object)->state) != 0) {
        void* child = reinterpret_cast<LockStateOwner*>(object)->child;
        if (child != 0) {
            int result = fn_02a084c0(child);
            fn_030bb69c(lock);
            return result;
        }
    }
    fn_030bb69c(lock);
    return 0;
}
