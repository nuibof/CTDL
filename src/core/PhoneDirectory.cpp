#include "core/PhoneDirectory.hpp"

#include <sstream>
#include <utility>

namespace core {
namespace {

bool isPrime(std::size_t number) {
    for (std::size_t divisor = 2; divisor <= number / divisor; ++divisor) {
        if (number % divisor == 0) {
            return false;
        }
    }
    return number >= 2;
}

} // namespace

bool isPhoneNumber(const std::string& phone) {
    return !phone.empty() && phone.find_first_not_of("0123456789") == std::string::npos;
}

bool PhoneDirectory::load(std::istream& input, std::string& error) {
    PhoneDirectory loaded;
    std::string line;
    std::size_t lineNumber = 0;
    while (std::getline(input, line)) {
        ++lineNumber;
        if (lineNumber == 1 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line.erase(0, 3);
        }
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        std::istringstream row(line);
        Contact contact;
        std::getline(row, contact.name, '\t');
        std::getline(row, contact.email, '\t');
        std::getline(row, contact.group, '\t');
        const std::string prefix = "Line " + std::to_string(lineNumber) + ": ";
        if (contact.name.find_first_not_of(' ') == std::string::npos ||
            (contact.group != "family" && contact.group != "friends" && contact.group != "work")) {
            error = prefix + "expected a name, email column and group (family, friends or work).";
            return false;
        }

        std::size_t count = 0;
        std::string phone;
        while (std::getline(row, phone, '\t')) {
            if (count == 3 || !isPhoneNumber(phone)) {
                error = prefix + "expected one to three phone numbers containing only digits.";
                return false;
            }

            if (!loaded.insertPhone(phone, loaded.contactCount_)) {
                error = prefix + "duplicate phone " + phone;
                return false;
            }
            contact.phones[count] = std::move(phone);
            ++count;
        }
        if (count == 0 || line.back() == '\t') {
            error = prefix + "missing phone number.";
            return false;
        }
        loaded.appendContact(std::move(contact));
    }

    if (input.bad() || !input.eof()) {
        error = "Could not read the contact file.";
        return false;
    }
    *this = std::move(loaded);
    error.clear();
    return true;
}

std::size_t PhoneDirectory::locate(const Slot* slots, std::size_t capacity,
                                   const std::string& phone, std::size_t& probes) {
    std::size_t firstHash = 0;
    std::size_t secondHash = 0;
    for (char digit : phone) {
        const std::size_t value = digit - '0';
        firstHash = (firstHash * 10 + value) % capacity;
        secondHash = (secondHash * 31 + value) % (capacity - 1);
    }

    // Prime capacity and a step from 1 to capacity - 1 visit every slot.
    const std::size_t step = 1 + secondHash;
    probes = 1;
    while (!slots[firstHash].phone.empty() && slots[firstHash].phone != phone) {
        firstHash = (firstHash + step) % capacity;
        ++probes;
    }
    return firstHash;
}

const Contact* PhoneDirectory::lookup(const std::string& phone, std::size_t& probes) const {
    probes = 0;
    if (!isPhoneNumber(phone)) {
        return nullptr;
    }

    const Slot& slot = slots_[locate(slots_.get(), capacity_, phone, probes)];
    return slot.phone.empty() ? nullptr : &contacts_[slot.contactIndex];
}

double PhoneDirectory::loadFactor() const {
    return static_cast<double>(phoneCount_) / capacity_;
}

bool PhoneDirectory::insertPhone(const std::string& phone, std::size_t contactIndex) {
    std::size_t probes;
    const auto index = locate(slots_.get(), capacity_, phone, probes);
    if (!slots_[index].phone.empty()) {
        return false;
    }
    slots_[index] = {phone, contactIndex};
    ++phoneCount_;

    if (loadFactor() > 0.7) {
        growTable();
    }
    return true;
}

void PhoneDirectory::growTable() {
    std::size_t newCapacity = capacity_ * 2 + 1;
    while (!isPrime(newCapacity)) {
        ++newCapacity;
    }

    auto expanded = std::make_unique<Slot[]>(newCapacity);
    for (std::size_t i = 0; i < capacity_; ++i) {
        if (!slots_[i].phone.empty()) {
            std::size_t probes;
            const auto index = locate(expanded.get(), newCapacity, slots_[i].phone, probes);
            expanded[index] = std::move(slots_[i]);
        }
    }

    slots_ = std::move(expanded);
    capacity_ = newCapacity;
    ++rehashCount_;
}

void PhoneDirectory::appendContact(Contact contact) {
    if (contactCount_ == contactCapacity_) {
        const auto newCapacity = contactCapacity_ * 2;
        auto expanded = std::make_unique<Contact[]>(newCapacity);
        for (std::size_t i = 0; i < contactCount_; ++i) {
            expanded[i] = std::move(contacts_[i]);
        }
        contacts_ = std::move(expanded);
        contactCapacity_ = newCapacity;
    }
    contacts_[contactCount_] = std::move(contact);
    ++contactCount_;
}

} // namespace core
