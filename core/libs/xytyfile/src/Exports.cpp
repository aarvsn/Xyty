// File API trampolines for the xytyfile system library.
//
// Every export translates console drive paths (the package root `G:\` and
// any other configured console drive) to host paths and then delegates to
// the real Windows file function imported from kernel32. Handle-only
// functions pass through unchanged. GetLogicalDrives and
// GetLogicalDriveStrings synthesize the console drive view. GetFullPathName
// and GetTempPath are pure string functions that never touch the console
// namespace and are intentionally not re-exported; the loader reports any
// function missing from this surface by name.

#include "Paths.hpp"

#include <cstring>

namespace {

using Xyty::FileLibrary::PathTranslator;
using Xyty::FileLibrary::TranslatedAnsiPath;
using Xyty::FileLibrary::TranslatedPath;

}  // namespace

extern "C" {

// api-ms-win-core-file-l1-1-0

BOOL WINAPI XytyCompareFileTime(const FILETIME* first, const FILETIME* second) { return CompareFileTime(first, second); }

HANDLE WINAPI XytyCreateFileW(const wchar_t* fileName, DWORD desiredAccess, DWORD shareMode, SECURITY_ATTRIBUTES* security, DWORD creationDisposition, DWORD flags, HANDLE templateFile) {
    return CreateFileW(TranslatedPath(fileName), desiredAccess, shareMode, security, creationDisposition, flags, templateFile);
}

BOOL WINAPI XytyDefineDosDeviceW(DWORD flags, const wchar_t* deviceName, const wchar_t* targetPath) {
    // A host-level operation: creating or removing a real DOS device is not
    // redirected, so a title cannot remap the host namespace.
    return DefineDosDeviceW(flags, deviceName, targetPath);
}

BOOL WINAPI XytyDeleteFileA(const char* fileName) { return DeleteFileA(TranslatedAnsiPath(fileName)); }

BOOL WINAPI XytyDeleteFileW(const wchar_t* fileName) { return DeleteFileW(TranslatedPath(fileName)); }

BOOL WINAPI XytyFileTimeToLocalFileTime(const FILETIME* fileTime, FILETIME* localTime) { return FileTimeToLocalFileTime(fileTime, localTime); }

BOOL WINAPI XytyFindClose(HANDLE find) { return FindClose(find); }

HANDLE WINAPI XytyFindFirstFileA(const char* fileName, WIN32_FIND_DATAA* findData) { return FindFirstFileA(TranslatedAnsiPath(fileName), findData); }

HANDLE WINAPI XytyFindFirstFileExW(const wchar_t* fileName, FINDEX_INFO_LEVELS informationLevel, void* findData, FINDEX_SEARCH_OPS searchOperation, void* searchFilter, DWORD additionalFlags) {
    return FindFirstFileExW(TranslatedPath(fileName), informationLevel, findData, searchOperation, searchFilter, additionalFlags);
}

HANDLE WINAPI XytyFindFirstFileW(const wchar_t* fileName, WIN32_FIND_DATAW* findData) { return FindFirstFileW(TranslatedPath(fileName), findData); }

BOOL WINAPI XytyFindNextFileA(HANDLE find, WIN32_FIND_DATAA* findData) { return FindNextFileA(find, findData); }

BOOL WINAPI XytyFindNextFileW(HANDLE find, WIN32_FIND_DATAW* findData) { return FindNextFileW(find, findData); }

BOOL WINAPI XytyFlushFileBuffers(HANDLE file) { return FlushFileBuffers(file); }

DWORD WINAPI XytyGetFileAttributesA(const char* fileName) { return GetFileAttributesA(TranslatedAnsiPath(fileName)); }

DWORD WINAPI XytyGetFileAttributesW(const wchar_t* fileName) { return GetFileAttributesW(TranslatedPath(fileName)); }

BOOL WINAPI XytyGetFileInformationByHandle(HANDLE file, BY_HANDLE_FILE_INFORMATION* information) { return GetFileInformationByHandle(file, information); }

DWORD WINAPI XytyGetFileSize(HANDLE file, DWORD* highSize) { return GetFileSize(file, highSize); }

BOOL WINAPI XytyGetFileSizeEx(HANDLE file, LARGE_INTEGER* size) { return GetFileSizeEx(file, size); }

BOOL WINAPI XytyGetFileTime(HANDLE file, FILETIME* creation, FILETIME* access, FILETIME* write) { return GetFileTime(file, creation, access, write); }

DWORD WINAPI XytyGetFileType(HANDLE file) { return GetFileType(file); }

DWORD WINAPI XytyGetFinalPathNameByHandleA(HANDLE file, char* buffer, DWORD size, DWORD flags) { return GetFinalPathNameByHandleA(file, buffer, size, flags); }

DWORD WINAPI XytyGetFinalPathNameByHandleW(HANDLE file, wchar_t* buffer, DWORD size, DWORD flags) {
    auto written = GetFinalPathNameByHandleW(file, buffer, size, flags);
    if (written == 0 || written >= size) return written;
    // Hand the console view of the path back to the executable. The console
    // form is never longer than the host form, so the rewrite stays in place.
    auto translated = PathTranslator::Get().ReverseTranslate(buffer);
    if (translated.size() < size) {
        std::memcpy(buffer, translated.c_str(), (translated.size() + 1) * sizeof(wchar_t));
        return static_cast<DWORD>(translated.size());
    }
    return written;
}

DWORD WINAPI XytyGetLogicalDrives() { return PathTranslator::Get().LogicalDrives(); }

DWORD WINAPI XytyGetLogicalDriveStringsA(DWORD bufferLength, char* buffer) {
    auto& strings = PathTranslator::Get().LogicalDriveStringsAnsi();
    auto required = static_cast<DWORD>(strings.size() + 2);
    if (buffer == nullptr || bufferLength < required) return required;
    std::memcpy(buffer, strings.c_str(), strings.size());
    buffer[strings.size()] = '\0';
    buffer[strings.size() + 1] = '\0';
    return static_cast<DWORD>(strings.size());
}

DWORD WINAPI XytyGetLogicalDriveStringsW(DWORD bufferLength, wchar_t* buffer) {
    auto& strings = PathTranslator::Get().LogicalDriveStrings();
    auto required = static_cast<DWORD>(strings.size() + 2);
    if (buffer == nullptr || bufferLength < required) return required;
    std::wmemcpy(buffer, strings.c_str(), strings.size());
    buffer[strings.size()] = L'\0';
    buffer[strings.size() + 1] = L'\0';
    return static_cast<DWORD>(strings.size());
}

DWORD WINAPI XytyGetLongPathNameA(const char* path, char* buffer, DWORD bufferLength) { return GetLongPathNameA(TranslatedAnsiPath(path), buffer, bufferLength); }

DWORD WINAPI XytyGetLongPathNameW(const wchar_t* path, wchar_t* buffer, DWORD bufferLength) {
    return GetLongPathNameW(TranslatedPath(path), buffer, bufferLength);
}

DWORD WINAPI XytyGetShortPathNameA(const char* path, char* buffer, DWORD bufferLength) { return GetShortPathNameA(TranslatedAnsiPath(path), buffer, bufferLength); }

DWORD WINAPI XytyGetShortPathNameW(const wchar_t* path, wchar_t* buffer, DWORD bufferLength) { return GetShortPathNameW(TranslatedPath(path), buffer, bufferLength); }

UINT WINAPI XytyGetTempFileNameA(const char* path, const char* prefix, UINT unique, char* buffer) { return GetTempFileNameA(TranslatedAnsiPath(path), prefix, unique, buffer); }

UINT WINAPI XytyGetTempFileNameW(const wchar_t* path, const wchar_t* prefix, UINT unique, wchar_t* buffer) { return GetTempFileNameW(TranslatedPath(path), prefix, unique, buffer); }

DWORD WINAPI XytyGetTempPathA(DWORD bufferLength, char* buffer) { return GetTempPathA(bufferLength, buffer); }

DWORD WINAPI XytyGetTempPathW(DWORD bufferLength, wchar_t* buffer) { return GetTempPathW(bufferLength, buffer); }

BOOL WINAPI XytyLockFile(HANDLE file, DWORD offsetLow, DWORD offsetHigh, DWORD countLow, DWORD countHigh) { return LockFile(file, offsetLow, offsetHigh, countLow, countHigh); }

BOOL WINAPI XytyLockFileEx(HANDLE file, DWORD flags, DWORD reserved, DWORD countLow, DWORD countHigh, OVERLAPPED* overlapped) { return LockFileEx(file, flags, reserved, countLow, countHigh, overlapped); }

BOOL WINAPI XytyMoveFileExA(const char* existing, const char* destination, DWORD flags) { return MoveFileExA(TranslatedAnsiPath(existing), TranslatedAnsiPath(destination), flags); }

BOOL WINAPI XytyMoveFileExW(const wchar_t* existing, const wchar_t* destination, DWORD flags) { return MoveFileExW(TranslatedPath(existing), TranslatedPath(destination), flags); }

HFILE WINAPI XytyOpenFile(const char* fileName, OFSTRUCT* reOpenBuffer, UINT style) { return OpenFile(TranslatedAnsiPath(fileName), reOpenBuffer, style); }

BOOL WINAPI XytyReadFile(HANDLE file, void* buffer, DWORD bytesToRead, DWORD* bytesRead, OVERLAPPED* overlapped) { return ReadFile(file, buffer, bytesToRead, bytesRead, overlapped); }

BOOL WINAPI XytyReadFileEx(HANDLE file, void* buffer, DWORD bytesToRead, OVERLAPPED* overlapped, LPOVERLAPPED_COMPLETION_ROUTINE completion) { return ReadFileEx(file, buffer, bytesToRead, overlapped, completion); }

BOOL WINAPI XytySetFileAttributesA(const char* fileName, DWORD attributes) { return SetFileAttributesA(TranslatedAnsiPath(fileName), attributes); }

BOOL WINAPI XytySetFileAttributesW(const wchar_t* fileName, DWORD attributes) { return SetFileAttributesW(TranslatedPath(fileName), attributes); }

BOOL WINAPI XytySetFileInformationByHandle(HANDLE file, FILE_INFO_BY_HANDLE_CLASS informationClass, void* information, DWORD size) { return SetFileInformationByHandle(file, informationClass, information, size); }

BOOL WINAPI XytySetFileTime(HANDLE file, const FILETIME* creation, const FILETIME* access, const FILETIME* write) { return SetFileTime(file, creation, access, write); }

BOOL WINAPI XytySetFileValidData(HANDLE file, LONGLONG validDataLength) { return SetFileValidData(file, validDataLength); }

BOOL WINAPI XytyUnlockFile(HANDLE file, DWORD offsetLow, DWORD offsetHigh, DWORD countLow, DWORD countHigh) { return UnlockFile(file, offsetLow, offsetHigh, countLow, countHigh); }

BOOL WINAPI XytyUnlockFileEx(HANDLE file, DWORD reserved, DWORD countLow, DWORD countHigh, OVERLAPPED* overlapped) { return UnlockFileEx(file, reserved, countLow, countHigh, overlapped); }

BOOL WINAPI XytyWriteFile(HANDLE file, const void* buffer, DWORD bytesToWrite, DWORD* bytesWritten, OVERLAPPED* overlapped) { return WriteFile(file, buffer, bytesToWrite, bytesWritten, overlapped); }

BOOL WINAPI XytyWriteFileEx(HANDLE file, const void* buffer, DWORD bytesToWrite, OVERLAPPED* overlapped, LPOVERLAPPED_COMPLETION_ROUTINE completion) { return WriteFileEx(file, buffer, bytesToWrite, overlapped, completion); }

// api-ms-win-core-file-l1-2-0 and later revisions

HRESULT WINAPI XytyCopyFile2(const wchar_t* existing, const wchar_t* destination, COPYFILE2_EXTENDED_PARAMETERS* extended) {
    return CopyFile2(TranslatedPath(existing), TranslatedPath(destination), extended);
}

BOOL WINAPI XytyCopyFileA(const char* existing, const char* destination, BOOL failIfExists) { return CopyFileA(TranslatedAnsiPath(existing), TranslatedAnsiPath(destination), failIfExists); }

BOOL WINAPI XytyCopyFileW(const wchar_t* existing, const wchar_t* destination, BOOL failIfExists) { return CopyFileW(TranslatedPath(existing), TranslatedPath(destination), failIfExists); }

BOOL WINAPI XytyCreateDirectoryA(const char* path, SECURITY_ATTRIBUTES* security) { return CreateDirectoryA(TranslatedAnsiPath(path), security); }

BOOL WINAPI XytyCreateDirectoryW(const wchar_t* path, SECURITY_ATTRIBUTES* security) { return CreateDirectoryW(TranslatedPath(path), security); }

BOOL WINAPI XytyCreateHardLinkA(const char* fileName, const char* existingFileName, SECURITY_ATTRIBUTES* security) { return CreateHardLinkA(TranslatedAnsiPath(fileName), TranslatedAnsiPath(existingFileName), security); }

BOOL WINAPI XytyCreateHardLinkW(const wchar_t* fileName, const wchar_t* existingFileName, SECURITY_ATTRIBUTES* security) { return CreateHardLinkW(TranslatedPath(fileName), TranslatedPath(existingFileName), security); }

DWORD WINAPI XytyGetCompressedFileSizeA(const char* fileName, DWORD* highSize) { return GetCompressedFileSizeA(TranslatedAnsiPath(fileName), highSize); }

DWORD WINAPI XytyGetCompressedFileSizeW(const wchar_t* fileName, DWORD* highSize) { return GetCompressedFileSizeW(TranslatedPath(fileName), highSize); }

BOOL WINAPI XytyGetDiskFreeSpaceA(const char* root, DWORD* sectorsPerCluster, DWORD* bytesPerSector, DWORD* freeClusters, DWORD* totalClusters) { return GetDiskFreeSpaceA(TranslatedAnsiPath(root), sectorsPerCluster, bytesPerSector, freeClusters, totalClusters); }

BOOL WINAPI XytyGetDiskFreeSpaceExA(const char* directory, ULARGE_INTEGER* freeBytesAvailable, ULARGE_INTEGER* totalBytes, ULARGE_INTEGER* totalFreeBytes) { return GetDiskFreeSpaceExA(TranslatedAnsiPath(directory), freeBytesAvailable, totalBytes, totalFreeBytes); }

BOOL WINAPI XytyGetDiskFreeSpaceExW(const wchar_t* directory, ULARGE_INTEGER* freeBytesAvailable, ULARGE_INTEGER* totalBytes, ULARGE_INTEGER* totalFreeBytes) { return GetDiskFreeSpaceExW(TranslatedPath(directory), freeBytesAvailable, totalBytes, totalFreeBytes); }

BOOL WINAPI XytyGetDiskFreeSpaceW(const wchar_t* root, DWORD* sectorsPerCluster, DWORD* bytesPerSector, DWORD* freeClusters, DWORD* totalClusters) { return GetDiskFreeSpaceW(TranslatedPath(root), sectorsPerCluster, bytesPerSector, freeClusters, totalClusters); }

BOOL WINAPI XytyGetVolumeInformationW(const wchar_t* root, wchar_t* volumeName, DWORD volumeNameLength, DWORD* volumeSerial, DWORD* maximumComponentLength, DWORD* flags, wchar_t* fileSystemName, DWORD fileSystemNameLength) {
    return GetVolumeInformationW(TranslatedPath(root), volumeName, volumeNameLength, volumeSerial, maximumComponentLength, flags, fileSystemName, fileSystemNameLength);
}

BOOL WINAPI XytyMoveFileA(const char* existing, const char* destination) { return MoveFileA(TranslatedAnsiPath(existing), TranslatedAnsiPath(destination)); }

BOOL WINAPI XytyMoveFileW(const wchar_t* existing, const wchar_t* destination) { return MoveFileW(TranslatedPath(existing), TranslatedPath(destination)); }

BOOL WINAPI XytyRemoveDirectoryA(const char* path) { return RemoveDirectoryA(TranslatedAnsiPath(path)); }

BOOL WINAPI XytyRemoveDirectoryW(const wchar_t* path) { return RemoveDirectoryW(TranslatedPath(path)); }

BOOL WINAPI XytyReplaceFileA(const char* replaced, const char* replacement, const char* backup, DWORD flags, void* exclude, void* reserved) { return ReplaceFileA(TranslatedAnsiPath(replaced), TranslatedAnsiPath(replacement), TranslatedAnsiPath(backup), flags, exclude, reserved); }

BOOL WINAPI XytyReplaceFileW(const wchar_t* replaced, const wchar_t* replacement, const wchar_t* backup, DWORD flags, void* exclude, void* reserved) { return ReplaceFileW(TranslatedPath(replaced), TranslatedPath(replacement), TranslatedPath(backup), flags, exclude, reserved); }

// api-ms-win-core-file-l2-1-0 and later revisions

HANDLE WINAPI XytyCreateFile2(const wchar_t* fileName, DWORD desiredAccess, DWORD shareMode, DWORD creationDisposition, CREATEFILE2_EXTENDED_PARAMETERS* extended) {
    return CreateFile2(TranslatedPath(fileName), desiredAccess, shareMode, creationDisposition, extended);
}

HANDLE WINAPI XytyFindFirstFileNameW(const wchar_t* fileName, DWORD flags, DWORD* bufferLength, wchar_t* buffer) { return FindFirstFileNameW(TranslatedPath(fileName), flags, bufferLength, buffer); }

HANDLE WINAPI XytyFindFirstStreamW(const wchar_t* fileName, STREAM_INFO_LEVELS informationLevel, void* findData, DWORD flags) { return FindFirstStreamW(TranslatedPath(fileName), informationLevel, findData, flags); }

BOOL WINAPI XytyFindNextStreamW(HANDLE find, void* findData) { return FindNextStreamW(find, findData); }

BOOL WINAPI XytyGetFileAttributesExA(const char* fileName, GET_FILEEX_INFO_LEVELS informationLevel, void* information) { return GetFileAttributesExA(TranslatedAnsiPath(fileName), informationLevel, information); }

BOOL WINAPI XytyGetFileAttributesExW(const wchar_t* fileName, GET_FILEEX_INFO_LEVELS informationLevel, void* information) { return GetFileAttributesExW(TranslatedPath(fileName), informationLevel, information); }

BOOL WINAPI XytyGetFileInformationByHandleEx(HANDLE file, FILE_INFO_BY_HANDLE_CLASS informationClass, void* information, DWORD size) { return GetFileInformationByHandleEx(file, informationClass, information, size); }

BOOL WINAPI XytyGetVolumeInformationByHandleW(HANDLE file, wchar_t* volumeName, DWORD volumeNameLength, DWORD* volumeSerial, DWORD* maximumComponentLength, DWORD* flags, wchar_t* fileSystemName, DWORD fileSystemNameLength) {
    return GetVolumeInformationByHandleW(file, volumeName, volumeNameLength, volumeSerial, maximumComponentLength, flags, fileSystemName, fileSystemNameLength);
}

HANDLE WINAPI XytyReOpenFile(HANDLE file, DWORD desiredAccess, DWORD shareMode, DWORD flags) { return ReOpenFile(file, desiredAccess, shareMode, flags); }

BOOL WINAPI XytyReadFileScatter(HANDLE file, FILE_SEGMENT_ELEMENT* segments, DWORD bytesToRead, DWORD* bytesRead, OVERLAPPED* overlapped) { return ReadFileScatter(file, segments, bytesToRead, bytesRead, overlapped); }

DWORD WINAPI XytySearchPathA(const char* path, const char* fileName, const char* extension, DWORD bufferLength, char* buffer, char** filePart) { return SearchPathA(TranslatedAnsiPath(path), fileName, extension, bufferLength, buffer, filePart); }

DWORD WINAPI XytySearchPathW(const wchar_t* path, const wchar_t* fileName, const wchar_t* extension, DWORD bufferLength, wchar_t* buffer, wchar_t** filePart) { return SearchPathW(TranslatedPath(path), fileName, extension, bufferLength, buffer, filePart); }

BOOL WINAPI XytySetFileIoOverlappedRange(HANDLE file, unsigned char* overlappedRange, ULONG rangeLength) { return SetFileIoOverlappedRange(file, overlappedRange, rangeLength); }

BOOL WINAPI XytyWriteFileGather(HANDLE file, FILE_SEGMENT_ELEMENT* segments, DWORD bytesToWrite, DWORD* bytesWritten, OVERLAPPED* overlapped) { return WriteFileGather(file, segments, bytesToWrite, bytesWritten, overlapped); }

}  // extern "C"
