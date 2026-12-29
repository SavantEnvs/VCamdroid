Dropped target: Serializer::DeserializeErrorReport (windows/src/net/serializer.cpp:149).
It builds std::strings from 2-byte length fields without checking `size` (or the caller's 255-byte buffer,
net/connection.cpp:11), so the first libFuzzer mutation that makes a length >= ~250 overreads under ASan.
The Mayhem run ended after 2 s with 0 edges. `crash-first-mutation` reproduces it with harness.cc.
