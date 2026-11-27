#include <gtest/gtest.h>

#include <chrono>
#include <filesystem>
#include <fstream>

#include "clinic/models.hpp"
#include "clinic/repository.hpp"

using namespace clinic;

namespace {
std::filesystem::path tempDir(const std::string& tag) {
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    auto dir = std::filesystem::temp_directory_path() / ("clinic_repo_" + tag + std::to_string(stamp));
    std::filesystem::create_directories(dir);
    return dir;
}
}  // namespace

TEST(InMemoryRepositoryTest, NextIdStartsAtOneAndIncrements) {
    InMemoryRepository<Patient> repo;
    EXPECT_EQ(repo.nextId(), 1);
    repo.save(Patient{1, "A", 20, "1"});
    EXPECT_EQ(repo.nextId(), 2);
}

TEST(InMemoryRepositoryTest, SaveUpdatesExistingItem) {
    InMemoryRepository<Patient> repo;
    repo.save(Patient{1, "A", 20, "1"});
    repo.save(Patient{1, "B", 21, "2"});
    ASSERT_EQ(repo.all().size(), 1u);
    EXPECT_EQ(repo.find(1)->name, "B");
}

TEST(InMemoryRepositoryTest, FindMissingReturnsNullopt) {
    InMemoryRepository<Patient> repo;
    EXPECT_FALSE(repo.find(42).has_value());
}

TEST(FileRepositoryTest, DataSurvivesRestart) {
    const auto dir = tempDir("persist");
    const std::string file = (dir / "patients.csv").string();
    {
        FileRepository<Patient> repo(file);
        repo.save(Patient{1, "Alice", 30, "111"});
        repo.save(Patient{2, "Bob", 40, "222"});
    }
    FileRepository<Patient> reloaded(file);
    ASSERT_EQ(reloaded.all().size(), 2u);
    EXPECT_EQ(reloaded.find(2)->name, "Bob");
    EXPECT_EQ(reloaded.nextId(), 3);
    std::filesystem::remove_all(dir);
}

TEST(FileRepositoryTest, MissingFileMeansEmptyRepository) {
    const auto dir = tempDir("missing");
    FileRepository<Patient> repo((dir / "none.csv").string());
    EXPECT_TRUE(repo.all().empty());
    std::filesystem::remove_all(dir);
}

TEST(FileRepositoryTest, CorruptFileThrowsOnLoad) {
    const auto dir = tempDir("corrupt");
    const auto file = dir / "bad.csv";
    std::ofstream(file) << "this is not a patient record\n";
    EXPECT_THROW(FileRepository<Patient>(file.string()), std::runtime_error);
    std::filesystem::remove_all(dir);
}

TEST(FileRepositoryTest, UnwritablePathThrowsOnSave) {
    FileRepository<Patient> repo("/nonexistent_dir_xyz/patients.csv");
    EXPECT_THROW(repo.save(Patient{1, "A", 20, "1"}), std::runtime_error);
}
