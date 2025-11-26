/**
 * EECS 348: Software Engineering I, Fall 2025
 *
 * Lab 13: Debugging and Testing
 *
 * This program contains both the original, buggy implementation of
 * `fail_lecture` and a corrected version.  The assignment asks us to
 * identify a fault, describe how it manifests as an error state and
 * eventually a failure, and to construct test cases illustrating
 * different situations.  The explanations below answer all five
 * questions posed in the lab hand‑out.
 *
 * 1. Is there a fault in the program?  If so, locate it and explain.
 *
 *    Yes.  In the original algorithm the loop index is initialized to
 *    `i = 1` instead of `i = 0` when summing the number of absences:
 *
 *      for (int i = 1; i < attendance_records.size(); ++i) {
 *          absent_count += attendance_records[i] == 0;
 *      }
 *
 *    Because C++ arrays and vectors are 0‑indexed, the first element
 *    in `attendance_records` is at index 0.  Starting the loop at 1
 *    skips this element, so any absence recorded for the first lecture
 *    is ignored.  This mistake in the code is the *fault*.
 *
 * 2. Define a test case that does not execute the fault.
 *
 *    The faulty statement lies inside the loop body.  To avoid
 *    executing it, the loop must not run at all.  The loop executes
 *    while `i < attendance_records.size()`.  Therefore, only when
 *    `attendance_records.size()` is less than or equal to 1 will the
 *    condition `1 < size` be false and the loop be skipped.  The
 *    assignment, however, specifies that there are ten lectures, so
 *    there will always be ten values and the loop will always run.
 *    It is impossible to provide a realistic test case of length 10
 *    that bypasses the faulty code.  For illustration, we include an
 *    artificial test case with a single element (e.g. `{1}`) in the
 *    code below.  In that case the loop body is not executed and both
 *    the correct and buggy functions return `false` (the student does
 *    not fail).
 *
 * 3. Define a test case that executes the fault but does not result
 *    in an error state.
 *
 *    An error state occurs when the program’s internal state is
 *    incorrect.  In this problem the internal state of interest is
 *    `absent_count`.  If the first lecture is recorded as present
 *    (`1`), then skipping that element does not change the number of
 *    absences.  For example, `attendance_records = {1, 0, 0, 1, 1, 1,
 *    1, 1, 1, 1}` contains two absences at positions 1 and 2.  The
 *    buggy loop begins at index 1, so it counts both absences and
 *    computes `absent_count = 2`.  The corrected version also yields
 *    `2`.  Although the fault is executed (the loop starts at 1),
 *    there is no error state because the internal absent count is
 *    identical to the correct implementation.  The student does not
 *    fail (expected and actual outputs are both `false`).
 *
 * 4. Define a test case that results in an error state but not a
 *    failure.
 *
 *    If the student is absent only on the first lecture and present on
 *    all others, e.g. `{0, 1, 1, 1, 1, 1, 1, 1, 1, 1}`, the correct
 *    number of absences is 1.  Because the buggy loop starts at index 1,
 *    it never counts the absence at index 0, producing an internal
 *    `absent_count = 0`.  This mismatch constitutes an *error state*.
 *    However, the threshold for failing is three or more absences,
 *    so both the correct and buggy implementations will return
 *    `false` (the student does not fail).  Thus there is an error
 *    state but no observable failure.
 *
 * 5. Define a test case that results in failure.
 *
 *    A failure occurs when the program’s external behaviour deviates
 *    from the specification.  Consider the attendance record
 *    `{0, 0, 0, 1, 1, 1, 1, 1, 1, 1}`.  There are exactly three
 *    absences (indices 0–2).  The correct implementation counts all
 *    three and returns `true` because three or more absences cause the
 *    student to fail.  The buggy loop ignores the first element and
 *    counts only two absences, so it returns `false`.  The program
 *    therefore fails: it reports that the student does not fail the
 *    course even though the specification says they should.
 *
 * The main function below exercises the erroneous and corrected
 * functions on a variety of test cases, including the ones described
 * above.  It prints each attendance record along with the expected
 * outcome (using the corrected function) and the actual outcome
 * (using the buggy function).  You can compile the program using the
 * provided Makefile.
 */

#include <iostream>
#include <vector>
#include <string>

/**
 * Buggy implementation of fail_lecture.
 * Counts the number of absences (0) in the attendance record but
 * erroneously starts the loop at index 1, skipping the first lecture.
 * Returns true if the student should fail (3 or more absences).
 */
bool fail_lecture_buggy(const std::vector<int>& attendance_records) {
    int absent_count = 0;
    // Fault: starts at i = 1 instead of i = 0
    for (size_t i = 1; i < attendance_records.size(); ++i) {
        absent_count += (attendance_records[i] == 0);
    }
    return absent_count >= 3;
}

/**
 * Correct implementation of fail_lecture.
 * Counts all absences (0) in the attendance record.
 * Returns true if the student fails the course (3 or more absences).
 */
bool fail_lecture_correct(const std::vector<int>& attendance_records) {
    int absent_count = 0;
    for (size_t i = 0; i < attendance_records.size(); ++i) {
        absent_count += (attendance_records[i] == 0);
    }
    return absent_count >= 3;
}

// Helper function to print a single attendance record as a string
std::string record_to_string(const std::vector<int>& record) {
    std::string s = "{";
    for (size_t i = 0; i < record.size(); ++i) {
        s += (record[i] ? '1' : '0');
        if (i + 1 < record.size()) s += ", ";
    }
    s += "}";
    return s;
}

int main() {
    // Define several attendance records for testing
    std::vector<std::vector<int>> test_cases = {
        // Test case 1: artificial case with size 1 to avoid executing the fault
        {1},
        // Test case 2: executes fault but no error state (first lecture present)
        {1, 0, 0, 1, 1, 1, 1, 1, 1, 1},
        // Test case 3: error state but no failure (absent only on first lecture)
        {0, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        // Test case 4: failure (exactly three absences including the first)
        {0, 0, 0, 1, 1, 1, 1, 1, 1, 1},
        // Additional realistic example: many absences where bug still fails
        {1, 0, 0, 0, 0, 1, 1, 1, 1, 1},
    };

    std::cout << "Attendance Record      Expected(fail)  Actual(fail)\n";
    std::cout << "-----------------------------------------------------\n";
    for (const auto& record : test_cases) {
        bool expected = fail_lecture_correct(record);
        bool actual = fail_lecture_buggy(record);
        std::cout << record_to_string(record);
        // pad to width 25 for alignment
        if (record.size() < 10) {
            // adjust spacing for very short records
            std::cout << std::string(25 - record_to_string(record).length(), ' ');
        } else {
            std::cout << std::string(25 - record_to_string(record).length(), ' ');
        }
        std::cout << (expected ? "true " : "false") << "            "
                  << (actual ? "true" : "false") << "\n";
    }
    return 0;
}