
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <limits>

using namespace std;

class Money
{
private:
    long hryvnias;
    unsigned char kopecks;

    // Перетворення суми в копійки
    long long toKopecks() const
    {
        return (long long)hryvnias * 100 + kopecks;
    }

    // Створення суми з копійок
    static Money fromKopecks(long long value)
    {
        if (value < 0)
            throw invalid_argument("Negative amount!");

        Money result;
        result.hryvnias = value / 100;
        result.kopecks = value % 100;
        return result;
    }

public:
    // Конструктор
    Money()
    {
        hryvnias = 0;
        kopecks = 0;
    }

    // Метод ініціалізації
    bool Init(long h, int k)
    {
        if (h < 0 || k < 0 || k > 99)
            return false;

        hryvnias = h;
        kopecks = k;
        return true;
    }

    // Введення даних
    void Read()
    {
        long h;
        int k;

        do
        {
            cout << "Enter hryvnias: ";
            cin >> h;

            cout << "Enter kopecks (0-99): ";
            cin >> k;

            if (!Init(h, k))
                cout << "Incorrect data! Try again.\n";

        } while (h < 0 || k < 0 || k > 99);
    }

    // Перетворення в рядок
    string toString() const
    {
        ostringstream out;
        out << hryvnias << ","
            << setw(2) << setfill('0')
            << (int)kopecks << " UAH";

        return out.str();
    }

    // Виведення на екран
    void Display() const
    {
        cout << toString() << endl;
    }

    // Додавання сум
    Money operator+(const Money& other) const
    {
        return fromKopecks(toKopecks() +
            other.toKopecks());
    }

    // Віднімання сум
    Money operator-(const Money& other) const
    {
        return fromKopecks(toKopecks() -
            other.toKopecks());
    }

    // Ділення однієї суми на іншу
    double operator/(const Money& other) const
    {
        if (other.toKopecks() == 0)
            throw invalid_argument("Division by zero!");

        return (double)toKopecks() /
            other.toKopecks();
    }

    // Ділення суми на дробове число
    Money operator/(double number) const
    {
        if (number <= 0)
            throw invalid_argument("Invalid divisor!");

        return fromKopecks(
            (long long)(toKopecks() / number + 0.5)
        );
    }

    // Множення на дробове число
    Money operator*(double number) const
    {
        if (number < 0)
            throw invalid_argument("Invalid multiplier!");

        return fromKopecks(
            (long long)(toKopecks() * number + 0.5)
        );
    }

    // Порівняння сум
    bool operator==(const Money& other) const
    {
        return toKopecks() == other.toKopecks();
    }

    bool operator!=(const Money& other) const
    {
        return !(*this == other);
    }

    bool operator<(const Money& other) const
    {
        return toKopecks() < other.toKopecks();
    }

    bool operator>(const Money& other) const
    {
        return toKopecks() > other.toKopecks();
    }

    bool operator<=(const Money& other) const
    {
        return toKopecks() <= other.toKopecks();
    }

    bool operator>=(const Money& other) const
    {
        return toKopecks() >= other.toKopecks();
    }
};

int main()
{
    Money a, b, result;

    cout << "Enter first amount:\n";
    a.Read();

    cout << "\nEnter second amount:\n";
    b.Read();

    cout << "\nFirst amount: ";
    a.Display();

    cout << "Second amount: ";
    b.Display();

    cout << "\nAddition: ";
    result = a + b;
    result.Display();

    cout << "Subtraction: ";
    if (a >= b)
    {
        result = a - b;
        result.Display();
    }
    else
        cout << "Result is negative\n";

    cout << "Division of amounts: ";
    if (b == Money())
        cout << "Division by zero!\n";
    else
        cout << a / b << endl;

    cout << "\nDivision by 2:\n";
    result = a / 2.0;
    result.Display();

    cout << "Multiplication by 2:\n";
    result = a * 2.0;
    result.Display();

    cout << "\nComparison:\n";

    if (a == b)
        cout << "Amounts are equal\n";
    else if (a > b)
        cout << "First amount is greater\n";
    else
        cout << "Second amount is greater\n";

    return 0;
}
