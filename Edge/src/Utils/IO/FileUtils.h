#pragma once

#include <filesystem>
#include "Razor.h"

namespace EdgeEditor
{
    static bool CopyFile(const Razor::FilePath& source, const Razor::FilePath& dest) {
        bool ret = false;

        try {
            ret = std::filesystem::copy_file(source, dest);
        } catch (std::filesystem::filesystem_error& e) {
            RZ_ERROR("CopyFile -> Failed to copy file from: {0}, to: {1}, error: {2}", static_cast<std::string>(source), static_cast<std::string>(dest), e.what());
            ret = false;
        }
        return ret;
    }

    static bool CopyFolder(const Razor::FilePath& source, const Razor::FilePath& dest, std::filesystem::copy_options options) {
        bool ret = true;
        std::error_code err;
        try {
            std::filesystem::copy(source, dest, options, err);
        } catch (std::filesystem::filesystem_error& e) {
            RZ_ERROR("CopyFolder -> Failed to copy folder from: {0}, to: {1}, error: {2}", static_cast<std::string>(source), static_cast<std::string>(dest), e.what());
            ret = false;
        }
        if (err) {
            RZ_ERROR("CopyFolder -> Copying folder from: {0}, to {1}, resulted in error: {2}", static_cast<std::string>(source), static_cast<std::string>(dest), err.message());
            ret = false;
        }

        return ret;
    }

    static bool CreateDirectory(const Razor::FilePath& dir) {
        bool ret = false;

        try {
            ret = std::filesystem::create_directory(dir);
        } catch (std::filesystem::filesystem_error& e) {
            RZ_ERROR("CreateDirectory -> Failed to create directory: {0}, error: {1}", static_cast<std::string>(dir), e.what());
            ret = false;
        }
        return ret;
    }

    static std::vector<Razor::FilePath> CollectFilesInDirectory(const Razor::FilePath& directory) {
        std::vector<Razor::FilePath> fileNames;

		try
		{
			for (const std::filesystem::directory_entry& DirectoryEntry : std::filesystem::directory_iterator(directory))
			{
				const std::filesystem::path& filePath = DirectoryEntry.path();
				bool bIsDirectory = DirectoryEntry.is_directory();
				Razor::FilePath pathToAdd =  Razor::FilePath(filePath.string());
				fileNames.push_back(pathToAdd);
			}
		}
		catch (const std::filesystem::filesystem_error& e)
		{
			RZ_ERROR("FileSelectorPopupWindow::GrabFiles -> Failed to iterate directory '{0}': {1}", static_cast<std::string>(directory), e.what());
		}

		return fileNames;
    }
}