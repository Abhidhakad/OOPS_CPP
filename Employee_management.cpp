#include <iostream>
#include <vector>
#include <optional>

using namespace std;

class Employee {
public:
    int employee_id;
    string name;
    string position;
    double salary;
    double performance_rating;

    Employee(int employee_id, string name, string position, double salary, double performance_rating) {
        this->employee_id = employee_id;
        this->name = name;
        this->position = position;
        this->salary = salary;
        this->performance_rating = performance_rating;
    }

    void update_detail(optional<string> newName = {},
                       optional<string> newPosition = {},
                       optional<double> newSalary = {},
                       optional<double> newRating = {}) {
        if (newName) name = *newName;
        if (newPosition) position = *newPosition;
        if (newSalary) salary = *newSalary;
        if (newRating) performance_rating = *newRating;
    }

    void display_details() const {
        cout << "ID: " << employee_id
             << ", Name: " << name
             << ", Position: " << position
             << ", Salary: " << salary
             << ", Rating: " << performance_rating << endl;
    }
};

class PerformanceReview {
public:
    int employee_id;
    string review_date;
    double rating;
    string comments;

    PerformanceReview(int employee_id, string review_date, double rating, string comments) {
        this->employee_id = employee_id;
        this->review_date = review_date;
        this->rating = rating;
        this->comments = comments;
    }

    void update_review(optional<double> new_rating = {},
                       optional<string> new_comments = {}) {
        if (new_rating) rating = *new_rating;
        if (new_comments) comments = *new_comments;
    }

    void display_review() const {
        cout << "[Review] Employee ID: " << employee_id
             << ", Date: " << review_date
             << ", Rating: " << rating
             << ", Comments: " << comments << endl;
    }
};

class EmployeeManagementSystem {
private:
    vector<Employee> employees;
    vector<PerformanceReview> reviews;

    Employee* find_employee(int id) {
        for (auto &emp : employees) {
            if (emp.employee_id == id) return &emp;
        }
        return nullptr;
    }

public:
    void add_employee(int id, string name, string position, double salary, double rating) {
        if (find_employee(id)) {
            cout << "Error: Employee with ID " << id << " already exists." << endl;
            return;
        }
        employees.emplace_back(id, name, position, salary, rating);
        cout << "Employee added successfully." << endl;
    }

    void update_employee(int id, optional<string> newName = {},
                         optional<string> newPosition = {},
                         optional<double> newSalary = {},
                         optional<double> newRating = {}) {
        Employee* emp = find_employee(id);
        if (!emp) {
            cout << "Error: Employee not found." << endl;
            return;
        }
        emp->update_detail(newName, newPosition, newSalary, newRating);
        cout << "Employee updated successfully." << endl;
    }

    void display_all_employees() const {
        for (const auto &emp : employees) {
            emp.display_details();
        }
    }

    void add_performance_review(int id, string date, double rating, string comments) {
        if (!find_employee(id)) {
            cout << "Error: Cannot add review. Employee not found." << endl;
            return;
        }
        reviews.emplace_back(id, date, rating, comments);
        cout << "Performance review added successfully." << endl;
    }

    void update_performance_review(int id, string date,
                                   optional<double> newRating = {},
                                   optional<string> newComments = {}) {
        for (auto &review : reviews) {
            if (review.employee_id == id && review.review_date == date) {
                review.update_review(newRating, newComments);
                cout << "Performance review updated successfully." << endl;
                return;
            }
        }
        cout << "Error: Review not found." << endl;
    }

    void display_reviews_for_employee(int id) const {
        bool found = false;
        for (const auto &review : reviews) {
            if (review.employee_id == id) {
                review.display_review();
                found = true;
            }
        }
        if (!found) {
            cout << "No reviews found for employee ID: " << id << endl;
        }
    }
};

int main() {
    EmployeeManagementSystem ems;

    ems.add_employee(1, "Abhi", "Developer", 50000, 4.5);
    ems.add_employee(2, "John", "Designer", 45000, 4.0);

    ems.update_employee(1, {}, "Senior Developer", 60000);

    ems.add_performance_review(1, "2025-08-13", 4.8, "Excellent work");
    ems.display_reviews_for_employee(1);

    return 0;
}
