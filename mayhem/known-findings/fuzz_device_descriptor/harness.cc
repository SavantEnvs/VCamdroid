// Fuzzes Serializer::DeserializeDeviceDescriptor the way its real caller uses it: the phone's bytes are read into a
// fixed 512-byte buffer and the parser is handed (buffer, bytesRead) -- windows/src/net/server.cpp:136 (std::array<char,512> read_some).
// Reads are capped at 512 bytes as in the caller; the unread tail is zero (reset per input).
// The parser never consults `size`, so any length field pointing past the 512-byte buffer is an
// out-of-bounds read, which ASan reports because the buffer is an exact-size heap allocation.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>

#include "net/serializer.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
	if (size > 512) size = 512;
	std::unique_ptr<uint8_t[]> owner(new uint8_t[512]());
	uint8_t* buf = owner.get();
	if (size) std::memcpy(buf, data, size);
	DeviceDescriptor d = Serializer::DeserializeDeviceDescriptor(buf, size);
	(void)d;
	return 0;
}
