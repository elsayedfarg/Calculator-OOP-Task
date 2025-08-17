#include <iostream>
using namespace std;

class clsCalculator {
private:
    enum enOperation {
        None = 0,
        Addition = 1,
        Subtraction = 2,
        Multiplication = 3,
        Division = 4
    };

    float _Result = 0;
    float _LastNumber = 0;
    enOperation _LastOperation = None;
    float _PreviousResult = 0;
    enOperation _PreviousOperation = None;

    bool _IsZero(float number)
    {
        return number == 0;
    }

    string OperationToString(enOperation op)
    {
        switch (op)
        {
        case Addition: return "Addition";
        case Subtraction: return "Subtraction";
        case Multiplication: return "Multiplication";
        case Division: return "Division";
        default: return "None";
        }
    }

public:
    void Add(float number)
    {
        _LastNumber = number;
        _PreviousResult = _Result;
        _Result += number;
        _LastOperation = Addition;
    }

    void Subtract(float number)
    {
        _LastNumber = number;
        _PreviousResult = _Result;
        _Result -= number;
        _LastOperation = Subtraction;
    }

    void Divide(float number)
    {
        _LastNumber = number;
        _PreviousResult = _Result;
        if (_IsZero(number))
        {
            cout << "Warning: division by zero. Using 1 instead.\n";
            number = 1;
        }
        _Result /= number;
        _LastOperation = Division;
    }

    void Multiply(float number)
    {
        _LastNumber = number;
        _PreviousResult = _Result;
        _Result *= number;
        _LastOperation = Multiplication;
    }

    float GetFinalResult()
    {
        return _Result;
    }

    void CancelLastOperation()
    {
        _Result = _PreviousResult;
        _PreviousOperation = _LastOperation;
        _LastOperation = None;
        _LastNumber = 0;
    }

    void Clear()
    {
        _LastNumber = 0;
        _PreviousResult = 0;
        _Result = 0;
        _LastOperation = None;
        _PreviousOperation = None;
        cout << "Result after clear is: " << _Result << '\n';
    }

    void PrintResult()
    {
        switch (_LastOperation)
        {
        case Addition:
            cout << "Result after adding " << _LastNumber << " is: " << _Result << '\n';
            break;
        case Subtraction:
            cout << "Result after subtracting " << _LastNumber << " is: " << _Result << '\n';
            break;
        case Division:
            cout << "Result after dividing " << _LastNumber << " is: " << _Result << '\n';
            break;
        case Multiplication:
            cout << "Result after multiplying " << _LastNumber << " is: " << _Result << '\n';
            break;
        case None:
            cout << "Result after cancelling last operation ("
                << OperationToString(_PreviousOperation)
                << ") is: " << _Result << '\n';
            break;
        default:
            break;
        }
    }
};

int main()
{
    clsCalculator calculator;

    calculator.Clear();

    calculator.Add(10);
    calculator.PrintResult();

    calculator.Add(100);
    calculator.PrintResult();

    calculator.Subtract(20);
    calculator.PrintResult();

    calculator.Divide(0);
    calculator.PrintResult();

    calculator.Divide(2);
    calculator.PrintResult();

    calculator.Multiply(3);
    calculator.PrintResult();

    calculator.CancelLastOperation();
    calculator.PrintResult();

    calculator.Multiply(3);
    calculator.PrintResult();

    calculator.Clear();

    return 0;
}
