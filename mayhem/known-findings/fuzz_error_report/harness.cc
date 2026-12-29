// Fuzzes Serializer::DeserializeErrorReport the way its real caller uses it: the phone's bytes are read into a
// fixed 255-byte buffer and the parser is handed (buffer, bytesRead) -- windows/src/net/connection.cpp:11,18 (byteBuffer = new unsigned char[255], async_read_some(…, 255)).
// Reads are capped at 255 bytes as in the caller; the unread tail is zero (reset per input).
// The parser never consults `size`, so any length field pointing past the 255-byte buffer is an
// out-of-bounds read, which ASan reports because the buffer is an exact-size heap allocation.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>

#include "net/serializer.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
	if (size > 255) size = 255;
	std::unique_ptr<uint8_t[]> owner(new uint8_t[255]());
	uint8_t* buf = owner.get();
	if (size) std::memcpy(buf, data, size);
	auto d = Serializer::DeserializeErrorReport(buf, size);
	(void)d;
	return 0;
}
