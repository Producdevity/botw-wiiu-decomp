extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWord {
    unsigned value;
};
} // namespace

extern "C" void* fn_03bab7a0(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

extern "C" void* fn_03bab7dc(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

typedef int s32;

namespace {
struct VtableAssignTarget {
    char unknown_0[0x38];
    s32* vtable;
};
} // namespace

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_03bab818(void);

extern "C" s32 data_103c895c;

extern "C" void fn_03bab888(void* self) {
    VtableAssignTarget* object = static_cast<VtableAssignTarget*>(self);
    if (object != 0 ||
        (object = static_cast<VtableAssignTarget*>(fn_0308e578(0x3CU)), object != 0)) {
        object->vtable = &data_103c895c;
        fn_03bab818();
    }
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" void fn_03bab8cc(int value, int index) { fn_0434bff8(value, index, 0x3c, 0); }

extern "C" const float data_103c8954;

extern "C" void fn_03bab93c(void* p, float v) {
    if (!(data_103c8954 > v))
        *(float*)((char*)p + 0) = v;
}

extern "C" void fn_03bab99c(void* p, float v) {
    if (!(data_103c8954 > v))
        *(float*)((char*)p + 28) = v;
}

extern "C" void fn_03bab9b4(void* p, float v) { *(float*)((char*)p + 32) = v; }

extern "C" void fn_03bab9bc(void* p, float v) { *(float*)((char*)p + 36) = v; }

extern "C" void fn_03bab9c4(void* p, unsigned v) { *(unsigned*)((char*)p + 40) = v; }

extern "C" void fn_03bab9cc(void* p, float v) { *(float*)((char*)p + 44) = v; }

extern "C" void fn_03bab9f8(void* p, unsigned v) { *(unsigned*)((char*)p + 48) = v; }

extern "C" void fn_03baba40(void* p, float v) { *(float*)((char*)p + 52) = v; }

extern "C" void fn_03babf3c(void* p, const void* q) {
    *(unsigned*)((char*)p + 4) = *(const unsigned*)((const char*)q + 0);
}

extern "C" void fn_03bc2170(void*, void*);

namespace {
struct Owner {
    unsigned char unknown_0[0xCC];
    void* child;
};
} // namespace

extern "C" void fn_03bac234(void* self) {
    void* child = static_cast<Owner*>(self)->child;
    if (child != 0) {
        fn_03bc2170(child, self);
        static_cast<Owner*>(self)->child = 0;
    }
}

extern "C" int fn_03bad768(void* object) {
    return *(int*)(*(char**)(*(char**)((char*)object + 216)) + 28);
}

extern "C" const float data_103c8978;

extern "C" const float data_103c8980;

extern "C" void fn_03bad91c(void* p, float v) {
    if (!(data_103c8978 > v) && !(v > data_103c8980))
        *(float*)((char*)p + 184) = v;
}

extern "C" bool fn_03bad944(void* object) { return (*(unsigned char*)((char*)object + 15)) != 0; }
