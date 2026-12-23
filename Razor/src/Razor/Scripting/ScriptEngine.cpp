#include "ScriptEngine.h"
#include "ScriptInterface.h"
#include "../Core/Entity.h"
#include "../Assets/FilePath.h"

#if defined(RZ_PLATFORM_WINDOWS)
#include <windows.h>
#endif

namespace Razor
{
	Coral::HostInstance ScriptEngine::CoralInstance = Coral::HostInstance();
	Coral::AssemblyLoadContext ScriptEngine::Context = Coral::AssemblyLoadContext();
	bool ScriptEngine::ScriptEngineInitialised = false;
	Scope<ScriptEngineData> ScriptEngine::s_Data = CreateScope<ScriptEngineData>();

	void CoralMessageCallback(std::string_view message, Coral::MessageLevel level)
	{
		RZ_CORE_INFO("Coral Message {0}: {1}", (int)level, message);
	}

	void ExceptionCallback(std::string_view message)
	{
		RZ_CORE_ERROR("Coral Exception: {0}", message);
	}

	void ScriptEngine::Init()
	{
		Coral::HostSettings HostSettings;

		HostSettings.CoralDirectory = Razor::FilePath::GetExeDirectory() + "/SDK/lib";
		HostSettings.MessageCallback = CoralMessageCallback;
		HostSettings.ExceptionCallback = ExceptionCallback;

		Coral::CoralInitStatus status = CoralInstance.Initialize(HostSettings);
		if (status != Coral::CoralInitStatus::Success)
		{
			RZ_CORE_ERROR("Failed to initialise Coral {0}", static_cast<int>(status));
			return;
		}
		Context = CoralInstance.CreateAssemblyLoadContext("Game");
		RZ_CORE_INFO("ScriptEngine: -> Successfully initialised Coral");
		ScriptEngineInitialised = true;
	}

	Scope<Coral::ManagedAssembly> ScriptEngine::LoadAssembly(const std::string& AssemblyPath)
	{
		if (!ScriptEngineInitialised)
		{
			RZ_CORE_ERROR("ScriptEngine: -> Attempting to load assembly before scriptengine is initialised");
			return nullptr;
		}
		Coral::ManagedAssembly& assembly = Context.LoadAssembly(AssemblyPath);

		for (Coral::Type Type : assembly.GetLocalTypes())
		{
			std::string Name = Type.GetFullName();
			const char* splitter = ".";
			bool bIsSystem = false;
			bool bIsComponent = false;
			// Traverse base type chain via pointer — never assign through the reference,
			// which would overwrite TypeCache entries and corrupt m_Id for later types.
			Coral::Type* baseTypePtr = &Type.GetBaseType();
			while (*baseTypePtr)
			{
				if (baseTypePtr->GetFullName() == "Razor.System") {
					RZ_CORE_INFO("Found System Class: {0}",  std::string(Type.GetFullName()));
					bIsSystem = true;
					break;
				}
				if (baseTypePtr->GetFullName() == "Razor.Component") {
					RZ_CORE_INFO("Found Component Class: {0}", std::string(Type.GetFullName()));
					bIsComponent = true;
					break;
				}
				baseTypePtr = &baseTypePtr->GetBaseType();
			}

			Ref<ScriptClass> Class = CreateRef<ScriptClass>(std::strtok(&Name[0], splitter), Type.GetFullName(), bIsSystem, bIsComponent);
			s_Data->ScriptClasses[Type.GetFullName()] = Class;

			for (Coral::FieldInfo& Field : Type.GetFields())
			{
				Coral::String typeName = Field.GetType().GetFullName();
				/* Reflection gives no FullName for function pointer fields (e.g. Coral internal
				 * calls), so Coral returns a null string. Converting it to std::string would
				 * segfault in strlen, so skip these fields. https://learn.microsoft.com/en-in/dotnet/core/compatibility/reflection/8.0/function-pointer-reflection
				*/
				if (typeName.Data() == nullptr) {
					continue;
				}

				Coral::String name = Field.GetName();
				std::string fieldName = name;
				Class->m_Fields[fieldName] = { std::string(typeName), fieldName };

				Coral::String::Free(name);
				Coral::String::Free(typeName);
			}
		}

		return CreateScope<Coral::ManagedAssembly>(assembly);
	}

	void ScriptEngine::Shutdown()
	{
		if (!ScriptEngineInitialised) 
		{
			return;
		}
		CoralInstance.UnloadAssemblyLoadContext(Context);
		CoralInstance.Shutdown();
	}

	Ref<ScriptClass> ScriptEngine::GetEntityClass(const std::string& name)
	{
		if (s_Data->ScriptClasses.find(name) == s_Data->ScriptClasses.end())
			return nullptr;

		return s_Data->ScriptClasses.at(name);
	}

	ScriptFieldMap& ScriptEngine::GetScriptFieldMap(Entity entity)
	{
		return s_Data->EntityScriptFields[static_cast<uint32_t>(entity.EntityHandle)];
	}

	std::vector<ScriptClass> ScriptEngine::GetSystemClasses()
	{
		std::vector<ScriptClass> systemClasses;
		for (const auto& [name, scriptClass] : s_Data->ScriptClasses)
		{
			if (scriptClass->IsSystemClass())
			{
				systemClasses.push_back(*scriptClass);
			}
		}
		return systemClasses;
	}

	std::vector<ScriptClass> ScriptEngine::GetComponentClasses()
	{
		std::vector<ScriptClass> componentClasses;
		for (const auto& [name, scriptClass] : s_Data->ScriptClasses)
		{
			if (scriptClass->m_IsComponentClass)
			{
				componentClasses.push_back(*scriptClass);
			}
		}
		return componentClasses;
	}
}