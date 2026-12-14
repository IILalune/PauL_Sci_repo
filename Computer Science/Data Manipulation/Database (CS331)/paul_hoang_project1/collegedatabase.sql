CREATE SCHEMA college;
USE college;

CREATE TABLE DEPARTMENT
( Dnumber		  int			NOT NULL,
  Dname           VARCHAR(30)   NOT NULL,
  PRIMARY KEY (Dnumber),
  UNIQUE      (Dname));
  
CREATE TABLE Course
( CourseID		  int			NOT NULL,
  CourseNumber	  varchar(8)	NOT NULL,
  Title			  varchar(30)	NOT NULL,
  credits		  int			NOT NULL,
  PRIMARY KEY (CourseID),
  UNIQUE(CourseNumber),
  CHECK (credits > 0 AND credits <= 5));
  
CREATE TABLE STUDENT
( StudentID		  int			NOT NULL,
  Fname           VARCHAR(20)   NOT NULL,
  Lname           VARCHAR(20)   NOT NULL,
  Email	          varchar(50)	NOT NULL,
  PRIMARY KEY (StudentID),
  UNIQUE(Email));

CREATE TABLE INSTRUCTOR
( InstructorID	  int			NOT NULL,
  Ssn			  varchar(9)	NOT NULL,
  Fname           VARCHAR(20)   NOT NULL,
  Lname           VARCHAR(20)   NOT NULL,
  Email	          varchar(50)	NOT NULL,
  Dnumber		  int           NOT NULL,
  PRIMARY KEY (InstructorID),
  UNIQUE(Ssn),
  UNIQUE(Email),
  FOREIGN KEY (Dnumber) REFERENCES DEPARTMENT(Dnumber));
  
CREATE TABLE SECTION
( SectionNumber		int			NOT NULL,
  SectionQuarter 	char(3)		NOT NULL,			-- Can be 'FAL', 'WIN', 'SPR', 'SUM'
  SectionYear		char(4)		NOT NULL,
  CourseID			int			NOT NULL,
  InstructorID		int			NOT NULL,
  PRIMARY KEY(SectionNumber),
  FOREIGN KEY (CourseID) REFERENCES COURSE(CourseID),
  FOREIGN KEY (InstructorID) REFERENCES INSTRUCTOR(InstructorID),
  CHECK(SectionQuarter = 'FAL' OR SectionQuarter = 'WIN' OR SectionQuarter = 'SPR' OR SectionQuarter = 'SUM'));
  
CREATE TABLE ENROLLMENT
( SectionNumber		int			NOT NULL,
  StudentID			int         NOT NULL,
  Grade				char(2),
  PRIMARY KEY(SectionNumber, StudentID),
  FOREIGN KEY (SectionNumber) REFERENCES SECTION(SectionNumber),
  FOREIGN KEY (StudentID) REFERENCES STUDENT(StudentID));


-- Project 1 

-- Relation WAITLIST concurrent with ENROLL
CREATE TABLE WAITLIST (
    StudentID     INT NOT NULL,
    SectionNumber INT NOT NULL,

    PRIMARY KEY (StudentID, SectionNumber),

    FOREIGN KEY (StudentID) REFERENCES STUDENT(StudentID),
    FOREIGN KEY (SectionNumber) REFERENCES SECTION(SectionNumber)
);

-- Relation STUDENT_SUPPORT 
CREATE TABLE STUDENT_SUPPORT (
    StudentID     INT NOT NULL,
    SectionNumber INT NOT NULL,

    PRIMARY KEY (StudentID, SectionNumber),

    FOREIGN KEY (SectionNumber, StudentID)
        REFERENCES ENROLLMENT(SectionNumber, StudentID)
);

-- Trigger for student that is F
DELIMITER //
CREATE TRIGGER add_student_support
AFTER UPDATE ON ENROLLMENT
FOR EACH ROW
BEGIN
    IF NEW.Grade = 'F' AND NOT (OLD.Grade <=> 'F') THEN
        IF NOT EXISTS (
            SELECT 1 FROM STUDENT_SUPPORT
            WHERE StudentID = NEW.StudentID
              AND SectionNumber = NEW.SectionNumber
        ) THEN
            INSERT INTO STUDENT_SUPPORT (StudentID, SectionNumber)
            VALUES (NEW.StudentID, NEW.SectionNumber);
        END IF;
    END IF;
END //
DELIMITER ;




INSERT INTO DEPARTMENT
VALUES(1, 'Computer Science'),
      (2, 'Math'),
      (3, 'Chemistry'),
      (4, 'Biology');

INSERT INTO COURSE
VALUES(1, 'CS401', 'Algorithms', 5),
      (2, 'CS331', 'Database Systems', 5),
      (3, 'CS460', 'Machine Learning', 5),
      (4, 'CS455', 'Cloud Computing', 5),
      (5, 'CS360', 'Operating Systems', 5),
      
      (6, 'MATH101', 'Algebra I', 5),
      (7, 'MATH102', 'Algebra II',  5),
      (8, 'MATH201', 'Calculus I',  5),
      (9, 'MATH202', 'Calculus II',  5),
      (10, 'MATH260', 'Linear Algebra', 5),
      
      (11, 'CHEM201', 'General Chemistry I', 5),
      (12, 'CHEM202', 'General Chemistry II', 5),
      (13, 'CHEM320', 'Analytical Chemistry', 5),
      
      (14, 'BIO201', 'General Biology I',  5),
      (15, 'BIO202', 'General Biology II',  5),
      (16, 'BIO320', 'Cellular Biology',  5),
      (17, 'BIO412', 'Microbiology',  5);

