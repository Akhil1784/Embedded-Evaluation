//**************************** STUDENT MANAGEMENT *****************************
// File    : student.c
//*****************************************************************************


//******************************* Include Files *******************************
#include <stdio.h>
#include <stddef.h>
#include "student.h"


//******************************* Global Types ********************************

//***************************** Global Constants ******************************

//***************************** Local Constants *******************************

//***************************** Global Variables ******************************

//***************************** Local Variables *******************************
static student studentDatabase[MAX_STUDENTS];
static uint32 studentCount = 0U;

//***************************** Type Definitions ******************************
#define GRADE_A      (90U)
#define GRADE_B      (80U)
#define GRADE_C      (70U)
#define GRADE_D      (60U)
#define INITIAL_RANK  (1U)

//**************************** Forward Declarations ***************************

//**************************** FUNCTION_HEADER ********************************
//Purpose: Adds a new student record to the database.
//Inputs: pstInfo - Pointer to the student structure 
//Outputs: Updates the student database with the new record.
//Return: Returns true if the student was added successfully, false otherwise.
//*****************************************************************************

bool studentAdd(student* pstInfo)
{
    bool blStatus = FALSE;

    if ((pstInfo != NULL) && (studentCount < MAX_STUDENTS))
    {
        studentDatabase[studentCount] = *pstInfo;
        studentCount++;

        (void)studentUpdateRank(); 
        blStatus = TRUE;
    }
    else
    {
        blStatus = FALSE;
    }

    return blStatus;
}

//**************************** FUNCTION_HEADER ********************************
//Purpose: Calculates the average marks for a student.
//Inputs: pstInfo - Pointer to the student structure containing marks.
//       pfAvg - Pointer to a float variable where the average will be stored.
//Outputs: Updates the average field in the student structure and stores avg.
//Return: Returns true if the student was added successfully, false otherwise.
//*****************************************************************************

bool studentCalcAverage(student* pstInfo, float* pfAvg)
{
    bool blStatus = FALSE;

    if ((pstInfo != NULL) && (pfAvg != NULL) && (SUBJECT_COUNT > 0U))
    {
        pstInfo->average = (float)pstInfo->totalSum / (float)SUBJECT_COUNT;
        *pfAvg = pstInfo->average;
        blStatus = TRUE;
    }
    else
    {
        blStatus = FALSE;
    }

    return blStatus;
}

//**************************** FUNCTION_HEADER ********************************
//Purpose: Calculates the total sum of marks for a student.
//Inputs: pstInfo - Pointer to the student structure containing marks.
//       pulSum - Pointer to a uint32 variable where the sum will be stored.
//Outputs:Updates the totalSum field in the student structure and stores thesum.
//Return: Returns true if the student was added successfully, false otherwise.
//*****************************************************************************

bool studentCalcSum(student* pstInfo, uint32* pulSum)
{
    bool blStatus = FALSE;

    if ((pstInfo != NULL) && (pulSum != NULL))
    {
        uint32 sum = 0U;

        for (uint32 i = 0U; i < SUBJECT_COUNT; i++)
        {
            sum += pstInfo->marks[i];
        }

        pstInfo->totalSum = sum; 
        *pulSum = sum;
        blStatus = TRUE;
    }
    else
    {
        blStatus = FALSE;
    }

    return blStatus;
}

//**************************** FUNCTION_HEADER ********************************
//Purpose: Calculates the grades for each subject based on the marks.
//Inputs: pstInfo - Pointer to the student structure containing marks.
//       pucSum - Pointer to a uint8 variable where the grades will be stored. 
//Outputs: Updates the grades array in the student structure based on the marks.
//Return: Returns true if the student was added successfully, false otherwise.
//*****************************************************************************

bool studentCalcGrades(student* pstInfo, uint8* pucSum)
{
    bool blStatus = FALSE;
    (void)pucSum;

    if (pstInfo != NULL)
    {
        for (uint32 i = 0; i < SUBJECT_COUNT; i++)
        {
            uint8 mark = pstInfo->marks[i];

            if (mark >= GRADE_A)
            {
                pstInfo->grades[i] = (uint8)'A';
            } 
            else if (mark >= GRADE_B) 
            {
                pstInfo->grades[i] = (uint8)'B';
            } 
            else if (mark >= GRADE_C)
            {
                pstInfo->grades[i] = (uint8)'C';
            } 
            else if (mark >= GRADE_D)
            {
                pstInfo->grades[i] = (uint8)'D';
            }
            else 
            {
                pstInfo->grades[i] = (uint8)'F';
            }
        }

        blStatus = TRUE;
    }
    else
    {
        blStatus = FALSE;
    }

    return blStatus;
}

//**************************** FUNCTION_HEADER ********************************
//Purpose: Updates the rank of each student based on their total marks.
//Inputs: None .
//Outputs: Updates the rank field in each student structure based on totalSum.
//Return: Returns true if the ranks were updated successfully, false otherwise.
//*****************************************************************************

