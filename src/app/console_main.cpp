#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

#include "core/PhoneDirectory.hpp"

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Cach dung: App [tep-danh-ba]\n";
        return 1;
    }

    const std::string path = argc == 2 ? argv[1] : "data/sample_records.txt";
    std::ifstream file(path);
    if (!file) {
        std::cerr << "Khong mo duoc " << path << '\n';
        return 1;
    }

    core::PhoneDirectory directory;
    const auto initialCapacity = directory.capacity();
    std::string error;
    if (!directory.load(file, error)) {
        std::cerr << error << '\n';
        return 1;
    }

    std::cout << "De tai 7 - Danh ba dien thoai\n"
              << "Da nap " << directory.contactCount() << " lien he, "
              << directory.phoneCount() << " so dien thoai.\n"
              << "Bang bam: " << initialCapacity << " -> " << directory.capacity()
              << " o, rehash " << directory.rehashCount() << " lan (nguong 0.7).\n"
              << std::fixed << std::setprecision(2)
              << "He so tai hien tai: " << directory.loadFactor() << "\n\n"
              << "Thu so 0900000001 hoac 0910000001 trong du lieu mau.\n";

    std::size_t totalProbes = 0;
    std::size_t lookups = 0;
    std::string phone;
    while (std::cout << "Nhap day du SDT (Enter de thoat): " &&
           std::getline(std::cin, phone) && !phone.empty()) {
        if (!core::isPhoneNumber(phone)) {
            std::cout << "So dien thoai chi duoc gom chu so.\n";
            continue;
        }

        std::size_t probes;
        const core::Contact* contact = directory.lookup(phone, probes);
        if (contact) {
            std::cout << contact->name << " | " << contact->email << " | " << contact->group << '\n';
        } else {
            std::cout << "Khong tim thay " << phone << '\n';
        }

        totalProbes += probes;
        ++lookups;
        std::cout << "So lan do: " << probes << " | Trung binh: "
                  << static_cast<double>(totalProbes) / lookups << '\n';
    }
}
