#include <iostream>
#include <string>

int function(std::string str, int forbidden_length) {
    if (str.length() == forbidden_length) {
        throw std::string("bad_length");
    }
    return str.length();
}

int main() {
    int forbidden_length;
    std::cout << "Введите запретную длину: ";
    std::cin >> forbidden_length;

    std::string word;
    while (true) {
        std::cout << "Введите слово: ";
        std::cin >> word;
        try {
            int len = function(word, forbidden_length);
            std::cout << "Длина слова \"" << word << "\" равна " << len << std::endl;
        } catch (const std::string& e) {
            std::cout << "Вы ввели слово запретной длины! До свидания" << std::endl;
            break;
        }
    }

    return 0;
}