bool studentUpdateRank(void)
{
    bool blStatus = FALSE;

    if (studentCount > 0U)
    {
        for (uint32 i = 0U; i < studentCount; i++)
        {
            studentDatabase[i].rank = INITIAL_RANK; 

            for (uint32 j = 0U; j < studentCount; j++)
            {
                if (studentDatabase[j].totalSum > studentDatabase[i].totalSum)
                {
                    studentDatabase[i].rank++;
                }
            }
        }

        blStatus = TRUE;
    }
    else
    {
        blStatus = FALSE;
    }

    return blStatus;
}

//**************************** FUNCTION_HEADER ********************************
//Purpose: Retrieves the current count of students in the database.
//Inputs: pulCount - Pointer to a uint32 variable where the count will be stored.
//Outputs: Stores the current student count in the provided variable.
//Return: Returns true if the count was retrieved successfully, false otherwise.
//*****************************************************************************

bool studentGetCount(uint32* pulCount)
{
    bool blStatus = FALSE;

    if (pulCount != NULL)
    {
        *pulCount = studentCount;
        blStatus = TRUE;
    }
    else
    {
        blStatus = FALSE;
    }

    return blStatus;
}

//**************************** FUNCTION_HEADER ********************************
//Purpose: Calculates the average marks for each subject across all students.
//Inputs: pucAvgMarks - Pointer to a uint8 array where the average marks stored.
//Outputs: Updates the provided array with the average marks for each subject.
//Return: Returns true if the average marks were calculated, false otherwise.
//*****************************************************************************

bool studentGetAvgMarksOfSubjects(uint8* pucAvgMarks)
{
    bool blStatus = FALSE;

    if ((pucAvgMarks != NULL) && (studentCount > 0U))
    {
        for (uint32 i = 0U; i < SUBJECT_COUNT; i++)
        {
            uint32 sum = 0U;

            for (uint32 j = 0U; j < studentCount; j++)
            {
                sum += studentDatabase[j].marks[i];
            }

            pucAvgMarks[i] = (uint8)(sum / studentCount);
        }

        blStatus = TRUE;
    }
    else
    {
        blStatus = FALSE;
    }

    return blStatus;
}

//**************************** FUNCTION_HEADER ********************************
//Purpose: Deletes a student record from the database based on students name.
//Inputs: pucName - Pointer to the name of the student to be deleted.
//Outputs: Removes the student record from the database and updates the count.
//Return: Returns true if the student was deleted successfully, false otherwise. 
//*****************************************************************************

bool studentDeleteByName(const uint8* pucName)
{
    bool blStatus = FALSE;

    if ((pucName != NULL) && (studentCount > 0U))
    {
        for (uint32 i = 0U; i < studentCount; i++)
        {
            if (strncmp((const char*)studentDatabase[i].name, 
                             (const char*)pucName, (size_t)NAME_LENGTH) == 0)
            {
                for (uint32 j = i; j < (studentCount - 1U); j++)
                {
                    studentDatabase[j] = studentDatabase[j + 1U];
                }

                studentCount--;
                (void)studentUpdateRank();
                blStatus = TRUE;
                break;
            }
        }
    }
    else
    {
        blStatus = FALSE;
    }

    return blStatus;
}  

//**************************** FUNCTION_HEADER ********************************
//Purpose: Deletes a student record from the database based on students roll num.
//Inputs: ulRoll - The roll number of the student to be deleted.
//Outputs: Removes the student record from the database and updates the count.
//Return: Returns true if the student was deleted successfully, false otherwise.
//*****************************************************************************

bool studentDeleteByRoll(uint32 ulRoll)
{
    bool blStatus = FALSE;

    if (studentCount > 0U)
    {
        for (uint32 i = 0U; i < studentCount; i++)
        {
            if (studentDatabase[i].rollNumber == ulRoll)
            {
                for (uint32 j = i; j < (studentCount - 1U); j++)
                {
                    studentDatabase[j] = studentDatabase[j + 1U];
                }

                studentCount--;
                (void)studentUpdateRank(); 
                blStatus = TRUE;
                break;
            }
        }
    }
    else
    {
        blStatus = FALSE;
    }

    return blStatus;
}

//**************************** FUNCTION_HEADER ********************************
//Purpose: Deletes all student records from the database.
//Inputs: None. 
//Outputs: Clears the student database and resets the student count to zero.
//Return: Returns true if all students were deleted successfully,false otherwise.
//*****************************************************************************

bool studentDeleteAll(void)
{
    bool blStatus = FALSE;

    if (studentCount > 0U)
    {
        (void)memset(studentDatabase, 0, sizeof(studentDatabase));
        studentCount = 0U;
        blStatus = TRUE;
    }
    else
    {
        blStatus = FALSE;
    }

    return blStatus;
}

//**************************** FUNCTION_HEADER ********************************
//Purpose: Retrieves a pointer to the student database.
//Inputs: None.
//Outputs: Provides access to the student database for read/write operations.
//Return: Returns a pointer to the first element of the student database array.
//*****************************************************************************

student* studentGetDatabasePtr(void)
{
    return &studentDatabase[0];
}