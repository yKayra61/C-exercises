#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct course
{
  char courseName[50];
  char courseCode[10];
  int credit;
  int midtermGrade;
  int finalGrade;
  float average;
} Course;

typedef struct student
{
  char name[50];
  int studentNo;
  Course *courses;
  int courseCount;
  float overallAverage;
} Student;


void initStudent(Student *stu, char *name, int no);
void addCourse(Student *stu, char *name, char *code, int credit);
void deleteCourse(Student *stu, char *code); 
void freeSystem(Student *stu); 
void enterGrades(Student *stu, char *code, int midterm, int final); 
void calculateOverallAverage(Student *stu); 
void updateCourse(Student *stu, char *code, char *newName, int newCredit); 
int searchCourse(Student *stu, char *code);
void findHighestGradeCourse(Student stu);
void listFailedCourses(Student stu);
void printReportCard(Student stu);
void creditLoadReport(Student stu);
void sortCoursesAlphabetically(Student *stu);
void updateStudentInfo(Student *stu, char *newName, int newNo);
void copyCourses(Student *target, Student source);

int main()
{

  return 0;
}

void initStudent(Student *stu, char *name, int no)
{
  stu->courses = NULL;
  strcpy(stu->name, name);
  stu->courseCount = 0;
  stu->overallAverage = 0.0;
  stu->studentNo = no;
}
void addCourse(Student *stu, char *name, char *code, int credit)
{
  Course* temp =(Course*) realloc(stu->courses, sizeof(Course)* (stu->courseCount+1));
  
  if(temp != NULL){
  	stu->courses = temp;

	    
	strcpy(stu->courses[stu->courseCount].courseName, name);
	strcpy(stu->courses[stu->courseCount].courseCode, code);
	stu->courses[stu->courseCount].credit = credit;
	stu->courses[stu->courseCount].midtermGrade = 0;
	stu->courses[stu->courseCount].finalGrade = 0;
	stu->courses[stu->courseCount].average = 0.0;

   
	stu->courseCount++;	
  }
  else{
  	
	printf("Storage could not allocated.\n");
  }

  
}

void deleteCourse(Student *stu, char *code){
	int i;
	int index = -1;
	int flag = 0;
	for(i=0;i<stu->courseCount && flag == 0;i++)	{
		if(strcmp(code, stu->courses[i].courseCode) == 0){
		index = i;
		flag = 1;
		}
	}
	if(index != -1){
		
		for(i=index;i<stu->courseCount-1;i++){
		stu->courses[i] = stu->courses[i+1];
	}
	if(stu->courseCount > 0){
		Course* temp = (Course*) realloc(stu->courses, sizeof(Course)*(stu->courseCount-1));
		if(temp != NULL){
			stu->courses = temp;
			printf("Course deleted.\n");
			stu->courseCount--;
		}
		
		
		else{
			printf("Storage could not allocated");
		}
	}
	else{
		printf("Course not found.\n");
	}
	
	}
		
}

void freeSystem(Student *stu){
	free(stu->courses);
	stu->courses = NULL;
	stu->courseCount = 0;
	
}
void enterGrades(Student *stu, char *code, int midterm, int final){
	
	int i;
	int index = -1;
	int flag = 0;
	for(i=0;i<stu->courseCount && flag == 0;i++)	{
		if(strcmp(code, stu->courses[i].courseCode) == 0){
		index = i;
		flag = 1;
		}
	}
	if(index != -1){
		
		stu->courses[index].midtermGrade = midterm;
		stu->courses[index].finalGrade = final;
		stu->courses[index].average = midterm*0.4 + final*0.6;
	}
	else{
		printf("Course not found.\n");
	}
}

void calculateOverallAverage(Student *stu){
	int i;
	float sumPoints = 0;
	int sumCredits = 0;
	
	stu->overallAverage = 0;
	for(i=0;i<stu->courseCount;i++){
		sumPoints += stu->courses[i].average * stu->courses[i].credit;
		sumCredits += stu->courses[i].credit;
	}
	
	if(sumCredits != 0){
		stu->overallAverage = sumPoints / sumCredits;
	}
	
	else{
		printf("Student did not take any course.\n");
	}
	
	
}

