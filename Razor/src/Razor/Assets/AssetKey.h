#pragma once

#include <string>
#include "FilePath.h"

namespace Razor
{
struct AssetKey
	{
		AssetKey() : key(std::string()) {}
		AssetKey(const std::string& assetPath) : key(assetPath)
		{
			
		}

		AssetKey(const FilePath& assetPath) : key(static_cast<std::string>(assetPath)) {}

		bool operator==(const AssetKey& other) const
		{
			return key == other.key;
		}
		
		std::string GetKey() const
		{
			return key;
		}

		operator bool() const
		{
			return !key.empty();
		}

	private:
		std::string key;
	};

	struct AssetKeyHash
	{
		size_t operator()(const AssetKey& key) const noexcept
		{
			return std::hash<std::string>()(key.GetKey());
		}
	};

	struct AssetKeyEqual
	{
		bool operator()(AssetKey const& lhs, AssetKey const& rhs) const noexcept {
			return lhs.GetKey() == rhs.GetKey() && lhs.GetKey() == rhs.GetKey();
		}
	};
}