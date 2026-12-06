extern "C" void fn_03fa2df4(int, int, int);

extern "C" void fn_04064b10(int value, int index, int count) {
    fn_03fa2df4(count, index, value + 96);
}

namespace {
struct HandlerValueTarget {
    char unknown_0[4];
    void (*handler)();
    int value;
};
} // namespace

extern "C" void fn_040651ec();

extern "C" void fn_040651fc(void* self, int value) {
    HandlerValueTarget* object = static_cast<HandlerValueTarget*>(self);
    object->value = value;
    object->handler = fn_040651ec;
}

extern "C" void fn_04065eb4(const __vec2x32float__* first, const __vec2x32float__* second,
                            unsigned char** cursor) {
    unsigned char* bytes = *cursor;
    __vec2x32float__* output = reinterpret_cast<__vec2x32float__*>(bytes);
    for (int i = 0; i < 6; ++i)
        output[i] = first[i];
    for (int i = 0; i < 6; ++i)
        output[i + 6] = second[i];
    bytes[3] = 31;
    *cursor = bytes + 96;
}
