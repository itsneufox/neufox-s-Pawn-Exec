#include "exec-native.hpp"
#include "samp-amx.hpp"
#include "version.hpp"

logprintf_t logprintf = nullptr;

PLUGIN_EXPORT unsigned int PLUGIN_CALL Supports()
{
	return SUPPORTS_VERSION | SUPPORTS_AMX_NATIVES;
}

PLUGIN_EXPORT bool PLUGIN_CALL Load(void** data)
{
	if (data == nullptr)
	{
		return false;
	}

	SampAmx::setFunctionTable(data[PLUGIN_DATA_AMX_EXPORTS]);
	logprintf = reinterpret_cast<logprintf_t>(data[PLUGIN_DATA_LOGPRINTF]);

	if (logprintf != nullptr)
	{
		logprintf("[Exec] SA-MP Exec Plugin v%s loaded", EXEC_VERSION);
	}
	return true;
}

PLUGIN_EXPORT void PLUGIN_CALL Unload()
{
	if (logprintf != nullptr)
	{
		logprintf("[Exec] SA-MP Exec Plugin unloaded");
	}

	SampAmx::setFunctionTable(nullptr);
	logprintf = nullptr;
}

PLUGIN_EXPORT int PLUGIN_CALL AmxLoad(AMX* amx)
{
	if (!SampAmx::available())
	{
		return AMX_ERR_INIT;
	}
	return SampAmx::registerNatives(amx, exec_natives, 1);
}

PLUGIN_EXPORT int PLUGIN_CALL AmxUnload(AMX*)
{
	return AMX_ERR_NONE;
}
