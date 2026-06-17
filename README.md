# MediCore Hospital Management System

A desktop based Hospital Management System developed in C++ using Object-Oriented Programming principles and SFML. The system manages patients, doctors, appointments, prescriptions, billing, and medical records with persistent file storage.


## Features

- Secure login system for Patients, Doctors and Admin.
- Appointment booking and cancellation.
- Doctor scheduling and appointment management.
- Prescription generation and medical record tracking.
- Billing and payment management.
- Patient balance top-up functionality.
- Daily hospital reporting.
- Security log tracking for failed login attempts.
- Persistent storage using text files.
- Graphical user interface developed using SFML.


## OOP Concepts Implemented

### Inheritance
- Abstract base class 'Person'
- Derived classes:
  - Patient
  - Doctor
  - Admin

### Polymorphism
- Virtual functions in the Person class.
- Runtime polymorphism through overridden methods.

### Encapsulation
- Data members kept private/protected.
- Controlled access through member functions.

### Abstraction
- Person implemented as an abstract class with pure virtual functions.

### Operator Overloading
- '+=' and '-=' for patient balance management.
- '==' for Patient, Doctor and Appointment comparison.
- '<<' for formatted object output.

### Templates
- Generic 'Storage<T>' class for managing system entities.

### Exception Handling
- HospitalException
- FileNotFoundException
- InvalidInputException
- InsufficientFundsException
- SlotUnavailableException

## Technologies Used

- C++
- Object-Oriented Programming (OOP)
- SFML (Simple and Fast Multimedia Library)
- File Handling
- Dynamic Memory Allocation
- Templates
- Exception Handling

## Main Classes

- Person (Abstract Base Class)
- Patient
- Doctor
- Admin
- Appointment
- Bill
- Prescription
- Storage<T>
- FileHandler
- Validator
- HospitalException and derived exceptions


## Learning Outcomes

Through this project, I gained hands-on experience with:

- Advanced C++ programming
- Object-Oriented Design
- GUI development using SFML
- File-based data persistence
- Template programming
- Operator overloading
- Exception handling
- Dynamic memory management


## How to Run

1. Clone the repository.

git clone <repository-link>

2. Open the project in Visual Studio.

3. Install and configure SFML.

4. Build and run the project.

5. Ensure all required .txt files are present in the executable directory.

## Author
Khadija Majeed

## Screenshots

### Login Screen


### Patient Dashboard

### Appointment Booking
# MediCore Hospital Management System

A desktop-based Hospital Management System developed in C++ using Object-Oriented Programming principles and SFML. The system manages patients, doctors, appointments, prescriptions, billing, and medical records with persistent file storage.


## Features

- Secure login system for Patients, Doctors, and Admin.
- Appointment booking and cancellation.
- Doctor scheduling and appointment management.
- Prescription generation and medical record tracking.
- Billing and payment management.
- Patient balance top-up functionality.
- Daily hospital reporting.
- Security log tracking for failed login attempts.
- Persistent storage using text files.
- Graphical user interface developed using SFML.


## OOP Concepts Implemented

### Inheritance
- Abstract base class `Person`
- Derived classes:
  - Patient
  - Doctor
  - Admin

### Polymorphism
- Virtual functions in the Person class.
- Runtime polymorphism through overridden methods.

### Encapsulation
- Data members kept private/protected.
- Controlled access through member functions.

### Abstraction
- Person implemented as an abstract class with pure virtual functions.

### Operator Overloading
- `+=` and `-=` for patient balance management.
- `==` for Patient, Doctor, and Appointment comparison.
- `<<` for formatted object output.

### Templates
- Generic `Storage<T>` class for managing system entities.

### Exception Handling
- HospitalException
- FileNotFoundException
- InvalidInputException
- InsufficientFundsException
- SlotUnavailableException

## Technologies Used

- C++
- Object-Oriented Programming (OOP)
- SFML (Simple and Fast Multimedia Library)
- File Handling
- Dynamic Memory Allocation
- Templates
- Exception Handling

## Main Classes

- Person (Abstract Base Class)
- Patient
- Doctor
- Admin
- Appointment
- Bill
- Prescription
- Storage<T>
- FileHandler
- Validator
- HospitalException and derived exceptions


## Learning Outcomes

Through this project, I gained hands-on experience with:

- Advanced C++ programming
- Object-Oriented Design
- GUI development using SFML
- File-based data persistence
- Template programming
- Operator overloading
- Exception handling
- Dynamic memory management


## How to Run

1. Clone the repository.

git clone <repository-link>

2. Open the project in Visual Studio.

3. Install and configure SFML.

4. Build and run the project.

5. Ensure all required .txt files are present in the executable directory.


## Author
Khadija Majeed

