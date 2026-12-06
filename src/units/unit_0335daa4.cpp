extern "C" void fn_03488a30(void*, void*);

extern "C" void fn_0335a56c(void*, void*);

extern "C" void fn_0344b07c(void*, void*);

extern "C" void fn_033645c8(void*);

namespace {
struct Child {
    char unknown_0[8];
    void* handle;
};

struct Object {
    char unknown_0[8];
    void* handle;
    char unknown_c[0x64];
    Child* child;
    char unknown_74[0xC];
    char member[1];
};
} // namespace

extern "C" void fn_0335ae08(Object* self) {
    int local[12];

    fn_03488a30(self->child->handle, local);
    fn_0335a56c(self, local);
    fn_0344b07c(self->handle, self->member);
    fn_033645c8(self->child);
}

namespace {
struct InferredObject {
    unsigned char unknown_0[176];
    unsigned int value;
};
} // namespace

extern "C" void fn_0335d51c(InferredObject* object) { object->value |= 0x4u; }

extern "C" void fn_0335d680(InferredObject* object) { object->value |= 0x8u; }

extern "C" void fn_0335d690(InferredObject* object) {
    object->value = (static_cast<unsigned int>(object->value) & 0xfffffff7u);
}

extern "C" void fn_0335d6a0(InferredObject* object) { object->value |= 0x20u; }

extern "C" void fn_034898ec(int, float*);

extern "C" void fn_0335d7b0(void* object, float* out) {
    fn_034898ec(*(int*)((char*)object + 16), out);
}
