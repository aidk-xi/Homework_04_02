#include <fstream>
#include <iostream>
#include <string>

class Address {
private:
    std::string city;
    std::string street;
    int house;
    int apartment;

public:
    Address(std::string c, std::string s, int h, int a) {
        city = c;
        street = s;
        house = h;
        apartment = a;
    }

    std::string get_city() const {
        return city;
    }

    std::string get_output_address() const {
        return city + ", " + street + ", " +
               std::to_string(house) + ", " +
               std::to_string(apartment);
    }
};

void sort(Address** arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j]->get_city() > arr[j + 1]->get_city()) {
                Address* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    std::ifstream fin("in.txt");
    std::ofstream fout("out.txt");

    if (!fin.is_open()) {
        std::cout << "Не удалось открыть in.txt\n";
        return 1;
    }

    if (!fout.is_open()) {
        std::cout << "Не удалось открыть out.txt\n";
        return 1;
    }

    int N;
    fin >> N;

    Address** arr = new Address*[N];

    for (int i = 0; i < N; i++) {
        std::string city, street;
        int house, apartment;

        fin >> city;
        fin >> street;
        fin >> house;
        fin >> apartment;

        arr[i] = new Address(city, street, house, apartment);
    }

    sort(arr, N);

    fout << N << std::endl;

    for (int i = 0; i < N; i++) {
        fout << arr[i]->get_output_address() << std::endl;
    }

    for (int i = 0; i < N; i++) {
        delete arr[i];
    }

    delete[] arr;

    fin.close();
    fout.close();

    return 0;
}