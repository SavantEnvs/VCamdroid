// Known-answer tests for the VCamdroid parsers (built with the project's normal flags).
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>

#include "net/serializer.h"
#include "settings.h"

static int failed = 0, passed = 0;
#define CHECK(name, cond) do { if (cond) { ++passed; std::printf("PASS %s\n", name); } else { ++failed; std::printf("FAIL %s\n", name); } } while (0)

static void s16(std::vector<uint8_t>& b, uint16_t v) { b.push_back(v >> 8); b.push_back(v & 0xFF); }
static void str(std::vector<uint8_t>& b, const std::string& s) { s16(b, s.size()); b.insert(b.end(), s.begin(), s.end()); }

int main()
{
	{
		std::vector<uint8_t> b;
		str(b, "Pixel"); str(b, "rtsp://10.0.0.2:8554/live");
		s16(b, 2); s16(b, 1920); s16(b, 1080); s16(b, 1280); s16(b, 720);
		s16(b, 1); s16(b, 640); s16(b, 480);
		s16(b, 1); str(b, "Sepia"); b.push_back(1);
		auto d = Serializer::DeserializeDeviceDescriptor(b.data(), b.size());
		CHECK("descriptor name", d.name() == "Pixel");
		CHECK("descriptor url", d.url() == "rtsp://10.0.0.2:8554/live");
		CHECK("descriptor protocol udp", d.protocol() == "udp");
		CHECK("descriptor front res", d.frontResolutions().size() == 2 && d.frontResolutions()[1] == std::make_pair(1280, 720));
		CHECK("descriptor back res", d.backResolutions().size() == 1 && d.backResolutions()[0] == std::make_pair(640, 480));
		CHECK("descriptor filters", d.filters().size() == 1 && d.filters().begin()->second[0] == "Sepia");

		std::vector<uint8_t> u;
		str(u, "Phone"); str(u, "rtsp://127.0.0.1:8554/x"); s16(u, 0); s16(u, 0); s16(u, 0);
		auto d2 = Serializer::DeserializeDeviceDescriptor(u.data(), u.size());
		CHECK("descriptor usb protocol tcp", d2.protocol() == "tcp");
	}
	{
		std::vector<uint8_t> b = {1};
		str(b, "Camera error"); str(b, "Could not open");
		auto r = Serializer::DeserializeErrorReport(b.data(), b.size());
		CHECK("error severity", r.severity == 1);
		CHECK("error text", r.error == "Camera error");
		CHECK("error description", r.description == "Could not open");
	}
	{
		StreamOptions o; o.fps = 24; o.resolution = {800, 600};
		auto b = Serializer::SerializeStreamOptions(o);
		CHECK("stream options size", b.size() == 49 && b[4] == 24);
	}
	{
		setenv("VCAMDROID_DOCS", "/tmp", 1);
		Settings::GetDocumentsDirectoryPath();
		std::string p = "/tmp/VCamdroid/settings.cfg";
		{
			std::ofstream f(p);
			f << "SAVE_DEVICE_STATES=1\nPORT=5000\n\n[DEVICE:Pixel 7]\nfps=45\nres=1280x720\nback_cam=1\nC:Brightness=50\nE:=Sepia\n";
		}
		Settings::Load();
		CHECK("settings global", Settings::Get("PORT") == 5000 && Settings::Get("MISSING") == -1);
		auto st = Settings::GetDeviceStates();
		CHECK("settings device", st.count("Pixel 7") == 1);
		if (st.count("Pixel 7")) {
			auto& o = st["Pixel 7"];
			CHECK("settings fps", o.fps == 45);
			CHECK("settings res", o.resolution.first == 1280 && o.resolution.second == 720);
			CHECK("settings slider", o.filterSliderValues["Brightness"] == 50 && o.activeEffectFilter == "Sepia");
		}
	}
	std::printf("SUMMARY passed=%d failed=%d\n", passed, failed);
	return failed ? 1 : 0;
}
