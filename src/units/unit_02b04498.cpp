extern "C" int fn_02b000a0(void* object) { return (*(int*)((char*)object + 8)) & 1; }

namespace {
struct InferredObject {
    unsigned char unknown_0[8];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_02b000ac(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 8) & 0x1u);
}

extern "C" void fn_02b00a90(void*, void*);

extern "C" void fn_02b01218(void*, void*);

extern "C" void fn_02b020fc(void* object, void* other) {
    fn_02b00a90(object, other);
    fn_02b01218(object, other);
}

extern "C" bool fn_02b04118(void* p) { return (*(unsigned*)((char*)p + 8) >> 1) & 1; }
