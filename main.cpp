#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

const std::string ADMIN_PASSWORD = "admin123";

struct Employee {
    std::string name;
    int age;
    std::string phone;
    std::string education;
    double experienceYears;
};

struct Vehicle {
    std::string company;
    std::string model;
    int year;
    std::string registration;
    int seatingCapacity;
    std::string color;
    std::string engine;
    std::string fuelType;
    std::string transmission;
    double salePrice;
    double rentalRate;
    bool forSale;
    bool rentAvailable;
};

std::vector<Employee> employees;
std::vector<Vehicle> vehicles;

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#endif
}

void setConsoleColor(unsigned short color) {
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
#else
    (void)color;
#endif
}

void pauseScreen() {
    std::string ignored;
    std::cout << "\nPress Enter to continue...";
    std::getline(std::cin, ignored);
}

void showWelcome() {
    clearScreen();
    setConsoleColor(11);
    std::cout << "========================================\n"
                 "       SHIFT AND DRIFT AUTOS\n"
                 "          Drive Beyond Thinking\n"
                 "========================================\n";
    setConsoleColor(7);
#ifdef _WIN32
    Sleep(500);
#endif
}

bool readLine(const std::string& prompt, std::string& value) {
    std::cout << prompt;
    if (!std::getline(std::cin, value)) {
        std::exit(0);
    }
    return true;
}

std::string readText(const std::string& prompt) {
    std::string value;
    do {
        readLine(prompt, value);
        if (value.empty()) {
            std::cout << "This field cannot be empty.\n";
        }
    } while (value.empty());
    return value;
}

int readInteger(const std::string& prompt, int minimum, int maximum) {
    for (;;) {
        std::string input;
        readLine(prompt, input);
        std::istringstream parser(input);
        int value;
        char extra;
        if ((parser >> value) && !(parser >> extra) &&
            value >= minimum && value <= maximum) {
            return value;
        }
        std::cout << "Enter a whole number from " << minimum << " to "
                  << maximum << ".\n";
    }
}

double readAmount(const std::string& prompt, double minimum,
                  double maximum = std::numeric_limits<double>::max()) {
    for (;;) {
        std::string input;
        readLine(prompt, input);
        std::istringstream parser(input);
        double value;
        char extra;
        if ((parser >> value) && !(parser >> extra) && std::isfinite(value) &&
            value >= minimum && value <= maximum) {
            return value;
        }
        std::cout << "Enter a valid amount from " << minimum << " to "
                  << maximum << ".\n";
    }
}

bool confirm(const std::string& prompt) {
    for (;;) {
        std::string answer;
        readLine(prompt + " (y/n): ", answer);
        if (answer == "y" || answer == "Y") {
            return true;
        }
        if (answer == "n" || answer == "N") {
            return false;
        }
        std::cout << "Please enter y or n.\n";
    }
}

std::string lower(const std::string& value) {
    std::string result = value;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return result;
}

bool containsIgnoreCase(const std::string& value, const std::string& query) {
    return lower(value).find(lower(query)) != std::string::npos;
}

bool equalsIgnoreCase(const std::string& left, const std::string& right) {
    return lower(left) == lower(right);
}

void printMoney(double amount) {
    std::cout << "$" << std::fixed << std::setprecision(2) << amount
              << std::defaultfloat;
}

void printEmployee(const Employee& employee, std::size_t number) {
    std::cout << std::left << std::setw(5) << number
              << std::setw(24) << employee.name
              << std::setw(7) << employee.age
              << std::setw(18) << employee.phone
              << std::setw(24) << employee.education
              << employee.experienceYears << " years\n";
}

void printEmployeeHeader() {
    std::cout << std::left << std::setw(5) << "#"
              << std::setw(24) << "Name"
              << std::setw(7) << "Age"
              << std::setw(18) << "Phone"
              << std::setw(24) << "Education"
              << "Experience\n"
              << std::string(90, '-') << '\n';
}

