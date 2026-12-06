extern "C" unsigned fn_02491634(void* p) { return *(unsigned*)((char*)p + 3724); }

extern "C" bool fn_0249168c(void* p) { return true; }

extern "C" void fn_02491694(int a0, int a1) {}

extern "C" int fn_024917d8(void* object, int value, int index) {
    *(int*)object = index;
    return 1;
}

extern "C" void fn_024917e4(void* object) {
    *(int*)((char*)object + 8) = 0;
    *(int*)((char*)object + 4) = 0;
}

extern "C" void fn_02491824(void*);

extern "C" void fn_02491860(void* object, int value, int index) {
    *(int*)((char*)object + 8) = value;
    *(int*)((char*)object + 4) = index;
    fn_02491824(object);
}

typedef int s32;

extern "C" bool fn_03485c18(const void*);

extern "C" void fn_03485e4c(void*);

namespace {
struct StateHandleOwner {
    char unknown_0[4];
    s32 state;
    void* handle;
};
} // namespace

extern "C" void fn_02491a88(void* object, s32 state) {
    void* handle;

    handle = static_cast<StateHandleOwner*>(object)->handle;
    static_cast<StateHandleOwner*>(object)->state = state;
    if (handle != 0 && fn_03485c18(handle) == 0) {
        fn_02491824(object);
        fn_03485e4c(handle);
    }
}

namespace {
struct Handle {
    unsigned char unknown_0[4];
    int id;
    void* resource;
};
} // namespace

extern "C" void fn_03485f68(void*);

extern "C" void fn_02491ae8(void* object) {
    Handle* handle = static_cast<Handle*>(object);
    void* resource = handle->resource;
    handle->id = 0;
    if (resource != 0 && fn_03485c18(resource) != 0) {
        fn_03485f68(resource);
    }
}
