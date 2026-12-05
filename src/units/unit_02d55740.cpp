extern "C" int fn_02d4a4c8() { return 1; }

extern "C" void fn_0370e494(void*, void*, int, int, void*, void*);

namespace {
struct Object {
    char padding_0[0x394];
    void* node;
};
} // namespace

extern "C" void fn_02d4b078(void* object) {
    void* node;
    void* nodeAgain;

    node = ((Object*)object)->node;
    fn_0370e494(node, node, 1, 1, 0, (void*)1);
    nodeAgain = ((Object*)object)->node;
    fn_0370e494(nodeAgain, nodeAgain, 0, 1, 0, (void*)1);
}

typedef float f32;

extern "C" int fn_02d4c9d0(void*);

extern "C" void fn_02d4c820(void*, void*);

extern "C" void fn_02d4db2c(void*, void*, int, void*, float);

extern "C" f32 data_101e4b64;

namespace {
struct Owner {
    char padding_0[0x8DC];
    unsigned int flags;
    char padding_8E0[0x20];
    unsigned char active;
};
} // namespace

extern "C" bool fn_02d4dfb0(void* owner) {
    struct {
        int value;
    } slot;

    if (((Owner*)owner)->active != 0) {
        if ((((Owner*)owner)->flags & 1) == 0 || fn_02d4c9d0(owner) != 0) {
            fn_02d4c820(owner, &slot.value);
            fn_02d4db2c(owner, &slot.value, -1, (void*)-1, data_101e4b64);
            return true;
        }
    }
    return false;
}

extern "C" void fn_02e65d74(void*);

extern "C" float data_101e4b64;

extern "C" void fn_02d4e044(void* object) {
    int buffer;

    fn_02e65d74(&buffer);
    fn_02d4db2c(object, &buffer, -1, (void*)-1, data_101e4b64);
}

extern "C" void fn_037b13ac(int);

extern "C" void fn_02d530bc(int value) { fn_037b13ac(value); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02d56174(void* storage) {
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
