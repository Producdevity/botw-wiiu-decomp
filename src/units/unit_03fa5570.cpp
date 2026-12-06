namespace {
struct InferredObject {
    unsigned char unknown_0[8];
    unsigned short value;
};
} // namespace

extern "C" void fn_03fa5530(InferredObject* object) { object->value |= 0x8000u; }
