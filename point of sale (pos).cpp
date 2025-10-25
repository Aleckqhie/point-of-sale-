#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <array>
#include <string>
#include <ctime>
#include <cstdlib>
#include <iomanip>

using namespace std;

struct PaymentDetails {
    int paymentId;
    string paymentMethod;
    double amount;
    string transactionTime;
    string status;
    string authorizationCode;
};

class PaymentProcessor {
private:
    static int nextPaymentId;
    PaymentDetails* currentPayment;

public:
    PaymentProcessor();
    ~PaymentProcessor();

    bool processCashPayment(double amount, double tendered);
    bool processCardPayment(double amount, string cardNumber, string expiry, string cvv, string cardType);
    bool processMobilePayment(double amount, string mobileProvider);

    void displayPaymentReceipt();
    double calculateChange(double amount, double tendered);
    string generateAuthorizationCode();
    bool validateCard(string cardNumber, string expiry, string cvv);
};

int PaymentProcessor::nextPaymentId = 1001;

PaymentProcessor::PaymentProcessor() {
    currentPayment = nullptr;
}

PaymentProcessor::~PaymentProcessor() {
    if (currentPayment != nullptr) {
        delete currentPayment;
        currentPayment = nullptr;
    }
}

string PaymentProcessor::generateAuthorizationCode() {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    string code = "AUTH-";
    for (int i = 0; i < 6; i++) code += charset[rand() % (sizeof(charset) - 1)];
    return code;
}

double PaymentProcessor::calculateChange(double amount, double tendered) {
    return tendered - amount;
}

bool PaymentProcessor::validateCard(string cardNumber, string expiry, string cvv) {
    if (cardNumber.length() != 16) return false;
    if (expiry.length() != 5 || expiry[2] != '/') return false;
    if (cvv.length() < 3 || cvv.length() > 4) return false;
    return true;
}

bool PaymentProcessor::processCashPayment(double amount, double tendered) {
    if (tendered < amount) {
        cout << "ERROR: Insufficient cash." << endl;
        ofstream errorLog("payment_errors.log", ios::app);
        errorLog << "Cash payment failed: insufficient cash." << endl;
        return false;
    }

    currentPayment = new PaymentDetails();
    currentPayment->paymentId = nextPaymentId++;
    currentPayment->paymentMethod = "Cash";
    currentPayment->amount = amount;
    currentPayment->transactionTime = __TIME__;
    currentPayment->status = "Completed";
    currentPayment->authorizationCode = "N/A";

    double change = calculateChange(amount, tendered);

    cout << fixed << setprecision(2);
    cout << "\n=== CASH PAYMENT ===" << endl;
    cout << "Amount Due: $" << amount << endl;
    cout << "Cash Tendered: $" << tendered << endl;
    cout << "Change Due: $" << change << endl;
    cout << "Payment Status: APPROVED" << endl;
    cout << "Transaction ID: PAY-" << currentPayment->paymentId << endl;
    cout << "Thank you for your purchase!" << endl;

    ofstream file("transactions.txt", ios::app);
    file << "PAY-" << currentPayment->paymentId << ", Cash, $" << amount << ", Completed\n";

    return true;
}