void printVehicle(const Vehicle& vehicle, std::size_t number) {
    std::cout << std::left << std::setw(5) << number
              << std::setw(15) << vehicle.registration
              << std::setw(16) << vehicle.company
              << std::setw(18) << vehicle.model
              << std::setw(7) << vehicle.year
              << std::setw(12) << vehicle.fuelType
              << std::setw(13) << vehicle.transmission;
    printMoney(vehicle.salePrice);
    std::cout << "  " << (vehicle.forSale ? "Sale" : "-") << " / "
              << (vehicle.rentAvailable ? "Rent" : "-");
    if (vehicle.rentAvailable) {
        std::cout << " (";
        printMoney(vehicle.rentalRate);
        std::cout << "/day)";
    }
    std::cout << '\n';
}

void printVehicleHeader() {
    std::cout << std::left << std::setw(5) << "#"
              << std::setw(15) << "Registration"
              << std::setw(16) << "Company"
              << std::setw(18) << "Model"
              << std::setw(7) << "Year"
              << std::setw(12) << "Fuel"
              << std::setw(13) << "Transmission"
              << "Sale price  Availability\n"
              << std::string(115, '-') << '\n';
}

void printVehicles(const std::vector<std::size_t>& indexes) {
    if (indexes.empty()) {
        std::cout << "No matching vehicles found.\n";
        return;
    }
    printVehicleHeader();
    for (std::size_t i = 0; i < indexes.size(); ++i) {
        printVehicle(vehicles[indexes[i]], i + 1);
    }
}

std::vector<std::size_t> allVehicleIndexes(bool rentalsOnly = false) {
    std::vector<std::size_t> indexes;
    for (std::size_t i = 0; i < vehicles.size(); ++i) {
        if (!rentalsOnly || vehicles[i].rentAvailable) {
            indexes.push_back(i);
        }
    }
    return indexes;
}

std::vector<std::size_t> saleableVehicleIndexes() {
    std::vector<std::size_t> indexes;
    for (std::size_t i = 0; i < vehicles.size(); ++i) {
        if (vehicles[i].forSale) {
            indexes.push_back(i);
        }
    }
    return indexes;
}

int chooseEmployeeByName() {
    const std::string name = readText("Enter employee name: ");
    std::vector<std::size_t> matches;
    for (std::size_t i = 0; i < employees.size(); ++i) {
        if (containsIgnoreCase(employees[i].name, name)) {
            matches.push_back(i);
        }
    }
    if (matches.empty()) {
        std::cout << "No employee matched that name.\n";
        return -1;
    }
    printEmployeeHeader();
    for (std::size_t i = 0; i < matches.size(); ++i) {
        printEmployee(employees[matches[i]], i + 1);
    }
    const int choice = readInteger("Select employee number: ", 1,
                                   static_cast<int>(matches.size()));
    return static_cast<int>(matches[choice - 1]);
}

void addEmployee() {
    Employee employee;
    std::cout << "\n--- Add Employee ---\n";
    employee.name = readText("Full name: ");
    employee.age = readInteger("Age: ", 16, 100);
    employee.phone = readText("Phone: ");
    employee.education = readText("Education/qualification: ");
    employee.experienceYears = readAmount("Experience in years: ", 0, 80);
    employees.push_back(employee);
    std::cout << "Employee added successfully.\n";
}

void viewEmployees() {
    std::cout << "\n--- Employees ---\n";
    if (employees.empty()) {
        std::cout << "No employees have been registered.\n";
        return;
    }
    printEmployeeHeader();
    for (std::size_t i = 0; i < employees.size(); ++i) {
        printEmployee(employees[i], i + 1);
    }
}

void searchEmployee() {
    const int index = chooseEmployeeByName();
    if (index >= 0) {
        std::cout << "Employee record found.\n";
    }
}

void updateEmployee() {
    const int index = chooseEmployeeByName();
    if (index < 0) {
        return;
    }
    Employee& employee = employees[index];
    std::cout << "Enter replacement details:\n";
    employee.name = readText("Full name: ");
    employee.age = readInteger("Age: ", 16, 100);
    employee.phone = readText("Phone: ");
    employee.education = readText("Education/qualification: ");
    employee.experienceYears = readAmount("Experience in years: ", 0, 80);
    std::cout << "Employee updated successfully.\n";
}

