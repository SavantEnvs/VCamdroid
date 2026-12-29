Dropped target: Serializer::DeserializeDeviceDescriptor (windows/src/net/serializer.cpp:44).
It reads a 2-byte length from the packet and builds a std::string from it with no check against `size`
(or the caller's 512-byte buffer, server.cpp:136), so almost every input whose first byte is >= 0x02
reads out of bounds (name length >= 512) and libFuzzer aborts on the first mutation.
`crash-1byte-0a` (a single 0x0a byte) reproduces it with harness.cc under ASan: heap-buffer-overflow in the std::string constructor.
