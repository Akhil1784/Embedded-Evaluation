//**************************** STUDENT MANAGEMENT *****************************
// File    : student.h
//*****************************************************************************

#ifndef STUDENT_H
#define STUDENT_H

//******************************* Include Files *******************************
#include "platformTypes.h"

//***************************** Global Constants ******************************
#define MAX_STUDENTS    50U
#define SUBJECT_COUNT   10U
#define NAME_LENGTH     32U

//***************************** Local Constants *******************************

//***************************** Global Variables ******************************

//***************************** Type Definitions ******************************
typedef struct 
   {
   uint8 name[NAME_LENGTH];
   uint32 rollNumber;
   uint32 marks[SUBJECT_COUNT];
   uint32 totalSum;
   float average;
   uint8 grades[SUBJECT_COUNT];
   uint32 rank;
   } student;

//*************************** Forward Declarations ****************************
bool studentAdd(const student* pstInfo);
bool studentCalcAverage(student* pstInfo, float* pfAvg);
bool studentCalcSum(student* pstInfo, uint32* pulSum);
bool studentCalcGrades(student* pstInfo, uint8* pucSum);
bool studentUpdateRank(void);
bool studentGetCount(uint32* pulCount);
bool studentGetAvgMarksOfSubjects(uint8* pucAvgMarks);
bool studentDeleteByName(const uint8* pucName);
bool studentDeleteByRoll(uint32 ulRoll);
bool studentDeleteAll(void);
student* studentGetDatabasePtr(void);

#endif

//******************************** End of File ********************************