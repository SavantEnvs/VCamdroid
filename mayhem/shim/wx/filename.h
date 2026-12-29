// Minimal stand-in for the wxWidgets file-name API used by windows/src/settings.cpp.
#pragma once
#include <filesystem>
#include <string>
#define wxPATH_MKDIR_FULL 1
struct wxString
{
	std::string s;
	wxString() = default;
	wxString(const char* c) : s(c) {}
	wxString(const std::string& c) : s(c) {}
	std::string ToStdString() const { return s; }
};
struct wxFileName
{
	std::filesystem::path dir;
	std::string name;
	wxFileName(const wxString& d, const wxString& n) : dir(d.s), name(n.s) {}
	void AppendDir(const char* d) { dir /= d; }
	bool DirExists() const { return std::filesystem::is_directory(dir); }
	bool Mkdir(int, int) const { std::error_code ec; std::filesystem::create_directories(dir, ec); return !ec; }
	void SetFullName(const char* n) { name = n; }
	wxString GetFullPath() const { return wxString((dir / name).string()); }
};
