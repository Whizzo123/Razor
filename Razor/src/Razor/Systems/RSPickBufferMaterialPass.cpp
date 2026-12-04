#include "RSPickBufferMaterialPass.h"
#include "../Assets/AssetDirectory.h"
#include "../Component.h"
#include "../Engine.h"

namespace Razor
{
	void RSPickBufferMaterialPass::Render(RenderPipelineData& data)
	{
		auto View = _mCurrentScene->GetEntitiesWithComponents<Mesh>();
		for (auto RenderingEntity : View)
		{
			Mesh& EntityMesh = _mCurrentScene->GetComponent<Mesh>(RenderingEntity);
			AssetWrapper<Model>* Model = Engine::Get().GetAssetDirectory()->ProcessRequest<Razor::Model>(EntityMesh.mKey);
			if (!Model)
			{
				continue;
			}
			Material& EntityMat = Model->asset.GetMaterial();

			if (data.mEntityRenderProperties.Properties.find(RenderingEntity) == data.mEntityRenderProperties.Properties.end())
			{
				continue;
			}
			ShaderProperty& Property = data.mEntityRenderProperties.Properties[RenderingEntity];
			Property.GeneratePropertySlots(EntityMat.Materials.size());
			for (size_t i = 0; i < EntityMat.Materials.size(); i++)
			{
				ShaderPropertySlot& Slot = Property.GetPropertySlot(i);
				//Red, Green, Blue
				std::uint32_t Id = (std::uint32_t)RenderingEntity;
				Vector3 EntityColor = Vector3((Id & 0x000000FF) / 255.0f,
					((Id & 0x0000FF00) >> 8) / 255.0f,
					((Id & 0x00FF0000) >> 16) / 255.0f);
				Slot.AddProperty<Vector3>("entitycolor", EntityColor);
			}
		}
	}
}