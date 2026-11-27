#pragma once
#include <fstream>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace clinic {

// Abstraction over persistence. Services depend on this interface only, so the
// database can be replaced by a mock in unit tests (dependency inversion).
template <typename T>
class IRepository {
public:
    virtual ~IRepository() = default;
    virtual int nextId() = 0;
    virtual void save(const T& item) = 0;  // insert or update (by id)
    virtual std::optional<T> find(int id) const = 0;
    virtual std::vector<T> all() const = 0;
};

template <typename T>
class InMemoryRepository : public IRepository<T> {
public:
    int nextId() override { return items_.empty() ? 1 : items_.rbegin()->first + 1; }

    void save(const T& item) override { items_[item.id] = item; }

    std::optional<T> find(int id) const override {
        const auto it = items_.find(id);
        if (it == items_.end()) {
            return std::nullopt;
        }
        return it->second;
    }

    std::vector<T> all() const override {
        std::vector<T> out;
        out.reserve(items_.size());
        for (const auto& entry : items_) {
            out.push_back(entry.second);
        }
        return out;
    }

protected:
    std::map<int, T> items_;
};

// Persistent repository: one CSV file per entity type.
// T must provide: int id; std::string toCsv() const; static T fromCsv(const std::string&).
template <typename T>
class FileRepository : public InMemoryRepository<T> {
public:
    explicit FileRepository(std::string path) : path_(std::move(path)) { load(); }

    void save(const T& item) override {
        InMemoryRepository<T>::save(item);
        flush();
    }

private:
    void load() {
        std::ifstream in(path_);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.empty()) {
                continue;
            }
            T item = T::fromCsv(line);
            this->items_[item.id] = item;
        }
    }

    void flush() const {
        std::ofstream out(path_, std::ios::trunc);
        if (!out) {
            throw std::runtime_error("Cannot write to " + path_);
        }
        for (const auto& entry : this->items_) {
            out << entry.second.toCsv() << '\n';
        }
    }

    std::string path_;
};

}  // namespace clinic
