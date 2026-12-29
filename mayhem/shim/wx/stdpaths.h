// Minimal stand-in for wxWidgets' wxStandardPaths so windows/src/settings.cpp builds on Linux.
#pragma once
#include <cstdlib>
#include "wx/filename.h"
struct wxStandardPaths
{
	static wxStandardPaths& Get() { static wxStandardPaths p; return p; }
	wxString GetDocumentsDir() const
	{
		const char* d = std::getenv("VCAMDROID_DOCS");
		return wxString(d ? d : "/tmp");
	}
};
