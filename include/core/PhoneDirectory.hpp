#pragma once

#include <cstddef>
#include <istream>
#include <memory>
#include <string>

namespace core {

bool isPhoneNumber(const std::string& phone);

struct Contact {
    std::string name;
    std::string email;
    std::string group;
    std::string phones[3];
};

class PhoneDirectory {
public:
    bool load(std::istream& input, std::string& error);
    const Contact* lookup(const std::string& phone, std::size_t& probes) const;

    std::size_t contactCount() const { return contactCount_; }
    std::size_t phoneCount() const { return phoneCount_; }
    std::size_t capacity() const { return capacity_; }
    std::size_t rehashCount() const { return rehashCount_; }
    double loadFactor() const;

private:
    struct Slot {
        std::string phone;
        std::size_t contactIndex = 0;
    };

    static std::size_t locate(const Slot* slots, std::size_t capacity,
                              const std::string& phone, std::size_t& probes);
    void growTable();
    bool insertPhone(const std::string& phone, std::size_t contactIndex);
    void appendContact(Contact contact);

    std::size_t capacity_ = 41;
    std::unique_ptr<Slot[]> slots_ = std::make_unique<Slot[]>(capacity_);
    std::size_t phoneCount_ = 0;
    std::size_t rehashCount_ = 0;
    std::size_t contactCapacity_ = 8;
    std::unique_ptr<Contact[]> contacts_ = std::make_unique<Contact[]>(contactCapacity_);
    std::size_t contactCount_ = 0;
};

} // namespace core
