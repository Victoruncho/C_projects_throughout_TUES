#include <iostream>
#include <string>
#include <cmath>
using namespace std;

class Operation {
public:
    string name;
    string symbol;

    virtual double execute(double n1, double n2) = 0;
    virtual Operation* clone() const = 0;

    Operation() {
        name = "default";
        symbol = "default";
    }

    Operation(const string& name, const string& symbol) {
        if (name.empty()) throw invalid_argument("Name is required");
        if (symbol.empty()) throw invalid_argument("Symbol is required");
        this->name = name;
        this->symbol = symbol;
    }

    Operation(const Operation& instance) {
        this->name = instance.name;
        this->symbol = instance.symbol;
    }

    Operation& operator=(const Operation& instance) {
        if (this != &instance) {
            this->name = instance.name;
            this->symbol = instance.symbol;
        }
        return *this;
    }

    virtual ~Operation() {
        cout << "Destruct Operation\n";
    }

    string getName() const {
        return name;
    }

    string getSymbol() const {
        return symbol;
    }
};

class AddOperation : public Operation {
public:
    AddOperation() : Operation("Addition", "+") {}
    AddOperation(const string& name, const string& symbol) : Operation(name, symbol) {}
    AddOperation(const AddOperation& instance) : Operation(instance) {}
    AddOperation& operator=(const AddOperation& instance) {
        Operation::operator=(instance);
        return *this;
    }
    double execute(double n1, double n2) override {
        return n1 + n2;
    }
    Operation* clone() const override {
        return new AddOperation(*this);
    }
    ~AddOperation() {
        cout << "Destruct AddOperation\n";
    }
};

class SubstractOperation : public Operation {
public:
    SubstractOperation() : Operation("Subtraction", "-") {}
    SubstractOperation(const string& name, const string& symbol) : Operation(name, symbol) {}
    SubstractOperation(const SubstractOperation& instance) : Operation(instance) {}
    SubstractOperation& operator=(const SubstractOperation& instance) {
        Operation::operator=(instance);
        return *this;
    }
    double execute(double n1, double n2) override {
        return n1 - n2;
    }
    Operation* clone() const override {
        return new SubstractOperation(*this);
    }
    ~SubstractOperation() {
        cout << "Destruct SubstractOperation\n";
    }
};

class MultiplyOperation : public Operation {
public:
    MultiplyOperation() : Operation("Multiplication", "*") {}
    MultiplyOperation(const string& name, const string& symbol) : Operation(name, symbol) {}
    MultiplyOperation(const MultiplyOperation& instance) : Operation(instance) {}
    MultiplyOperation& operator=(const MultiplyOperation& instance) {
        Operation::operator=(instance);
        return *this;
    }
    double execute(double n1, double n2) override {
        return n1 * n2;
    }
    Operation* clone() const override {
        return new MultiplyOperation(*this);
    }
    ~MultiplyOperation() {
        cout << "Destruct MultiplyOperation\n";
    }
};

class DivideOperation : public Operation {
public:
    DivideOperation() : Operation("Division", "/") {}
    DivideOperation(const string& name, const string& symbol) : Operation(name, symbol) {}
    DivideOperation(const DivideOperation& instance) : Operation(instance) {}
    DivideOperation& operator=(const DivideOperation& instance) {
        Operation::operator=(instance);
        return *this;
    }
    double execute(double n1, double n2) override {
        if (n2 == 0) throw invalid_argument("Cannot divide by zero.");
        return n1 / n2;
    }
    Operation* clone() const override {
        return new DivideOperation(*this);
    }
    ~DivideOperation() {
        cout << "Destruct DivideOperation\n";
    }
};

class PowerOperation : public Operation {
public:
    PowerOperation() : Operation("Power", "**") {}
    PowerOperation(const string& name, const string& symbol) : Operation(name, symbol) {}
    PowerOperation(const PowerOperation& instance) : Operation(instance) {}
    PowerOperation& operator=(const PowerOperation& instance) {
        Operation::operator=(instance);
        return *this;
    }
    double execute(double n1, double n2) override {
        return pow(n1, n2);
    }
    Operation* clone() const override {
        return new PowerOperation(*this);
    }
    ~PowerOperation() {
        cout << "Destruct PowerOperation\n";
    }
};

class RootOperation : public Operation {
public:
    RootOperation() : Operation("Rooting", "V") {}
    RootOperation(const string& name, const string& symbol) : Operation(name, symbol) {}
    RootOperation(const RootOperation& instance) : Operation(instance) {}
    RootOperation& operator=(const RootOperation& instance) {
        Operation::operator=(instance);
        return *this;
    }
    double execute(double n1, double n2) override {
        if (n2 == 0) throw invalid_argument("The root cannot be zero.");
        return pow(n1, 1.0 / n2);
    }
    Operation* clone() const override {
        return new RootOperation(*this);
    }
    ~RootOperation() {
        cout << "Destruct RootOperation\n";
    }
};

class Calculator {
private:
    string name;
    size_t numberOfSupportedOperations;
    size_t capacityForOperations;
    Operation** operations;
    static double numberOfSuccessfullCalculations;

public:
    Calculator() {
        name = "DefaultCalc";
        numberOfSupportedOperations = 0;
        capacityForOperations = 2;
        operations = new Operation*[capacityForOperations];
    }

    Calculator(const string& name, size_t n, Operation** ops) {
        if (name.empty()) throw invalid_argument("Name is required");
        this->name = name;
        if (n <= 0) throw invalid_argument("Number of operations must be positive");
        numberOfSupportedOperations = n;
        capacityForOperations = n * 2;
        operations = new Operation*[capacityForOperations];
        for (size_t i = 0; i < n; i++) {
            operations[i] = ops[i]->clone();
        }
    }

