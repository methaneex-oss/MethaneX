#pragma once

#include <filesystem>
#include <system_error>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

namespace jarvis::core::detail {

// A short-lived inter-process mutex for a journal and its metadata snapshot.
// The lock file is deliberately stable: OS ownership, not file existence,
// determines whether the journal is locked.
class JournalFileLock {
public:
    explicit JournalFileLock(const std::filesystem::path& journal_path) {
        std::error_code error;
        if (!journal_path.parent_path().empty())
            std::filesystem::create_directories(journal_path.parent_path(), error);
        if (error) throw std::system_error(error, "cannot create memory journal directory");
        const auto normalized_journal = std::filesystem::weakly_canonical(journal_path, error);
        if (error) throw std::system_error(error, "cannot normalize memory journal path");
        const auto lock_path = std::filesystem::path(normalized_journal.string() + ".lock");
#ifdef _WIN32
        handle_ = CreateFileW(lock_path.c_str(), GENERIC_READ | GENERIC_WRITE,
                              FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                              nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (handle_ == INVALID_HANDLE_VALUE)
            throw std::system_error(static_cast<int>(GetLastError()), std::system_category(),
                                    "cannot open memory journal lock");
        OVERLAPPED overlapped{};
        if (!LockFileEx(handle_, LOCKFILE_EXCLUSIVE_LOCK, 0, MAXDWORD, MAXDWORD, &overlapped)) {
            const auto code = GetLastError();
            CloseHandle(handle_);
            handle_ = INVALID_HANDLE_VALUE;
            throw std::system_error(static_cast<int>(code), std::system_category(),
                                    "cannot lock memory journal");
        }
        overlapped_ = overlapped;
#else
        descriptor_ = ::open(lock_path.c_str(), O_CREAT | O_RDWR, 0600);
        if (descriptor_ < 0)
            throw std::system_error(errno, std::generic_category(), "cannot open memory journal lock");
        if (::flock(descriptor_, LOCK_EX) != 0) {
            const int code = errno;
            ::close(descriptor_);
            descriptor_ = -1;
            throw std::system_error(code, std::generic_category(), "cannot lock memory journal");
        }
#endif
    }

    ~JournalFileLock() {
#ifdef _WIN32
        if (handle_ != INVALID_HANDLE_VALUE) {
            UnlockFileEx(handle_, 0, MAXDWORD, MAXDWORD, &overlapped_);
            CloseHandle(handle_);
        }
#else
        if (descriptor_ >= 0) {
            ::flock(descriptor_, LOCK_UN);
            ::close(descriptor_);
        }
#endif
    }

    JournalFileLock(const JournalFileLock&) = delete;
    JournalFileLock& operator=(const JournalFileLock&) = delete;

private:
#ifdef _WIN32
    HANDLE handle_{INVALID_HANDLE_VALUE};
    OVERLAPPED overlapped_{};
#else
    int descriptor_{-1};
#endif
};

} // namespace jarvis::core::detail
