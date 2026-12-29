#!/usr/bin/env bash
#
# mayhem/build.sh — build the VCamdroid parser fuzz harnesses + the known-answer test.
# Upstream is a Windows MSVC/wxWidgets app; only its parsers (windows/src/net/serializer.cpp and
# windows/src/settings.cpp) are compiled here, with the REAL sources and tiny wx/windows shims
# (mayhem/shim) for the Documents-dir lookup. asio (header-only) comes from apt libasio-dev.
set -euo pipefail
[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH
: "${SANITIZER_FLAGS=-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer}"
: "${DEBUG_FLAGS:=-g -gdwarf-3}"
: "${CC:=clang}" ; : "${CXX:=clang++}" ; : "${LIB_FUZZING_ENGINE:=-fsanitize=fuzzer}"
: "${SRC:=/mayhem}"
: "${COVERAGE_FLAGS=}"
export SANITIZER_FLAGS DEBUG_FLAGS CC CXX LIB_FUZZING_ENGINE COVERAGE_FLAGS

cd "$SRC"
INC="-I$SRC/windows/src -I$SRC/mayhem/shim -DASIO_STANDALONE"
CXXF="-std=c++17 -O1 $INC"
OBJ="$SRC/mayhem/obj"
mkdir -p "$OBJ"

# 1) project parsers, sanitized + DWARF 3
$CXX $SANITIZER_FLAGS $DEBUG_FLAGS $CXXF -c windows/src/net/serializer.cpp -o "$OBJ/serializer.o"
$CXX $SANITIZER_FLAGS $DEBUG_FLAGS $CXXF -c windows/src/settings.cpp -o "$OBJ/settings.o"
$CXX $SANITIZER_FLAGS $DEBUG_FLAGS -c mayhem/lsan_off.cc -o "$OBJ/lsan_off.o"
$CC $SANITIZER_FLAGS $DEBUG_FLAGS -c "$STANDALONE_FUZZ_MAIN" -o "$OBJ/standalone_main.o"

# 2) harnesses: libFuzzer binary + standalone reproducer
for t in fuzz_settings; do
  libs="$OBJ/settings.o"
  $CXX $SANITIZER_FLAGS $DEBUG_FLAGS $CXXF $LIB_FUZZING_ENGINE mayhem/$t/harness.cc $libs "$OBJ/lsan_off.o" -o "$SRC/$t"
  $CXX $SANITIZER_FLAGS $DEBUG_FLAGS $CXXF mayhem/$t/harness.cc $libs "$OBJ/lsan_off.o" "$OBJ/standalone_main.o" -o "$SRC/$t-standalone"
done

# 3) known-answer test with the project's NORMAL flags (no sanitizers)
$CXX -std=c++17 -O1 $COVERAGE_FLAGS $INC mayhem/test_vcamdroid.cc windows/src/net/serializer.cpp windows/src/settings.cpp -o "$SRC/vcamdroid_selftest"