void updateCourse(Student *stu, char *code, char *newName, int newCredit){
	int i;
	int index = -1;
	int flag = 0;
	for(i=0;i<stu->courseCount && flag == 0;i++)	{
		if(strcmp(code, stu->courses[i].courseCode) == 0){
		index = i;
		flag = 1;
		}
	}
	if(index != -1){
		
		strcpy(stu->courses[index].courseName, newName);
		stu->courses[index].credit = newCredit;
		calculateOverallAverage(stu);
	}
	else{
		printf("Course could not found");
	}
}

int searchCourse(Student *stu, char *code){
	int i;
	int index = -1;
	int flag = 0;
	for(i=0;i<stu->courseCount && flag == 0;i++)	{
		if(strcmp(code, stu->courses[i].courseCode) == 0){
		index = i;
		flag = 1;
		}
	}
	if(index != -1){
		return index;
	}
	else{
		return -1;
	}
}

void findHighestGradeCourse(Student stu){
	int i;
	int highestIndex = 0;
	int highestAverage = 0;
	for(i=0;i<stu.courseCount;i++){
		if(stu.courses[i].average > highestAverage){
			highestAverage = stu.courses[i].average;
			highestIndex = i;
		}
	}
	printf("The Highest Average Course is %s.\n", stu.courses[highestIndex].courseName);
	printf("The Highest Grades are %d and %d.\n", stu.courses[highestIndex].midtermGrade, stu.courses[highestIndex].finalGrade);
}

void listFailedCourses(Student stu){
	int i;
	
	printf("Failed Courses \n");
	for(i=0;i<stu.courseCount;i++){
		if(stu.courses[i].average<50){
			printf("%s\n", stu.courses[i].courseName);
		}
	}
}

void printReportCard(Student stu){
	int i;
	printf("Name: %s\n", stu.name);
	printf("Student no: %d \n ", stu.studentNo);
	for(i=0;i<stu.courseCount;i++){
		printf("---------------\v");
		printf("%s\v", stu.courses[i].courseName);
		printf("Midterm and Final Grades: %d and %d\v", stu.courses[i].midtermGrade, stu.courses[i].finalGrade);
		printf("---------------\v");
		
	}
	printf("Overal Average: %f\v",stu.overallAverage);
}

void creditLoadReport(Student stu){
	int i;
    int sumCredits = 0;

    for (i = 0; i < stu.courseCount; i++) {
        sumCredits += stu.courses[i].credit;
    }
    
    printf("Student's total credit load is %d.\n", sumCredits);
}

void sortCoursesAlphabetically(Student *stu){
	int i,j;
	Course temp;
	for(i=0;i<stu->courseCount-1;i++){
		for(j=i+1;j<stu->courseCount;j++){
			if(strcmp(stu->courses[i].courseName, stu->courses[j].courseName) > 0){
				temp = stu->courses[i];
				stu->courses[i] = stu->courses[j];
				stu->courses[j] = temp;
				
			}
		}
	}
	
	printf("\n--- Sorted Course List ---\n");
    for (i = 0; i < stu->courseCount; i++) {
        printf("%s \n", stu->courses[i].courseName);
    }
	
}

void updateStudentInfo(Student *stu, char *newName, int newNo){
	strcpy(stu->name, newName);
    stu->studentNo = newNo;
}

void copyCourses(Student *target, Student source){
	int i;
	if (target->courses != NULL) {
        free(target->courses);
        target->courses = NULL;
    }
    
    target->courses = (Course *)malloc(sizeof(Course) * source.courseCount);

    if (target->courses == NULL) {
        printf("Bellek ayrilamadi!\n");
    }
    
    else{
    	target->courseCount = source.courseCount;
    for (i = 0; i < source.courseCount; i++) {
        target->courses[i] = source.courses[i];
    }

    
    calculateOverallAverage(target);
	}
}
