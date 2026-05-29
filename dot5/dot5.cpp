#include <iostream>


// =====================================  A  =====================================
class Set {
private:
    int* data;
    size_t size;

    // Вспомогательный метод для проверки наличия элемента
    bool contains(int item) const {
        for (size_t i = 0; i < size; ++i) {
            if (data[i] == item) return true;
        }
        return false;
    }

public:
    // Конструкторы и деструктор
    Set() : data(nullptr), size(0) {}

    Set(const Set& other) : size(other.size) {
        if (size > 0) {
            data = new int[size];
            for (size_t i = 0; i < size; ++i) data[i] = other.data[i];
        }
        else {
            data = nullptr;
        }
    }

    ~Set() {
        delete[] data;
    }

    // Метод для добавления элемента
    void add(int item) {
        if (contains(item)) return;
        int* temp = new int[size + 1];
        for (size_t i = 0; i < size; ++i) temp[i] = data[i];
        temp[size] = item;
        delete[] data;
        data = temp;
        size++;
    }

    // Перегрузка оператора '-' : удалить элемент из множества
    Set operator-(int item) const {
        Set result;
        for (size_t i = 0; i < size; ++i) {
            if (data[i] != item) {
                result.add(data[i]);
            }
        }
        return result;
    }

    // Перегрузка оператора '>' : проверка является ли текущее множество НАДмножеством для "other"
    bool operator>(const Set& other) const {
        // Если в other элементов больше оно никак не может быть подмножеством
        if (other.size > size) return false;

        for (size_t i = 0; i < other.size; ++i) {
            if (!this->contains(other.data[i])) return false;
        }
        return true;
    }

    // Перегрузка оператора '!=' : проверка на неравенство
    bool operator!=(const Set& other) const {
        if (size != other.size) return true;
        // Если размеры равны, проверяем, все ли элементы совпадают
        for (size_t i = 0; i < size; ++i) {
            if (!other.contains(data[i])) return true;
        }
        return false;
    }

    // Вывод множества
    void print() const {
        std::cout << "{ ";
        for (size_t i = 0; i < size; ++i) std::cout << data[i] << " ";
        std::cout << "}" << std::endl;
    }
};


// =====================================  B  =====================================
class File {
protected:
    const char* filename;
    size_t sizeInBytes;

    // Статические члены
    static size_t totalFilesCount;
    static size_t totalFilesSize;

public:
    File(const char* name, size_t size) : filename(name), sizeInBytes(size) {
        totalFilesCount++;
        totalFilesSize += sizeInBytes;
    }

    virtual ~File() {
        totalFilesCount--;
        totalFilesSize -= sizeInBytes;
    }

    // Статические методы для доступа к статистике
    static size_t getTotalCount() { return totalFilesCount; }
    static size_t getTotalSize() { return totalFilesSize; }

    // Виртуальная функция1 : Вывод информации о файле
    virtual void displayInfo() const {
        std::cout << "Файл: " << filename << " | Размер: " << sizeInBytes << " байт";
    }

    // Виртуальная функция2 : Симуляция открытия файла
    virtual void openFile() const {
        std::cout << "[Открытие] Чтение сырых бинарных данных файла " << filename << std::endl;
    }
};

// Инициализация статических переменных
size_t File::totalFilesCount = 0;
size_t File::totalFilesSize = 0;

// Класс текстового файла
class TextFile : public File {
private:
    const char* encoding;

public:
    TextFile(const char* name, size_t size, const char* enc)
        : File(name, size), encoding(enc) {}

    // Переопределение функции 1
    void displayInfo() const override {
        File::displayInfo();
        std::cout << " | Тип: Текстовый | Кодировка: " << encoding << std::endl;
    }

    // Переопределение функции 2
    void openFile() const override {
        std::cout << "[Открытие] Открываем текстовый редактор для " << filename
            << " в кодировке " << encoding << std::endl;
    }
};

// Класс исполняемого файла
class ExecutableFile : public File {
private:
    const char* targetOS;

public:
    ExecutableFile(const char* name, size_t size, const char* os)
        : File(name, size), targetOS(os) {}

    // Переопределение функции 1
    void displayInfo() const override {
        File::displayInfo();
        std::cout << " | Тип: Исполняемый | ОС: " << targetOS << std::endl;
    }

    // Переопределение функции 2
    void openFile() const override {
        std::cout << "[Запуск] Выделение памяти и запуск процесса " << filename
            << " в среде " << targetOS << std::endl;
    }
};



int main() {
    setlocale(LC_ALL, "Russian");

    // --- Тестирование А ---
    std::cout << "=== Тестирование Класса Set ===" << std::endl;
    Set s1;
    s1.add(1); s1.add(2); s1.add(3); s1.add(4);
    std::cout << "Множество S1: "; s1.print();

    // Удаление элемента
    Set s2 = s1 - 3;
    std::cout << "Множество S2 (S1 без элемента 3): "; s2.print();

    // Проверка на подмножество / надмножество
    if (s1 > s2) {
        std::cout << "S1 является надмножеством для S2 (S2 входит в S1)" << std::endl;
    }

    // Проверка на неравенство
    if (s1 != s2) {
        std::cout << "Множества S1 и S2 не равны" << std::endl;
    }
    std::cout << std::endl;


    // --- Тестирование B ---
    std::cout << "=== Тестирование Иерархии Файлов ===" << std::endl;

    // Создаем полиморфный массив указателей на базовый класс
    File* fileSystem[3];
    fileSystem[0] = new TextFile("document.txt", 1500, "UTF-8");
    fileSystem[1] = new ExecutableFile("game.exe", 52428800, "Windows");
    fileSystem[2] = new TextFile("notes.log", 450, "ASCII");

    // Вызов виртуальных функций
    for (int i = 0; i < 3; ++i) {
        fileSystem[i]->displayInfo();
        fileSystem[i]->openFile();
        std::cout << "-----------------------------------" << std::endl;
    }

    // Проверка статических членов
    std::cout << "Общее количество файлов в системе: " << File::getTotalCount() << std::endl;
    std::cout << "Суммарный размер всех файлов: " << File::getTotalSize() << " байт" << std::endl;

    // Освобождение памяти
    for (int i = 0; i < 3; ++i) {
        delete fileSystem[i];
    }

    std::cout << "\nПосле удаления файлов:" << std::endl;
    std::cout << "Количество: " << File::getTotalCount() << ", Размер: " << File::getTotalSize() << std::endl;

    return 0;
}
