#include "stdafx.h"

#include "compileversion.h"
#include "servercommon/servercommon.h"

const char * GetCompileVersion()
{
	const char *project_name = "ug04_cn";
	static char version[256];

	SNPRINTF(version, sizeof(version), "%s by stars studio. compiled on %s at %s", project_name, __DATE__, __TIME__);

	return version;
}