void removeEmployee() {
    const int index = chooseEmployeeByName();
    if (index >= 0 && confirm("Remove this employee")) {
        employees.erase(employees.begin() + index);
        std::cout << "Employee removed.\n";
    }
}

bool registrationExists(const std::string& registration) {
    for (std::size_t i = 0; i < vehicles.size(); ++i) {
        if (equalsIgnoreCase(vehicles[i].registration, registration)) {
            return true;
        }
    }
    return false;
}

void addVehicle() {
    Vehicle vehicle;
    std::cout << "\n--- Add Vehicle ---\n";
    vehicle.company = readText("Company: ");
    vehicle.model = readText("Model: ");
    vehicle.year = readInteger("Year: ", 1886, 2100);
    do {
        vehicle.registration = readText("Registration number: ");
        if (registrationExists(vehicle.registration)) {
            std::cout << "That registration is already in inventory.\n";
        }
    } while (registrationExists(vehicle.registration));
    vehicle.seatingCapacity = readInteger("Seating capacity: ", 1, 100);
    vehicle.color = readText("Color: ");
    vehicle.engine = readText("Engine: ");
    vehicle.fuelType = readText("Fuel type: ");
    vehicle.transmission = readText("Transmission: ");
    vehicle.salePrice = readAmount("Sale price: ", 0);
    vehicle.forSale = confirm("Available for sale");
    vehicle.rentAvailable = confirm("Available for rent");
    vehicle.rentalRate = vehicle.rentAvailable
                             ? readAmount("Rental rate per day: ", 0)
                             : 0;
    vehicles.push_back(vehicle);
    std::cout << "Vehicle added successfully.\n";
}

void viewInventory(bool rentalsOnly) {
    std::cout << (rentalsOnly ? "\n--- Vehicles Available for Rent ---\n"
                              : "\n--- Showroom Inventory ---\n");
    printVehicles(allVehicleIndexes(rentalsOnly));
}

int chooseVehicleByRegistration() {
    const std::string registration = readText("Enter vehicle registration: ");
    for (std::size_t i = 0; i < vehicles.size(); ++i) {
        if (equalsIgnoreCase(vehicles[i].registration, registration)) {
            return static_cast<int>(i);
        }
    }
    std::cout << "No vehicle has that registration.\n";
    return -1;
}

int chooseVehicleBySearch() {
    const std::string query = readText("Enter model or registration: ");
    std::vector<std::size_t> matches;
    for (std::size_t i = 0; i < vehicles.size(); ++i) {
        if (containsIgnoreCase(vehicles[i].model, query) ||
            containsIgnoreCase(vehicles[i].registration, query)) {
            matches.push_back(i);
        }
    }
    if (matches.empty()) {
        std::cout << "No vehicle matched that search.\n";
        return -1;
    }
    printVehicles(matches);
    if (matches.size() == 1) {
        return static_cast<int>(matches[0]);
    }
    const int choice = readInteger("Select vehicle number: ", 1,
                                   static_cast<int>(matches.size()));
    return static_cast<int>(matches[choice - 1]);
}

void searchVehicle() {
    chooseVehicleBySearch();
}

void removeVehicle() {
    const int index = chooseVehicleBySearch();
    if (index >= 0 && confirm("Remove this vehicle from inventory")) {
        vehicles.erase(vehicles.begin() + index);
        std::cout << "Vehicle removed.\n";
    }
}

void inventoryMenu() {
    for (;;) {
        std::cout << "\n--- Vehicle Inventory Management ---\n"
                     "1. Add vehicle\n"
                     "2. View complete inventory\n"
                     "3. View vehicles available for rent\n"
                     "4. Search by model or registration\n"
                     "5. Remove vehicle\n"
                     "0. Back\n";
        const int choice = readInteger("Choice: ", 0, 5);
        if (choice == 0) return;
        if (choice == 1) addVehicle();
        if (choice == 2) viewInventory(false);
        if (choice == 3) viewInventory(true);
        if (choice == 4) searchVehicle();
        if (choice == 5) removeVehicle();
        pauseScreen();
    }
}

