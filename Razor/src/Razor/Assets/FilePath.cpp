#include "FilePath.h"
#pragma message("Compiling FilePath.cpp")

namespace Razor
{
	FilePath::FilePath()
		: _mPath(std::string()), mbIsDirectory(false) {
	
	}

	FilePath::FilePath(const std::string& path, bool bIsDirectory)
		: _mPath(path), mbIsDirectory(bIsDirectory) {

		Sanitize(_mPath);
	}

	FilePath::FilePath(FilePath& other)
		: _mPath(other._mPath), mbIsDirectory(other.mbIsDirectory) {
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
		return mbIsDirectory;
	}

	std::optional<FilePath> FilePath::GetParent() const {
		size_t pos = _mPath.find_last_of('/');
		if (pos != std::string::npos) {
			return FilePath(_mPath.substr(0, pos), true);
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
}