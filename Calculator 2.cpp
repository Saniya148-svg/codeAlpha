#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>

using namespace std;

double get_grade_value(const string& grade) {
    
    static const map<string, double> grade_map = {
        {"A+", 4.0}, {"A", 4.0}, {"A-", 3.7},
        {"B+", 3.3}, {"B", 3.0}, {"B-", 2.7},
        {"C+", 2.3}, {"C", 2.0}, {"C-", 1.7},
        {"D+", 1.3}, {"D", 1.0},
        {"F", 0.0}
    };

    auto it = grade_map.find(grade);
    if (it != grade_map.end()) {
        return it->second;
    }
    
    cout << "?? Warning: Invalid grade entered ('" << grade << "'). Using 0.0." << endl;
    return 0.0;
}

void calculate_semester_gpa(double& total_credits, double& total_grade_points,
                            vector<pair<string, double>>& course_grades) {
    
    int num_courses;
    cout << "\n----------------------------------------" << endl;
    cout << "Enter the number of courses taken this semester: ";
    cin >> num_courses;

    total_credits = 0.0;
    total_grade_points = 0.0;

    for (int i = 1; i <= num_courses; ++i) {
        string grade;
        double credit_hours;

        cout << "\n--- Course " << i << " ---" << endl;
        
        cout << "Enter grade (e.g., A, A-, B+): ";
        cin >> grade;
        for (char &c : grade) c = toupper(c);

        cout << "Enter credit hours (e.g., 3.0, 4.0): ";
        cin >> credit_hours;

        double grade_value = get_grade_value(grade);
        double course_grade_points = grade_value * credit_hours;

        total_credits += credit_hours;
        total_grade_points += course_grade_points;
        
        course_grades.push_back({grade, credit_hours});
    }
}

int main() {
    
    cout << fixed << setprecision(3);
    cout << "--- CGPA Calculator ---" << endl;
    
    double prev_total_credits;
    double prev_total_grade_points;
    char has_prev_data;
    
    cout << "Do you have previous academic data (Y/N)? ";
    cin >> has_prev_data;
    
    if (toupper(has_prev_data) == 'Y') {
        cout << "Enter previous total credit hours: ";
        cin >> prev_total_credits;
        cout << "Enter previous total grade points: ";
        cin >> prev_total_grade_points;
    } 
	else {
        prev_total_credits = 0.0;
        prev_total_grade_points = 0.0;
    }
    
    double current_semester_credits;
    double current_semester_grade_points;
    vector<pair<string, double>> course_grades;
    
    calculate_semester_gpa(current_semester_credits, 
                           current_semester_grade_points, 
                           course_grades);
    
    double semester_gpa = 0.0;
    if (current_semester_credits > 0) {
        semester_gpa = current_semester_grade_points / current_semester_credits;
    }

    double overall_total_credits = prev_total_credits + current_semester_credits;
    double overall_total_grade_points = prev_total_grade_points + current_semester_grade_points;
    
    double overall_cgpa = 0.0;
    if (overall_total_credits > 0) {
        overall_cgpa = overall_total_grade_points / overall_total_credits;
    }
    
    cout << "\n\n========================================" << endl;
    cout << "RESULTS SUMMARY" << endl;
    cout << "========================================" << endl;

    cout << "\n--- Individual Course Grades ---" << endl;
    for (size_t i = 0; i < course_grades.size(); ++i) {
        cout << "Course " << (i + 1) << ": Grade: " 
             << course_grades[i].first << " (" 
             << course_grades[i].second << " credits)" << endl;
    }
    
    cout << "\n--- Semester Performance ---" << endl;
    cout << "Total Credits This Semester: " << current_semester_credits << endl;
    cout << "Total Grade Points This Semester: " << current_semester_grade_points << endl;
    cout << "Semester GPA: " << semester_gpa << endl;

    cout << "\n--- Overall Cumulative Performance ---" << endl;
    cout << "Overall Total Credits: " << overall_total_credits << endl;
    cout << "Overall Total Grade Points: " << overall_total_grade_points << endl;
    cout << "Final CGPA: " << overall_cgpa << " ?" << endl;
    cout << "========================================" << endl;
    
    return 0;
}