bool PaymentProcessor::processCardPayment(double amount, string cardNumber, string expiry, string cvv, string cardType) {
    if (!validateCard(cardNumber, expiry, cvv)) {
        cout << "ERROR: Invalid card details." << endl;
        ofstream errorLog("payment_errors.log", ios::app);
        errorLog << "Card payment failed: invalid card details." << endl;
        return false;
    }

    currentPayment = new PaymentDetails();
    currentPayment->paymentId = nextPaymentId++;
    currentPayment->paymentMethod = cardType;
    currentPayment->amount = amount;
    currentPayment->transactionTime = __TIME__;
    currentPayment->authorizationCode = generateAuthorizationCode();

    bool approved = rand() % 2;

    if (approved) {
        currentPayment->status = "Completed";
        cout << "\n=== " << cardType << " PAYMENT ===" << endl;
        cout << "Amount: $" << amount << endl;
        cout << "Card Number: **** **** **** " << cardNumber.substr(12) << endl;
        cout << "Processing..." << endl;
        cout << "Authorization Code: " << currentPayment->authorizationCode << endl;
        cout << "Transaction ID: PAY-" << currentPayment->paymentId << endl;
        cout << "Status: COMPLETED\n";

        ofstream file("transactions.txt", ios::app);
        file << "PAY-" << currentPayment->paymentId << ", " << cardType << ", $" << amount << ", Completed\n";
        return true;
    } else {
        currentPayment->status = "Failed";
        cout << "\nERROR: Payment Declined\nReason: Insufficient Funds" << endl;
        ofstream errorLog("payment_errors.log", ios::app);
        errorLog << "Card declined for PAY-" << currentPayment->paymentId << endl;
        return false;
    }
}

bool PaymentProcessor::processMobilePayment(double amount, string mobileProvider) {
    currentPayment = new PaymentDetails();
    currentPayment->paymentId = nextPaymentId++;
    currentPayment->paymentMethod = mobileProvider;
    currentPayment->amount = amount;
    currentPayment->transactionTime = __TIME__;

    bool success = rand() % 2;
    if (success) {
        currentPayment->status = "Completed";
        currentPayment->authorizationCode = generateAuthorizationCode();
        cout << "\n=== MOBILE PAYMENT ===" << endl;
        cout << "Provider: " << mobileProvider << endl;
        cout << "Amount: $" << amount << endl;
        cout << "Authorization Code: " << currentPayment->authorizationCode << endl;
        cout << "Status: COMPLETED\n";

        ofstream file("transactions.txt", ios::app);
        file << "PAY-" << currentPayment->paymentId << ", " << mobileProvider << ", $" << amount << ", Completed\n";
        return true;
    } else {
        currentPayment->status = "Failed";
        cout << "\nERROR: Mobile Payment Failed\nReason: Timeout or Network Error" << endl;
        ofstream errorLog("payment_errors.log", ios::app);
        errorLog << "Mobile payment failed for PAY-" << currentPayment->paymentId << endl;
        return false;
    }
}

void runPOSSystem() {
    srand(time(0));
    PaymentProcessor processor;
    int choice;
    double amount, tendered;

    do {
        cout << "\n=== PAYMENT PROCESSING SYSTEM ===" << endl;
        cout << "1. Cash Payment" << endl;
        cout << "2. Credit Card Payment" << endl;
        cout << "3. Debit Card Payment" << endl;
        cout << "4. Mobile Payment" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter amount: $";
                cin >> amount;
                cout << "Enter tendered amount: $";
                cin >> tendered;
                processor.processCashPayment(amount, tendered);
                break;
            case 2: {
                string cardNumber, expiry, cvv;
                cout << "Enter amount: $";
                cin >> amount;
                cout << "Enter card number: ";
                cin >> cardNumber;
                cout << "Enter expiry (MM/YY): ";
                cin >> expiry;
                cout << "Enter CVV: ";
                cin >> cvv;
                processor.processCardPayment(amount, cardNumber, expiry, cvv, "Credit Card");
                break;
            }
            case 3: {
                string cardNumber, expiry, cvv;
                cout << "Enter amount: $";
                cin >> amount;
                cout << "Enter card number: ";
                cin >> cardNumber;
                cout << "Enter expiry (MM/YY): ";
                cin >> expiry;
                cout << "Enter CVV: ";
                cin >> cvv;
                processor.processCardPayment(amount, cardNumber, expiry, cvv, "Debit Card");
                break;
            }
            case 4: {
                string provider;
                cout << "Enter amount: $";
                cin >> amount;
                cout << "Enter Mobile Provider (PayPal/ApplePay/GooglePay): ";
                cin >> provider;
                processor.processMobilePayment(amount, provider);
                break;
            }
        }
    } while (choice != 5);
}

int main() {
    runPOSSystem();
    return 0;
}