    Calculator(const Calculator& other) {
        name = other.name;
        numberOfSupportedOperations = other.numberOfSupportedOperations;
        capacityForOperations = other.capacityForOperations;
        operations = new Operation*[capacityForOperations];
        for (size_t i = 0; i < numberOfSupportedOperations; i++) {
            operations[i] = other.operations[i]->clone();
        }
    }

    Calculator& operator=(const Calculator& other) {
        if (this != &other) {
            for (size_t i = 0; i < numberOfSupportedOperations; i++)
                delete operations[i];
            delete[] operations;
            name = other.name;
            numberOfSupportedOperations = other.numberOfSupportedOperations;
            capacityForOperations = other.capacityForOperations;
            operations = new Operation*[capacityForOperations];
            for (size_t i = 0; i < numberOfSupportedOperations; i++) {
                operations[i] = other.operations[i]->clone();
            }
        }
        return *this;
    }

    ~Calculator() {
        for (size_t i = 0; i < numberOfSupportedOperations; i++) {
            delete operations[i];
        }
        delete[] operations;
        cout << "Destruct Calculator\n";
    }

    Calculator& addOperation(Operation* op) {
        if (numberOfSupportedOperations == capacityForOperations) {
            capacityForOperations *= 2;
            Operation** newOps = new Operation*[capacityForOperations];
            for (size_t i = 0; i < numberOfSupportedOperations; i++) {
                newOps[i] = operations[i];
            }
            delete[] operations;
            operations = newOps;
        }
        operations[numberOfSupportedOperations++] = op->clone();
        return *this;
    }

    void listSupportedOperations() const {
        cout << "Supported operations:\n";
        for (size_t i = 0; i < numberOfSupportedOperations; i++) {
            cout << operations[i]->getName() << " (" << operations[i]->getSymbol() << ")\n";
        }
    }

    void listInputFormat() const {
        cout << "Input format: <number1> <operation> <number2>\n";
    }

    void startCalculation() {
        double n1, n2;
        string opSymbol;

        cout << "Enter the first number: ";
        cin >> n1;
        cout << "Enter the symbol of the operation: ";
        cin >> opSymbol;
        cout << "Enter the second number: ";
        cin >> n2;

        for (size_t i = 0; i < numberOfSupportedOperations; i++) {
            if (operations[i]->getSymbol() == opSymbol) {
                double result = operations[i]->execute(n1, n2);
                cout << "Result: " << result << endl;
                numberOfSuccessfullCalculations++;
                return;
            }
        }
        cout << "Operation not supported.\n";
    }

    static double getNumberOfSuccessfullCalculations() {
        return numberOfSuccessfullCalculations;
    }
};

double Calculator::numberOfSuccessfullCalculations = 0;

void use_the_calc(Calculator& calc, bool first_time = true) {
    if (first_time == true) {
        cout<< "------------------------------\n";
        cout << "Welcome to the calculator!\n";
        cout << "What are you going to do with it?" << "\n";
    } else {
        cout << "------------------------------\n";
        cout << "Welcome back to the calculator!\n";
        cout << "What are you going to do with it next?" << "\n";
    }
    cout << "1. List supported Operations\n2. List input format\n3. Start calculation\n4. Exit\n";
    int choice;
    cin >> choice;
    switch (choice) {
        case 1:
            calc.listSupportedOperations();
            use_the_calc(calc, false);
            break;
        case 2:
            calc.listInputFormat();
            use_the_calc(calc, false);
            break;
        case 3:
            calc.startCalculation();
            use_the_calc(calc, false);
            break;
        case 4:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
            use_the_calc(calc, false);
            break;
    }
}

int main() {
    string name;
    do {
        cout << "Enter the name of the calculator: ";
        cin >> name;
    } while (name.empty());

    int numberOfOperations;
    do {
        cout << "Enter the number of operations: ";
        cin >> numberOfOperations;
    } while (numberOfOperations <= 0);

    cout << "Enter the operations:\n";
    Operation** operations = new Operation*[numberOfOperations];
    for (int i = 0; i < numberOfOperations; i++) {
        string operationName, operationSymbol;
        cout << "Enter the name of the operation: ";
        cin >> operationName;
        cout << "Enter the symbol of the operation: ";
        cin >> operationSymbol;

        if (operationSymbol == "+" && operationName == "Addition") {
            operations[i] = new AddOperation(operationName, operationSymbol);
        } else if (operationSymbol == "-" && operationName == "Substraction") {
            operations[i] = new SubstractOperation(operationName, operationSymbol);
        } else if (operationSymbol == "*" && operationName == "Multiplication") {
            operations[i] = new MultiplyOperation(operationName, operationSymbol);
        } else if (operationSymbol == "/" && operationName == "Division") {
            operations[i] = new DivideOperation(operationName, operationSymbol);
        } else if (operationSymbol == "**" && operationName == "Power") {
            operations[i] = new PowerOperation(operationName, operationSymbol);
        } else if (operationSymbol == "V" && operationName == "Rooting") {
            operations[i] = new RootOperation(operationName, operationSymbol);
        } else {
            cout << "Invalid operation symbol. Try another one.\n";
            i--;
        }
    }

    Calculator calc(name, numberOfOperations, operations);

    for (int i = 0; i < numberOfOperations; i++) {
        delete operations[i];
    }
    delete[] operations;


    use_the_calc(calc, true);
}
