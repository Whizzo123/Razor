#pragma once

#include <string>
#include <filesystem>
#include <optional>
#include "../Core.h"

namespace Razor
{
	class RAZOR_API FilePath
	{

	public:
		FilePath();
		FilePath(const std::string& path, bool bIsDirectory = false);
		FilePath(FilePath& other);
		~FilePath();

		FilePath RemoveFromPath(FilePath path) const;

		FilePath operator+(const FilePath& other) const
		{
			// TODO: This should not just be user-defined but have some actual checks involved
			bool bIsDirectory = IsDir() && other.IsDir();
			return FilePath(_mPath + "/" + other._mPath, bIsDirectory);
		}

		void operator+=(const FilePath& other)
		{
			_mPath = _mPath + "/" + other._mPath;
			mbIsDirectory = mbIsDirectory && other.mbIsDirectory;
		}

		std::optional<FilePath> GetParent() const;

		operator std::string() const
		{
			return _mPath;
		}

		operator std::filesystem::path() const{
			return _mPath;
		}

		const std::string& ToString() const;

		std::string GetName() const;

		bool IsDir() const;

		bool Empty() const;
		static std::string GetExeDirectory();
	private:
		void Sanitize(std::string& path);
		std::string _mPath;
		bool mbIsDirectory;
	};
}

