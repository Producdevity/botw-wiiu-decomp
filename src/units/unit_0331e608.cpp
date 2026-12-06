extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0331d574(void* storage) {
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

struct HandleSlot;

extern "C" HandleSlot* fn_0378dca0(HandleSlot* storage);

extern "C" unsigned char data_102af118[];

extern "C" const float data_102af09c;

extern "C" void* fn_0331d5b4(void* storage) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    *(const void**)((char*)storage + 36) = data_102af118;
    {
        char* m1 = (char*)storage;
        if (!m1)
            m1 = (char*)fn_0308e578(4);
        if (m1) {
            *(unsigned*)(m1) = 0;
        }
    }
    *(unsigned*)((char*)storage + 4) = 0;
    {
        char* m2 = (char*)storage + 8;
        if (!m2)
            m2 = (char*)fn_0308e578(4);
        if (m2) {
            *(unsigned*)(m2) = 0;
        }
    }
    *(unsigned*)((char*)storage + 12) = 0;
    {
        char* m3 = (char*)storage + 16;
        if (!m3)
            m3 = (char*)fn_0308e578(12);
        if (m3) {
            fn_0378dca0((HandleSlot*)(m3));
        }
    }
    *(unsigned*)((char*)storage + 28) = 0;
    *(float*)((char*)storage + 32) = data_102af09c;
    return storage;
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0331d6b4(void* object, int flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x10);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int fn_03314cd4(void*, void*);

extern "C" void* data_1046d780;

namespace {
struct Object {
    char unknown_0[0xC];
    void* target;
};
} // namespace

extern "C" unsigned char fn_0331df04(void* object) {
    int result = 0;
    if (data_1046d780 != 0 && fn_03314cd4(data_1046d780, ((Object*)object)->target) != 0) {
        result = 1;
    }
    return result;
}

extern "C" int fn_03317670(void*, void*);

extern "C" unsigned char fn_0331df58(void* object) {
    int result = 0;
    if (data_1046d780 != 0 && fn_03317670(data_1046d780, ((Object*)object)->target) != 0) {
        result = 1;
    }
    return result;
}

extern "C" bool fn_0331ed60(void* p) { return false; }

extern "C" void fn_0331ed68(void*) {}

extern "C" void fn_0331ed6c(void* p) { *(int*)((char*)p + 4) = 1; }

extern "C" float fn_0331ed78(void* p) { return data_102af09c; }
