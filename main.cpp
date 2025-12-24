#include <iostream>
#include <string>

using namespace std;

class PaymentMethod {
public:
    virtual void pay(double amount) = 0;
    virtual ~PaymentMethod() {}
};



class CreditCard : public PaymentMethod {
public:
    void pay(double amount) override { 
        cout << "Paid " << amount << " Credit Card" ; 
    }
};

class PayPal : public PaymentMethod {
public:
    void pay(double amount) override { 
        cout << "Paid " << amount << "  PayPal" ; 
    }
};



class Bitcoin : public PaymentMethod {
public:
    void pay(double amount) override { 
        cout << "Paid " << amount << "  Bitcoin" ; 
    }
};

class PaymentProcessing {

    private:
    PaymentMethod** methods; 
    int count;               
    int capacity;        

    void resize() {
        capacity *= 2;
        PaymentMethod** newArray = new PaymentMethod*[capacity];
        for (int i = 0; i < count; i++) {
            newArray[i] = methods[i];
        }
        delete[] methods;
        methods = newArray;
    }

public:
    PaymentProcessing(int initialCapacity = 2) {
        count = 0;
        capacity = initialCapacity;
        methods = new PaymentMethod*[capacity];
    }

    void addMethod(int type) {
        if (count == capacity) {
            resize();
        }

        switch (type) {
            case 0: methods[count++] = new CreditCard(); break;
            case 1: methods[count++] = new PayPal();     break;
            case 2: methods[count++] = new Bitcoin();    break;
            default: cout << "invalid selection" << endl; break;
        }
    }

    void payWith(int index, double amount) {
        if (index >= 0 && index < count) {
            methods[index]->pay(amount);
        } else {
            cout << "invalid index" << endl;
        }
    }

    ~PaymentProcessing() {
        for (int i = 0; i < count; i++) {
            delete methods[i]; 
        }
        delete[] methods;     
    }
};

int main() {
    PaymentProcessing processor(2);

    processor.addMethod(0); 
    processor.addMethod(1); 
    processor.addMethod(1); 
    processor.addMethod(2); 
    processor.payWith(0, 150.0);cout<<'\n';
    processor.payWith(1, 45.50);cout<<'\n';
    processor.payWith(2, 12.0);cout<<'\n';
    processor.payWith(3, 0.4);cout<<'\n';
    processor.payWith(5, 10.0);cout<<'\n';

    return 0;
}