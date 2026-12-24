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
		FilePath(const std::string& path);
		FilePath(const FilePath& other);
		~FilePath();

		FilePath RemoveFromPath(FilePath path) const;

		FilePath operator+(const FilePath& other) const
		{
			return FilePath(_mPath + "/" + other._mPath);
		}

		void operator+=(const FilePath& other)
		{
			_mPath = _mPath + "/" + other._mPath;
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
		std::filesystem::path ToFsPath() const;

		bool HasExtension(const std::string& ext) const;
		FilePath ClearExtension() const;
		std::string Extension() const;

		std::string GetName() const;

		bool IsDir() const;

		bool Empty() const;
		static std::string GetExeDirectory();
	private:
		void Sanitize(std::string& path);
		std::string _mPath;
	};
}