INSERT INTO STUDENT
VALUES      (1, 'John', 'Smith','john.smith@college.edu'),
            (2, 'Frank','Carpenter','frank.carpenter@college.edu'),
            (3, 'Dawn','Jones','dawn.jones@college.edu'),
            (4, 'Maria','Garcia','maria.garcia@college.edu'),
            (5, 'Miguel','Rodriguez','miguel.rodriguez@college.edu'),
            (6, 'James','Brown','james.brown@college.edu'),
            (7, 'Min','Lee','min.lee@college.edu'),
            (8, 'Jennifer','Davis', 'jennifer.davis@college.edu'),
            (9, 'Amanda','Nguyen', 'amanda.nguyen@college.edu'),
            (10, 'Patrick','Turner', 'patrick.turner@college.edu'),
            (11, 'Simon','Davis', 'simon.davis@college.edu'),
            (12, 'John','Smith', 'john.smith2@college.edu'),
            (13, 'Mei','Wang', 'mei.wang@college.edu'),
            (14, 'Jing','Chen', 'jing.chen@college.edu'),
            (15, 'Thomas','Williams', 'thomas.williams@college.edu');

INSERT INTO INSTRUCTOR
VALUES      (1, '111223333','Paul','Watson', 'paul.watson@college.edu', 1),
            (2, '444556666','Laura','King','laura.king@college.edu', 1),
            (3, '987665555','Yuki', 'Huyen','yuki.huyen@college.edu', 1),
            (4, '777889999','Sam', 'Johnson','sam.johnson@college.edu', 2),
            (5, '345662345','Nathan', 'Miller','nathan.miller@college.edu', 2),
            (6, '222668888','Ramesh', 'Patel','ramesh.patel@college.edu', 3),
            (7, '333457777','Nicole', 'Bright','nicole.bright@college.edu', 3),
            (8, '999654321','Maria', 'Gonzales','maria.gonzales@college.edu', 3),
            (9, '666442222','arjun', 'wang','arjun.wang@college.edu', 4),
            (10, '888551111','Robert', 'Moore','robert.moore@college.edu', 4);
            
INSERT INTO SECTION
VALUES		(10012, 'FAL','2023', 1, 3),
			(10013, 'FAL', '2023', 1 , 3),
            (10014, 'WIN', '2024', 6, 4),
            (10015, 'WIN', '2024', 8, 5),
			(10016, 'WIN', '2024', 17, 9),
            (10017, 'WIN', '2024', 15, 10),
            (10018, 'SPR', '2024', 15, 10),
            (10019, 'SPR', '2024', 15, 10),
            (10020, 'SPR', '2024', 4, 1),
            (10021, 'SPR', '2024', 7, 5),
            (10022, 'SUM', 2024, 11, 6),
            (10023, 'FAL', 2024, 11, 6),
            (10024, 'FAL', 2024, 5, 2),
            (10025, 'FAL', 2024, 3, 1),
            (10026, 'FAL', 2024, 2, 3),
            (10027, 'WIN', 2025, 10, 4),
            (10028, 'WIN', 2025, 7, 5),
            (10029, 'WIN', 2025, 7, 5),
            (10030, 'WIN', 2025, 16, 9),
            (10031, 'SPR', 2025, 11, 6),
            (10032, 'SPR', 2025, 13, 7),
            (10033, 'SPR', 2025, 2, 3),
            (10034, 'SPR', 2025, 8, 4),
            (10035, 'SPR', 2025, 8, 4),
            (10036, 'SPR', 2025, 16, 9),
            (10037, 'FAL', 2025, 11, 6),
            (10038, 'FAL', 2025, 11, 6),
            (10039, 'FAL', 2025, 5, 2),
            (10040, 'FAL', 2025, 3, 1),
            (10041, 'FAL', 2025, 17, 10),
            (10042, 'SUM', 2025, 11, 8),
            (10043, 'SUM', 2025, 14, 9),
            (10044, 'SUM', 2025, 6, 5),
            (10045, 'FAL', 2025, 2, 1),
            (10046, 'FAL', 2025, 3, 2),
            (10047, 'FAL', 2025, 13, 7),
            (10048, 'WIN', 2026, 4, 1),
            (10049, 'WIN', 2026, 7, 5),
            (10050, 'WIN', 2026, 2, 3);
            
INSERT INTO ENROLLMENT
VALUES      (10012, 1, 'A-'),
			(10012, 2, 'B+'),
            (10012, 12, 'C+'),
			(10013, 1, 'B+'),
            (10013, 14, 'B'),
            (10013, 3, 'C'),
            (10013, 4, 'C+'),
            (10014, 4, 'A'),
            (10014, 10, 'C-'),
            (10014, 11, 'B+'),
            (10015, 8, 'C-'),
            (10015, 4, 'C'),
            (10015, 9, 'B+'),
            (10015, 11, 'A-'),
            (10016, 5, 'A'),
            (10016, 1, 'B'),
            (10016, 7, 'B-'),
            (10016, 8, 'D+'),
            (10016, 6, 'F'),
            (10017, 15, 'C-'),
            (10017, 14, 'A-'),
            (10017, 10, 'D'),
            (10017, 11, 'B-'),
            (10017, 7, 'A-'),
            (10018, 1, 'C-'),
            (10018, 9, 'A-'),
            (10018, 4, 'B-');
            
