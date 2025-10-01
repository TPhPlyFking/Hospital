# 🏥 Hospital Management System

## 📌 Introduction
The **Hospital Management System** is a C++ project designed to simulate how hospitals manage patients, doctors, and medical appointments. The goal of this program is to apply **Object-Oriented Programming (OOP)** principles such as encapsulation, inheritance, and polymorphism in a practical and meaningful way.  
This project can serve as a foundation for students who want to understand how software systems are used in healthcare to manage essential information and streamline operations.

## ⚙️ System Overview
The system is built around several core classes that represent real-world hospital entities:

- **Appointments**: Stores and manages appointment details such as date, time, doctor ID, patient name, reason, and status. It allows displaying and updating appointment information.
- **Patients**: Represents general patient data including name, ID, age, and medical history. Patients can update their medical records and schedule appointments with doctors.
- **Doctor**: Represents doctors with their name, ID, and specialty. Doctors can view their list of appointments and update their status (scheduled, completed, or canceled).
- **ChronicPatient**: Inherits from `Patients` and is used to manage patients suffering from long-term health issues.
- **AcutePatient**: Also inherits from `Patients`, but focuses on short-term illnesses with an additional field for symptoms.

## 🚀 Key Features
- Patient management: create, display, and update patient medical history.  
- Appointment scheduling: patients can request and store appointments with doctors.  
- Doctor management: doctors can view appointments assigned to them.  
- Appointment updates: doctors can mark appointments as completed or canceled.  
- Inheritance for patient types: supports both chronic and acute patients for realistic categorization.

   https://chatgpt.com/?model=auto

## 🛠️ How to Run
1. Compile the program:
   ```bash
   g++ main.cpp -o hospital

   https://chatgpt.com/?model=auto
