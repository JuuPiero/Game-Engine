// The single translation unit that assembles this module's script registry and
// exports it to the host process. Every script header gets #included exactly once,
// right here — see Scripting/ScriptRegistration.h for why that matters.
#include "Scripting/ScriptRegistration.h"
#include "PulseScript.h"

EXPORT_SCRIPT_MODULE()
