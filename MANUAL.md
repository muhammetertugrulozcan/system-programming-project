# Student Information System - User Manual

## 1. Introduction

Student Information System is a terminal-based application
for managing student records stored in PostgreSQL.

The application supports creating, listing, searching,
updating and deleting student records.

## 2. Starting the Application

From the project root directory:

    ./scripts/start.sh

For a fresh application build:

    ./scripts/start.sh --build

The interactive menu is displayed after PostgreSQL becomes ready.

## 3. Main Menu

    === Student Information System ===
    1. Add Student
    2. List All Students
    3. Search Students
    4. Update Student
    5. Delete Student
    0. Exit

Enter the corresponding number and press Enter.

## 4. Student Record Fields

| Field | Description |
| --- | --- |
| ID | Automatically generated database identifier |
| Student Number | Unique student identifier |
| First Name | Student's first name |
| Last Name | Student's surname |
| Email | Unique email address |
| Department | Academic department |
| Enrollment Year | Integer between 1950 and 2100 |
| GPA | Numeric value between 0.00 and 4.00 |

## 5. Add a Student

Select option 1.

Example input:

    Student Number: 2026001
    First Name: Ali
    Last Name: Yilmaz
    Email: ali.yilmaz@example.com
    Department: Computer Engineering
    Enrollment Year: 2026
    GPA: 3.50

The application validates the information before inserting
the record into PostgreSQL.

A successful operation displays a confirmation message
containing the generated ID and student number.

Duplicate student numbers and email addresses are rejected.

## 6. List All Students

Select option 2.

The application displays student records in a formatted table
containing their identifiers, names, email addresses,
departments, enrollment years and GPA values.

The total number of displayed records is also shown.

If no records exist, the application displays:

    No student records found.

## 7. Search Students

Select option 3.

Enter a search term, for example:

    Ali

Matching student records are displayed in a table.

## 8. Update a Student

Select option 4.

Enter the student number:

    2026001

The application displays the current values.

Press Enter to keep an existing value unchanged.

For example, to update only the GPA:

- Keep the first name unchanged.
- Keep the last name unchanged.
- Keep the email unchanged.
- Keep the department unchanged.
- Keep the enrollment year unchanged.
- Enter 3.75 as the new GPA.

The updated record is validated before saving.

If the student number does not exist, an appropriate
message is displayed.

## 9. Delete a Student

Select option 5.

Enter the student number:

    2026001

The matching record is deleted from the database.

WARNING: Deletion is permanent. Verify the student number
before submitting it.

If no matching student exists, the application displays
an appropriate message.

## 10. Input Validation

The application validates student information before
performing database modifications.

Examples of invalid input include:

- Missing required student information
- Invalid email format
- Enrollment year outside the allowed range
- GPA below 0.00 or above 4.00
- Incorrect numeric input
- Duplicate student numbers or email addresses

Invalid input produces an error message rather than
silently saving an invalid record.

## 11. Transaction Management

Database modifications use transactions.

Successful operations are committed to PostgreSQL.

Failed operations can be rolled back to protect database
consistency and prevent incomplete modifications.

Parameterized SQL queries are used for database operations.

## 12. Error Handling and Logging

The application reports validation errors and database
operation failures through terminal messages.

The logging component provides timestamped messages
for application operations and errors.

Database connection failures are reported during startup.

## 13. Exit the Application

Select option 0.

The application displays:

    Goodbye.

The application container exits, but PostgreSQL remains
available until the system is stopped.

## 14. Check System Status

    ./scripts/status.sh

The status script displays:

- Docker network status
- Persistent volume status
- Application image availability
- Database container status
- Application container status
- PostgreSQL readiness

For a non-interactive connectivity check:

    ./scripts/start.sh --check

## 15. Stop the System

    ./scripts/stop.sh

This removes containers and the project network without
deleting the persistent database volume.

Student records remain available after restarting.

## 16. Reset the System

    ./scripts/reset.sh

Type RESET to confirm.

WARNING: This operation permanently removes the database
volume and all stored student records.

Use stop.sh instead of reset.sh for normal shutdown.

## 17. Example CRUD Demonstration

1. Start the application.
2. Select option 1 and add a sample student.
3. Select option 2 and verify the student exists.
4. Select option 3 and search for the student.
5. Select option 4 and update the GPA.
6. Select option 2 and verify the updated GPA.
7. Select option 5 and delete the student.
8. Select option 2 and verify the record is absent.
9. Select option 0 to exit.
10. Run ./scripts/stop.sh.

## 18. Additional Documentation

See INSTALL.md for installation, configuration, automated
testing and troubleshooting instructions.

See README.md for project architecture, development
information and Docker Hub details.