void employeeMenu() {
    for (;;) {
        std::cout << "\n--- Employee Management ---\n"
                     "1. Add employee\n"
                     "2. View all employees\n"
                     "3. Search employee by name\n"
                     "4. Update employee by name\n"
                     "5. Remove employee by name\n"
                     "0. Back\n";
        const int choice = readInteger("Choice: ", 0, 5);
        if (choice == 0) return;
        if (choice == 1) addEmployee();
        if (choice == 2) viewEmployees();
        if (choice == 3) searchEmployee();
        if (choice == 4) updateEmployee();
        if (choice == 5) removeEmployee();
        pauseScreen();
    }
}

bool administratorLogin() {
    std::string password;
    readLine("Administrator password: ", password);
    if (password == ADMIN_PASSWORD) {
        std::cout << "Access granted.\n";
        return true;
    }
    std::cout << "Incorrect password.\n";
    return false;
}

void administratorMenu() {
    if (!administratorLogin()) return;
    for (;;) {
        std::cout << "\n--- Administrator Panel ---\n"
                     "1. Employee management\n"
                     "2. Vehicle inventory management\n"
                     "0. Back\n";
        const int choice = readInteger("Choice: ", 0, 2);
        if (choice == 0) return;
        if (choice == 1) employeeMenu();
        if (choice == 2) inventoryMenu();
    }
}

void showCustomerCatalog() {
    std::vector<std::size_t> results = saleableVehicleIndexes();
    for (;;) {
        std::cout << "\n--- Buy a Car: Vehicle Discovery ---\n"
                     "1. Browse current results\n"
                     "2. Search by model name\n"
                     "3. Search by company name\n"
                     "4. Filter by fuel type\n"
                     "5. Filter by transmission\n"
                     "6. Sort by price (low to high)\n"
                     "7. Sort by price (high to low)\n"
                     "8. Reset results\n"
                     "0. Back\n";
        const int choice = readInteger("Choice: ", 0, 8);
        if (choice == 0) return;
        if (choice == 1) {
            printVehicles(results);
        } else if (choice == 2 || choice == 3 ||
                   choice == 4 || choice == 5) {
            const std::string query = readText(
                choice == 2 ? "Model name: " :
                choice == 3 ? "Company name: " :
                choice == 4 ? "Fuel type: " : "Transmission: ");
            std::vector<std::size_t> filtered;
            for (std::size_t i = 0; i < results.size(); ++i) {
                const Vehicle& vehicle = vehicles[results[i]];
                const std::string& field = choice == 2 ? vehicle.model :
                                           choice == 3 ? vehicle.company :
                                           choice == 4 ? vehicle.fuelType :
                                                         vehicle.transmission;
                if (containsIgnoreCase(field, query)) {
                    filtered.push_back(results[i]);
                }
            }
            results.swap(filtered);
            printVehicles(results);
        } else if (choice == 6 || choice == 7) {
            std::stable_sort(results.begin(), results.end(),
                [choice](std::size_t left, std::size_t right) {
                    return choice == 6
                               ? vehicles[left].salePrice < vehicles[right].salePrice
                               : vehicles[left].salePrice > vehicles[right].salePrice;
                });
            printVehicles(results);
        } else if (choice == 8) {
            results = saleableVehicleIndexes();
            std::cout << "Catalog filters and sorting have been reset.\n";
        }
        pauseScreen();
    }
}

void printReceipt(const std::string& title, const std::string& customer,
                  const Vehicle& vehicle, double amount) {
    std::cout << "\n========== " << title << " ==========\n"
              << "Customer: " << customer << '\n'
              << "Vehicle: " << vehicle.company << " " << vehicle.model
              << " (" << vehicle.year << ")\n"
              << "Registration: " << vehicle.registration << '\n'
              << "Amount due: ";
    printMoney(amount);
    std::cout << "\n================================\n";
}

