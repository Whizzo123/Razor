#include "FilePath.h"
#pragma message("Compiling FilePath.cpp")

namespace Razor
{
	FilePath::FilePath()
		: _mPath(std::string()) {
	
	}

	FilePath::FilePath(const std::string& path)
		: _mPath(path) {

		Sanitize(_mPath);
	}

	FilePath::FilePath(const FilePath& other)
		: _mPath(other._mPath) {
	}

	FilePath::~FilePath() {}

	FilePath FilePath::RemoveFromPath(FilePath path) const {
		std::string newPath = _mPath;
		size_t pos = newPath.find(path);
		if (pos != std::string::npos) {
			newPath.erase(pos, static_cast<std::string>(path).length() + 1);
		}
		return FilePath(newPath);
	}

	bool FilePath::IsDir() const {
		return std::filesystem::is_directory(std::filesystem::path(_mPath));
	}

	std::optional<FilePath> FilePath::GetParent() const {
		size_t pos = _mPath.find_last_of('/');
		/* TODO: The != 0 check will not work on windows with the drive prefix might need to do a count of characters instead will work for linux at the moment */
		if (pos != std::string::npos && pos != 0) {
			return FilePath(_mPath.substr(0, pos));
		}
		return std::nullopt;
	}

	std::string FilePath::GetName() const {
		size_t pos = _mPath.find_last_of('/');
		if (pos != std::string::npos) {
			return std::string(_mPath.substr(pos + 1, _mPath.length() - pos));
		}
		return "";
	}

	bool FilePath::Empty() const {
		return _mPath.empty();
	}

	void FilePath::Sanitize(std::string& path) {
		// Sanitize root path to use forward slashes
		while(path.find('\\') != std::string::npos) {
			path.replace(path.find('\\'), 1, "/");
		}
	}

	const std::string& FilePath::ToString() const {
		return _mPath;
	}

	std::string FilePath::GetExeDirectory() {
		std::string dir;
#if defined(RZ_PLATFORM_WINDOWS)
		char exePath[MAX_PATH];
		GetModuleFileNameA(NULL, exePath, MAX_PATH);
		dir = std::filesystem::path(exePath).parent_path().string();
#elif defined(RZ_PLATFORM_LINUX)
		dir = std::filesystem::canonical("/proc/self/exe").parent_path().string();
#endif
		return dir;
	}

	std::filesystem::path FilePath::ToFsPath() const {
		return std::filesystem::path(_mPath);
	}

	bool FilePath::HasExtension(const std::string& ext) const {
		return _mPath.find(ext) != std::string::npos;
	}

	FilePath FilePath::ClearExtension() const {
		std::string newPath= _mPath;
		size_t pos = newPath.find_last_of('.');
		if (pos != std::string::npos) {
			newPath.erase(pos, static_cast<std::string>(newPath).length() - pos + 1);
		}
		return FilePath(newPath);
	}

	std::string FilePath::Extension() const {
		std::string newPath = _mPath;
		std::string ext = "";
		size_t pos = newPath.find_last_of('.');
		if (pos != std::string::npos) {
			ext = newPath.substr(pos, static_cast<std::string>(newPath).length() - pos + 1);
		}
		return ext;
	}

}