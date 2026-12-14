import java.sql.Connection;
import java.sql.PreparedStatement;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.Scanner;

/** A simple terminal application for the college database. */
public class RegistrarApp {

    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        Connection conn = null;

        try {
            conn = DatabaseConnection.openConnection();
            System.out.println("\nWelcome to <❘> Academy.");
            System.out.println("The registrar is connected to the academy database.");
            String choice = "";

            // Keep showing the menu until the user types Quit (any capitalization).
            while (!choice.equalsIgnoreCase("Quit")) {
                printMenu();
                choice = input.nextLine().trim();
                System.out.println("----------------------------------------");

                try {
                    // Each choice calls the method for that operation.
                    switch (choice) {
                        case "1": addStudent(conn, input); break;
                        case "2": listSections(conn, input); break;
                        case "3": listEnrolledStudents(conn, input); break;
                        case "4": listWaitlistedStudents(conn, input); break;
                        case "5": enrollStudent(conn, input); break;
                        case "6": removeStudentFromSection(conn, input); break;
                        case "7": updateGrade(conn, input); break;
                        case "8": listGrades(conn, input); break;
                        case "9": listInstructorCourses(conn, input); break;
                        default:
                            if (!choice.equalsIgnoreCase("Quit")) {
                                System.out.println("Please enter 1 through 9, or Quit.");
                            }
                    }
                // Report a problem and return to the menu instead of ending the app.
                } catch (SQLException ex) {
                    System.out.println("SQL Error: " + ex.getMessage());
                } catch (NumberFormatException ex) {
                    System.out.println("Please enter a whole number within the database's integer range.");
                }
            }
            System.out.println("The registrar is now closed. Until next time.");
        } catch (Exception ex) {
            System.out.println("Could not start the app: " + ex.getMessage());
        } finally {
            if (conn != null) {
                try {
                    conn.close();
                } catch (SQLException ex) {
                    System.out.println("Could not close the connection: " + ex.getMessage());
                }
            }
            input.close();
        }
    }

    /** Displays the available registrar operations and the input prompt. */
    private static void printMenu() {
        System.out.println("\n----------------------------------------");
        System.out.println("<❘> Academy | Registrar");
        System.out.println("----------------------------------------");
        System.out.println("1. Add a student");
        System.out.println("2. List sections in a quarter and year");
        System.out.println("3. List students enrolled in a section");
        System.out.println("4. List students waiting for a section");
        System.out.println("5. Enroll a student (or join the waitlist if full)");
        System.out.println("6. Remove a student from a section");
        System.out.println("7. Update a grade");
        System.out.println("8. List a student's grades");
        System.out.println("9. List courses taught by an instructor");
        System.out.println("----------------------------------------");
        System.out.print("Choose a record to work with (1-9), or type Quit: ");
    }

    /**
     * Asks for student details and inserts a row into STUDENT.
     * @param conn open database connection
     * @param input scanner used to read from the terminal
     * @throws SQLException if the student cannot be added
     */
    private static void addStudent(Connection conn, Scanner input) throws SQLException {
        System.out.print("First name: ");
        String first = input.nextLine().trim();
        if (first.isEmpty() || first.codePointCount(0, first.length()) > 20) {
            System.out.println("First name must contain 1 to 20 characters.");
            return;
        }
        System.out.print("Last name: ");
        String last = input.nextLine().trim();
        if (last.isEmpty() || last.codePointCount(0, last.length()) > 20) {
            System.out.println("Last name must contain 1 to 20 characters.");
            return;
        }
        System.out.print("Email: ");
        String email = input.nextLine().trim();
        if (email.isEmpty() || email.codePointCount(0, email.length()) > 50) {
            System.out.println("Email must contain 1 to 50 characters.");
            return;
        }
        String checkEmail = "SELECT StudentID FROM STUDENT WHERE Email = ?";
        try (PreparedStatement stmt = conn.prepareStatement(checkEmail)) {
            stmt.setString(1, email);
            try (ResultSet rs = stmt.executeQuery()) {
                if (rs.next()) {
                    System.out.println("That email is already used by a student.");
                    return;
                }
            }
        }
     
        String findHighestId = "SELECT MAX(StudentID) AS HighestID FROM STUDENT";
        int id = 1;
        try (PreparedStatement stmt = conn.prepareStatement(findHighestId);
             ResultSet rs = stmt.executeQuery()) {
            if (rs.next()) {
                long highestId = rs.getLong("HighestID");
                if (!rs.wasNull()) {
                    if (highestId >= Integer.MAX_VALUE) {
                        throw new SQLException("No more student IDs are available.");
                    }
                    id = (int) highestId + 1;
                }
            }
        }

        String sql = "INSERT INTO STUDENT (StudentID, Fname, Lname, Email) VALUES (?, ?, ?, ?)";
        try (PreparedStatement stmt = conn.prepareStatement(sql)) {
            stmt.setInt(1, id);
            stmt.setString(2, first);
            stmt.setString(3, last);
            stmt.setString(4, email);
            stmt.executeUpdate();
            System.out.println("The student has joined the academy records.");
            System.out.println("Student ID: " + id);
        }
    }

    // JOINT SECTION to COURSE to display the course number and title.
    /**
     * Lists sections for a quarter and year entered by the user.
     * @param conn open database connection
     * @param input scanner used to read from the terminal
     * @throws SQLException if the query fails
     */
    private static void listSections(Connection conn, Scanner input) throws SQLException {
        System.out.print("Quarter (WIN, SPR, SUM, FAL): ");
        String quarter = input.nextLine().trim().toUpperCase();
        if (!quarter.equals("WIN") && !quarter.equals("SPR") &&
            !quarter.equals("SUM") && !quarter.equals("FAL")) {
            System.out.println("Quarter must be WIN, SPR, SUM, or FAL.");
            return;
        }
        System.out.print("Year: ");
        String year = input.nextLine().trim();
        if (year.length() != 4) {
            System.out.println("Please enter the year using four digits.");
            return;
        }
        for (int i = 0; i < year.length(); i++) {
            if (year.charAt(i) < '0' || year.charAt(i) > '9') {
                System.out.println("Please enter the year using four digits.");
                return;
            }
        }
        String sql = "SELECT s.SectionNumber, c.CourseNumber, c.Title, s.SectionQuarter, s.SectionYear " +
                     "FROM SECTION s INNER JOIN COURSE c ON s.CourseID = c.CourseID " +
                     "WHERE s.SectionQuarter = ? AND s.SectionYear = ? ORDER BY s.SectionNumber";
        try (PreparedStatement stmt = conn.prepareStatement(sql)) {
            stmt.setString(1, quarter);
            stmt.setString(2, year);
            // executeQuery returns rows. rs.next() moves to the next row.
            try (ResultSet rs = stmt.executeQuery()) {
                boolean found = false;
                while (rs.next()) {
                    found = true;
                    System.out.println(rs.getInt("SectionNumber") + "  " + rs.getString("CourseNumber") +
                            "  " + rs.getString("Title") + "  " + rs.getString("SectionQuarter") +
                            " " + rs.getString("SectionYear"));
                }
                if (!found) {
                    System.out.println("No sections found.");
                }
            }
        }
    }

    /**
     * Checks whether a student ID exists in the database.
     * @param conn open database connection
     * @param student student ID to find
     * @return true if the student exists
     * @throws SQLException if the query fails
     */
    private static boolean studentExists(Connection conn, int student) throws SQLException {
        String sql = "SELECT StudentID FROM STUDENT WHERE StudentID = ?";
        try (PreparedStatement stmt = conn.prepareStatement(sql)) {
            stmt.setInt(1, student);
            try (ResultSet rs = stmt.executeQuery()) {
                return rs.next();
            }
        }
    }

    /**
     * Checks whether a section number exists in the database.
     * @param conn open database connection
     * @param section section number to find
     * @return true if the section exists
     * @throws SQLException if the query fails
     */
    private static boolean sectionExists(Connection conn, int section) throws SQLException {
        String sql = "SELECT SectionNumber FROM SECTION WHERE SectionNumber = ?";
        try (PreparedStatement stmt = conn.prepareStatement(sql)) {
            stmt.setInt(1, section);
            try (ResultSet rs = stmt.executeQuery()) {
                return rs.next();
            }
        }
    }

    /**
     * Checks whether a student is enrolled in a section.
     * @param conn open database connection
     * @param student student ID to find
     * @param section section number to find
     * @return true if the enrollment exists
     * @throws SQLException if the query fails
     */
    private static boolean enrollmentExists(Connection conn, int student, int section) throws SQLException {
        String sql = "SELECT StudentID FROM ENROLLMENT WHERE StudentID = ? AND SectionNumber = ?";
        try (PreparedStatement stmt = conn.prepareStatement(sql)) {
            stmt.setInt(1, student);
            stmt.setInt(2, section);
            try (ResultSet rs = stmt.executeQuery()) {
                return rs.next();
            }
        }
    }

    /**
     * Lists students enrolled in a section.
     * @param conn open database connection
     * @param input scanner used to read from the terminal
     * @throws SQLException if the query fails
     */
    private static void listEnrolledStudents(Connection conn, Scanner input) throws SQLException {
        System.out.print("Section number: ");
        int section = Integer.parseInt(input.nextLine().trim());
        if (!sectionExists(conn, section)) {
            System.out.println("Section number not found.");
            return;
        }
        String sql = "SELECT s.StudentID, s.Fname, s.Lname FROM STUDENT s INNER JOIN ENROLLMENT" +
                     " e ON s.StudentID = e.StudentID WHERE e.SectionNumber = ? ORDER BY s.Lname, s.Fname";
        try (PreparedStatement stmt = conn.prepareStatement(sql)) {
            stmt.setInt(1, section);
            try (ResultSet rs = stmt.executeQuery()) {
                boolean found = false;
                while (rs.next()) {
                    found = true;
                    System.out.println(rs.getInt("StudentID") + "  " + rs.getString("Fname") + " " + rs.getString("Lname"));
                }
                if (!found) {
                    System.out.println("No students found.");
                }
            }
        }
    }

    /**
     * Lists students on a section's waitlist, ordered by name.
     * @param conn open database connection
     * @param input scanner used to read from the terminal
     * @throws SQLException if the query fails
     */
    private static void listWaitlistedStudents(Connection conn, Scanner input) throws SQLException {
        System.out.print("Section number: ");
        int section = Integer.parseInt(input.nextLine().trim());
        if (!sectionExists(conn, section)) {
            System.out.println("Section number not found.");
            return;
        }
        String sql = "SELECT s.StudentID, s.Fname, s.Lname FROM STUDENT s INNER JOIN WAITLIST " +
                     "e ON s.StudentID = e.StudentID WHERE e.SectionNumber = ? ORDER BY s.Lname, s.Fname";
        try (PreparedStatement stmt = conn.prepareStatement(sql)) {
            stmt.setInt(1, section);
            try (ResultSet rs = stmt.executeQuery()) {
                boolean found = false;
                while (rs.next()) {
                    found = true;
                    System.out.println(rs.getInt("StudentID") + "  " + rs.getString("Fname") + " " + rs.getString("Lname"));
                }
                if (!found) {
                    System.out.println("No students found.");
                }
            }
        }
    }

    // Check the section size before deciding where to insert.
    /**
     * Enrolls a student when space is available, or adds them to the waitlist.
     * The checks and insertion are performed in one transaction.
     * @param conn open database connection
     * @param input scanner used to read from the terminal
     * @throws SQLException if the section, checks, or insertion fail
     */
    private static void enrollStudent(Connection conn, Scanner input) throws SQLException {
        System.out.print("Student ID: ");
        int student = Integer.parseInt(input.nextLine().trim());
        if (!studentExists(conn, student)) {
            System.out.println("Student ID not found.");
            return;
        }
        System.out.print("Section number: ");
        int section = Integer.parseInt(input.nextLine().trim());
        if (!sectionExists(conn, section)) {
            System.out.println("Section number not found.");
            return;
        }
        // Group the check, count, and insertion in a single transaction.
        conn.setAutoCommit(false);
        try {
            // Lock the section so two registrations cannot take the last seat at once.
            try (PreparedStatement lock = conn.prepareStatement("SELECT SectionNumber FROM SECTION WHERE SectionNumber = ? FOR UPDATE")) {
                lock.setInt(1, section);
                try (ResultSet rs = lock.executeQuery()) {
                    if (!rs.next()) {
                        throw new SQLException("Section not found.");
                    }
                }
            }
            if (enrollmentExists(conn, student, section)) {
                conn.rollback();
                System.out.println("Student is already enrolled in this section.");
                return;
            }

            boolean onWaitlist = false;
            String checkWaitlist = "SELECT StudentID FROM WAITLIST WHERE StudentID = ? AND SectionNumber = ?";
            try (PreparedStatement stmt = conn.prepareStatement(checkWaitlist)) {
                stmt.setInt(1, student);
                stmt.setInt(2, section);
                try (ResultSet rs = stmt.executeQuery()) {
                    if (rs.next()) {
                        onWaitlist = true;
                    }
                }
            }
            // Count enrolled students, then choose the table based on the limit of 8.
            int count;
            try (PreparedStatement stmt = conn.prepareStatement("SELECT COUNT(*) FROM ENROLLMENT WHERE SectionNumber = ?")) {
                stmt.setInt(1, section);
                try (ResultSet rs = stmt.executeQuery()) {
                    rs.next();
                    count = rs.getInt(1);
                }
            }
            if (count >= 8 && onWaitlist) {
                conn.rollback();
                System.out.println("The section is still full. The student remains on the waitlist.");
                return;
            }
            String sql;
            if (count < 8) {
                sql = "INSERT INTO ENROLLMENT (StudentID, SectionNumber) VALUES (?, ?)";
            } else {
                sql = "INSERT INTO WAITLIST (StudentID, SectionNumber) VALUES (?, ?)";
            }
            try (PreparedStatement stmt = conn.prepareStatement(sql)) {
                stmt.setInt(1, student);
                stmt.setInt(2, section);
                stmt.executeUpdate();
            }
            if (count < 8 && onWaitlist) {
                String removeFromWaitlist = "DELETE FROM WAITLIST WHERE StudentID = ? AND SectionNumber = ?";
                try (PreparedStatement stmt = conn.prepareStatement(removeFromWaitlist)) {
                    stmt.setInt(1, student);
                    stmt.setInt(2, section);
                    stmt.executeUpdate();
                }
            }
            // Commit makes the successful transaction permanent.
            conn.commit();
            if (count < 8) {
                if (onWaitlist) {
                    System.out.println("Student moved from the waitlist to the section.");
                } else {
                    System.out.println("Successfully added to the section.");
                }
            } else {
                System.out.println("The section is full. The student is put on the waitlist.");
            }
        } catch (SQLException ex) {
            // If a SQL operation failed, undo this transaction before reporting it.
            conn.rollback();
            throw ex;
        } finally {
            conn.setAutoCommit(true);
        }
    }

    /**
     * Removes a student's enrollment from one section.
     *
     * @param conn open database connection
     * @param input scanner used to read from the terminal
     * @throws SQLException if the enrollment cannot be removed
     */
    private static void removeStudentFromSection(Connection conn, Scanner input) throws SQLException {
        System.out.print("Student ID: ");
        int student = Integer.parseInt(input.nextLine().trim());
        if (!studentExists(conn, student)) {
            System.out.println("Student ID not found.");
            return;
        }
        System.out.print("Section number: ");
        int section = Integer.parseInt(input.nextLine().trim());
        if (!sectionExists(conn, section)) {
            System.out.println("Section number not found.");
            return;
        }
        if (!enrollmentExists(conn, student, section)) {
            System.out.println("The student is not enrolled in that section.");
            return;
        }
        String checkSupport = "SELECT StudentID FROM STUDENT_SUPPORT WHERE StudentID = ? AND SectionNumber = ?";
        try (PreparedStatement stmt = conn.prepareStatement(checkSupport)) {
            stmt.setInt(1, student);
            stmt.setInt(2, section);
            try (ResultSet rs = stmt.executeQuery()) {
                if (rs.next()) {
                    System.out.println("Cannot remove this enrollment because it has a student support record.");
                    return;
                }
            }
        }

        String sql = "DELETE FROM ENROLLMENT WHERE StudentID = ? AND SectionNumber = ?";
        try (PreparedStatement stmt = conn.prepareStatement(sql)) {
            stmt.setInt(1, student);
            stmt.setInt(2, section);
            int rowsRemoved = stmt.executeUpdate();

            if (rowsRemoved > 0) {
                System.out.println("The student has been removed from the section.");
            } else {
                System.out.println("No enrollment found for that student and section.");
            }
        }
    }

    //  Trigger when grade is F.
    /**
     * Updates the grade for a student in a specific section.
     *
     * @param conn open database connection
     * @param input scanner used to read from the terminal
     * @throws SQLException if the update fails
     */
    private static void updateGrade(Connection conn, Scanner input) throws SQLException {
        System.out.print("Student ID: ");
        int student = Integer.parseInt(input.nextLine().trim());
        if (!studentExists(conn, student)) {
            System.out.println("Student ID not found.");
            return;
        }
        System.out.print("Section number: ");
        int section = Integer.parseInt(input.nextLine().trim());
        if (!sectionExists(conn, section)) {
            System.out.println("Section number not found.");
            return;
        }
        if (!enrollmentExists(conn, student, section)) {
            System.out.println("The student is not enrolled in that section.");
            return;
        }
        System.out.print("New grade: ");
        String grade = input.nextLine().trim().toUpperCase();
        if (grade.isEmpty() || grade.codePointCount(0, grade.length()) > 2) {
            System.out.println("Grade must contain 1 or 2 characters.");
            return;
        }
        String sql = "UPDATE ENROLLMENT SET Grade = ? WHERE StudentID = ? AND SectionNumber = ?";
        try (PreparedStatement stmt = conn.prepareStatement(sql)) {
            stmt.setString(1, grade);
            stmt.setInt(2, student);
            stmt.setInt(3, section);
            int rowsUpdated = stmt.executeUpdate();
            if (rowsUpdated > 0) {
                System.out.println("The student's grade has been updated.");
            } else {
                System.out.println("No enrollment found, or the grade was already the same.");
            }
        }
    }

    // JOINT the four tables needed for the student's name, course, quarter, and grade.
    /**
     * Displays a student's course enrollments and grades.
     * @param conn open database connection
     * @param input scanner used to read from the terminal
     * @throws SQLException if the query fails
     */
    private static void listGrades(Connection conn, Scanner input) throws SQLException {
        System.out.print("Student ID: ");
        int student = Integer.parseInt(input.nextLine().trim());
        if (!studentExists(conn, student)) {
            System.out.println("Student ID not found.");
            return;
        }
        String sql = "SELECT st.Fname, st.Lname, c.CourseNumber, se.SectionQuarter, se.SectionYear, e.Grade " +
                     "FROM STUDENT st INNER JOIN ENROLLMENT e ON st.StudentID = e.StudentID " +
                     "INNER JOIN SECTION se ON e.SectionNumber = se.SectionNumber " +
                     "INNER JOIN COURSE c ON se.CourseID = c.CourseID WHERE st.StudentID = ? " +
                     "ORDER BY se.SectionYear, FIELD(se.SectionQuarter, 'WIN', 'SPR', 'SUM', 'FAL')";
        try (PreparedStatement stmt = conn.prepareStatement(sql)) {
            stmt.setInt(1, student);
            try (ResultSet rs = stmt.executeQuery()) {
                boolean found = false;
                System.out.println("First  Last  Course  Quarter  Year  Grade");
                while (rs.next()) {
                    found = true;
                    String grade = rs.getString("Grade");
                    if (grade == null) {
                        grade = "Not graded";
                    }
                    System.out.println(rs.getString("Fname") + "  " + rs.getString("Lname") + "  " +
                            rs.getString("CourseNumber") + "  " + rs.getString("SectionQuarter") + "  " +
                            rs.getString("SectionYear") + "  " + grade);
                }
                if (!found) {
                    System.out.println("No enrollments found.");
                }
            }
        }
    }

    /**
     * Lists distinct past courses taught by the named instructor.
     * The current calendar quarter is not considered past.
     * @param conn open database connection
     * @param input scanner used to read from the terminal
     * @throws SQLException if the query fails
     */
    private static void listInstructorCourses(Connection conn, Scanner input) throws SQLException {
        String listInstructors = "SELECT Fname, Lname FROM INSTRUCTOR ORDER BY Lname, Fname";
        System.out.println("Instructors:");
        try (PreparedStatement stmt = conn.prepareStatement(listInstructors);
             ResultSet rs = stmt.executeQuery()) {
            boolean found = false;
            while (rs.next()) {
                found = true;
                System.out.println(rs.getString("Fname") + " " + rs.getString("Lname"));
            }
            if (!found) {
                System.out.println("No instructors found.");
                return;
            }
        }

        System.out.print("Instructor First Name: ");
        String first = input.nextLine().trim();
        if (first.isEmpty() || first.codePointCount(0, first.length()) > 20) {
            System.out.println("First name must contain 1 to 20 characters.");
            return;
        }
        System.out.print("Instructor Last Name: ");
        String last = input.nextLine().trim();
        if (last.isEmpty() || last.codePointCount(0, last.length()) > 20) {
            System.out.println("Last name must contain 1 to 20 characters.");
            return;
        }
        String checkInstructor = "SELECT InstructorID FROM INSTRUCTOR WHERE Fname = ? AND Lname = ?";
        try (PreparedStatement stmt = conn.prepareStatement(checkInstructor)) {
            stmt.setString(1, first);
            stmt.setString(2, last);
            try (ResultSet rs = stmt.executeQuery()) {
                if (!rs.next()) {
                    System.out.println("Instructor not found.");
                    return;
                }
            }
        }
        // A section in the current quarter is not yet considered a past course.
        String sql = "SELECT DISTINCT c.CourseNumber, c.Title FROM INSTRUCTOR i " +
                     "INNER JOIN SECTION s ON i.InstructorID = s.InstructorID " +
                     "INNER JOIN COURSE c ON s.CourseID = c.CourseID " +
                     "WHERE i.Fname = ? AND i.Lname = ? AND (CAST(s.SectionYear AS UNSIGNED) < YEAR(CURDATE()) " +
                     "OR (CAST(s.SectionYear AS UNSIGNED) = YEAR(CURDATE()) " +
                     "AND FIELD(s.SectionQuarter, 'WIN', 'SPR', 'SUM', 'FAL') < QUARTER(CURDATE()))) " +
                     "ORDER BY c.CourseNumber";
        try (PreparedStatement stmt = conn.prepareStatement(sql)) {
            stmt.setString(1, first);
            stmt.setString(2, last);
            try (ResultSet rs = stmt.executeQuery()) {
                boolean found = false;
                while (rs.next()) {
                    found = true;
                    System.out.println(rs.getString("CourseNumber") + "  " + rs.getString("Title"));
                }
                if (!found) {
                    System.out.println("No past courses found.");
                }
            }
        }
    }
}