void purchaseVehicle() {
    std::cout << "\n--- Vehicles Available for Purchase ---\n";
    printVehicles(saleableVehicleIndexes());
    const int index = chooseVehicleByRegistration();
    if (index < 0) return;
    Vehicle& vehicle = vehicles[index];
    if (!vehicle.forSale) {
        std::cout << "This vehicle is not currently available for sale.\n";
        return;
    }
    const std::string customer = readText("Customer name: ");
    if (confirm("Confirm purchase")) {
        vehicle.forSale = false;
        printReceipt("PURCHASE BILL", customer, vehicle, vehicle.salePrice);
    }
}

void rentVehicle() {
    viewInventory(true);
    const int index = chooseVehicleByRegistration();
    if (index < 0) return;
    const Vehicle& vehicle = vehicles[index];
    if (!vehicle.rentAvailable) {
        std::cout << "This vehicle is not currently available for rent.\n";
        return;
    }
    const std::string customer = readText("Customer name: ");
    const int days = readInteger("Rental duration in days: ", 1, 3650);
    printReceipt("RENTAL BILL", customer, vehicle,
                 vehicle.rentalRate * days);
}

void financeCalculator() {
    std::vector<std::size_t> saleable;
    for (std::size_t i = 0; i < vehicles.size(); ++i) {
        if (vehicles[i].forSale) saleable.push_back(i);
    }
    printVehicles(saleable);
    const int index = chooseVehicleByRegistration();
    if (index < 0) return;
    const Vehicle& vehicle = vehicles[index];
    if (!vehicle.forSale) {
        std::cout << "Finance estimates are available only for vehicles for sale.\n";
        return;
    }
    const double downPayment = readAmount("Down payment: ", 0, vehicle.salePrice);
    const int months = readInteger("Finance term in months: ", 1, 360);
    const double principal = vehicle.salePrice - downPayment;
    const double monthlyRate = 0.07 / 12.0;
    const double factor = std::pow(1.0 + monthlyRate, months);
    const double monthlyPayment = principal == 0
                                      ? 0
                                      : principal * monthlyRate * factor /
                                            (factor - 1.0);
    std::cout << "\n--- Finance Estimate ---\n"
              << "Vehicle: " << vehicle.company << " " << vehicle.model << '\n'
              << "Down payment: ";
    printMoney(downPayment);
    std::cout << "\nEstimated monthly payment (7% APR): ";
    printMoney(monthlyPayment);
    std::cout << "\nEstimated total of payments: ";
    printMoney(monthlyPayment * months);
    std::cout << "\nThis is an estimate; final terms are subject to approval.\n";
}

void customerServicesMenu() {
    for (;;) {
        std::cout << "\n--- Customer Services ---\n"
                     "1. Purchase a vehicle\n"
                     "2. Rent a vehicle\n"
                     "3. Billing and finance estimate\n"
                     "0. Back\n";
        const int choice = readInteger("Choice: ", 0, 3);
        if (choice == 0) return;
        if (choice == 1) purchaseVehicle();
        if (choice == 2) rentVehicle();
        if (choice == 3) financeCalculator();
        pauseScreen();
    }
}

void customerMenu() {
    for (;;) {
        std::cout << "\n--- Customer Panel ---\n"
                     "1. Buy a car / discover vehicles\n"
                     "2. Customer services (purchase, rental, billing)\n"
                     "0. Back\n";
        const int choice = readInteger("Choice: ", 0, 2);
        if (choice == 0) return;
        if (choice == 1) showCustomerCatalog();
        if (choice == 2) customerServicesMenu();
    }
}

}  // namespace

int main() {
    showWelcome();
    for (;;) {
        std::cout << "\n--- Main Menu ---\n"
                     "1. Administrator\n"
                     "2. Customer\n"
                     "0. Exit\n";
        const int choice = readInteger("Choice: ", 0, 2);
        if (choice == 0) {
            std::cout << "Thank you for visiting Shift and Drift AUTOS.\n";
            return 0;
        }
        if (choice == 1) administratorMenu();
        if (choice == 2) customerMenu();
    }
}
