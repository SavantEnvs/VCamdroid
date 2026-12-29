// Fuzzes Settings::Load (windows/src/settings.cpp): the settings.cfg parser. The real settings.cpp is
// compiled against tiny wx/windows shims (mayhem/shim) that only redirect the Documents directory to
// a scratch dir. Load() clears all its state first, so each input is independent.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <unistd.h>

#include "settings.h"

static std::string cfgPath;

extern "C" int LLVMFuzzerInitialize(int*, char***)
{
	const char* t = std::getenv("TMPDIR");
	std::string tmpl = std::string(t ? t : "/tmp") + "/vcamdroid-docs-XXXXXX";
	char* d = mkdtemp(&tmpl[0]);
	if (!d) return 1;
	setenv("VCAMDROID_DOCS", d, 1);
	cfgPath = std::string(d) + "/VCamdroid/settings.cfg";
	return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
	Settings::GetDocumentsDirectoryPath(); // creates <docs>/VCamdroid
	FILE* f = std::fopen(cfgPath.c_str(), "wb");
	if (!f) return 0;
	std::fwrite(data, 1, size, f);
	std::fclose(f);
	Settings::Load();
	(void)Settings::Get("SAVE_DEVICE_STATES");
	(void)Settings::GetDeviceStates();
	return 0;
}
